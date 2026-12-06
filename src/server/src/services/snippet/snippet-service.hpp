#pragma once
#include "services/app-runtime/app-runtime.hpp"
#include "services/app-service/app-service.hpp"
#include "services/clipboard/clipboard-service.hpp"
#include "services/snippet/snippet-expander.hpp"
#include "services/window-manager/abstract-window-manager.hpp"
#include "services/window-manager/window-manager.hpp"
#include "abstract-snippet-server.hpp"
#include "snippet-db.hpp"
#include "utils/placeholder.hpp"
#include <qguiapplication.h>
#include <qobject.h>
#include <QTimer>
#include <qtmetamacros.h>

class SnippetService : public QObject {
  Q_OBJECT

signals:
  void snippetAdded();
  void snippetUpdated();
  void snippetRemoved();
  void snippetsChanged();

public:
  SnippetService(const std::filesystem::path &path, AbstractSnippetServer &snippetServer, WindowManager &wm,
                 AppRuntime &appRuntime, AppService &appService, ClipboardService &clipboard)
      : m_server(snippetServer), m_db(path), m_appRuntime(appRuntime), m_appService(appService),
        m_clipboard(clipboard) {
    connect(&m_server, &AbstractSnippetServer::keywordTriggered, this, &SnippetService::handleKeywordTrigger);
    connect(&m_server, &AbstractSnippetServer::undoTriggered, this, &SnippetService::handleUndo);
    connect(&m_server, &AbstractSnippetServer::ready, this, &SnippetService::syncServerState);
    connect(&wm, &WindowManager::focusChanged, this, [this]() {
      m_undoRecord.reset();
      if (m_server.isRunning()) { m_server.resetContext(); }
    });
  }

  auto createSnippet(const snippet::SnippetPayload &payload) {
    auto res = m_db.addSnippet(payload);
    if (!res) return res;

    if (const auto e = payload.expansion) {
      m_server.registerSnippet(
          {.trigger = e->keyword,
           .mode = e->word ? snippet_gen::ExpansionMode::Word : snippet_gen::ExpansionMode::Keydown});
    }
    emit snippetAdded();
    emit snippetsChanged();

    return res;
  }

  auto updateSnippet(std::string_view id, snippet::SnippetPayload payload) {
    std::optional<std::string> oldKeyword;
    if (const auto *existing = m_db.findById(id); existing && existing->expansion) {
      oldKeyword = existing->expansion->keyword;
    }

    auto res = m_db.updateSnippet(id, payload);
    if (res) {
      const auto newKeyword = payload.expansion ? std::optional{payload.expansion->keyword} : std::nullopt;

      if (oldKeyword && oldKeyword != newKeyword) { m_server.unregisterSnippet(*oldKeyword); }

      if (payload.expansion) {
        m_server.registerSnippet({.trigger = payload.expansion->keyword,
                                  .mode = payload.expansion->word ? snippet_gen::ExpansionMode::Word
                                                                  : snippet_gen::ExpansionMode::Keydown});
      }

      emit snippetUpdated();
      emit snippetsChanged();
    }
    return res;
  }

  auto removeSnippet(std::string_view id) {
    auto res = m_db.removeSnippet(id);

    if (!res) return res;
    if (res->expansion) { m_server.unregisterSnippet(res->expansion->keyword); }

    emit snippetRemoved();
    emit snippetsChanged();

    return res;
  }

  struct ValidationErrors {
    std::optional<std::string> name;
    std::optional<std::string> content;
    std::optional<std::string> keyword;
    std::optional<std::string> voicePhrase;

    bool valid() const { return !name && !content && !keyword && !voicePhrase; }
  };

  /**
   * Checks what a snippet has to satisfy before it is created or updated.
   * `existingId` is the snippet being updated, which may keep its own voice phrase.
   */
  ValidationErrors validate(const snippet::SnippetPayload &payload,
                            std::optional<std::string_view> existingId = std::nullopt) {
    ValidationErrors errors;

    if (QString::fromStdString(payload.name).size() < 2) errors.name = tr("2 chars min.").toStdString();

    if (const auto *text = std::get_if<snippet::TextSnippet>(&payload.data)) {
      if (text->text.empty()) {
        errors.content = tr("Content should not be empty").toStdString();
      } else {
        const auto parsed = PlaceholderString::parseSnippetText(QString::fromStdString(text->text));
        const auto cursors = std::ranges::count_if(
            parsed.placeholders(), [](const auto &ph) { return ph.id == QStringLiteral("cursor"); });
        if (cursors > 1) errors.content = tr("Only one {cursor} placeholder is allowed").toStdString();
      }
    }

    if (payload.expansion) errors.keyword = snippet::Expansion::validateKeyword(payload.expansion->keyword);

    if (payload.voicePhrase) {
      const auto *existing = m_db.findByVoicePhrase(*payload.voicePhrase);
      if (snippet::normalizeVoicePhrase(*payload.voicePhrase).empty()) {
        errors.voicePhrase = tr("Must contain a letter or a number").toStdString();
      } else if (existing && existing->id != existingId) {
        errors.voicePhrase =
            tr("Already used by \"%1\"").arg(QString::fromStdString(existing->name)).toStdString();
      }
    }

    return errors;
  }

  static constexpr int DEFAULT_PRE_PASTE_DELAY_MS = 0;
  static constexpr int DEFAULT_KEY_DELAY_US = 2000;

  bool isServerRunning() { return m_server.isRunning(); }

  void setExpansionEnabled(bool enabled) { m_enabled = enabled; }
  void setUndoEnabled(bool enabled) { m_undoEnabled = enabled; }
  void setPrePasteDelay(int ms) { m_prePasteDelay = ms; }
  void setKeyDelay(int us) {
    m_keyDelayUs = us;
    m_server.setKeyDelay(us);
  }
  void setLayout(const std::string &layout) {
    m_layout = layout;
    if (!layout.empty()) { m_server.setKeymap({.layout = layout}); }
  }

  SnippetDatabase *database() { return &m_db; }

  struct VoiceExpansion {
    std::string name;
    QString text;
  };

  /**
   * The snippet to deliver when a whole dictation is its voice phrase. Dictation pastes the result rather
   * than typing it, so a {cursor} placeholder has no effect.
   */
  std::optional<VoiceExpansion> expandVoicePhrase(const QString &transcript,
                                                  const std::optional<std::string> &appId) {
    const auto *snippet = m_db.findByVoicePhrase(transcript.toStdString());
    if (!snippet) return std::nullopt;

    const auto *text = std::get_if<snippet::TextSnippet>(&snippet->data);
    if (!text) return std::nullopt;

    if (!snippet->apps.empty() && (!appId || !std::ranges::contains(snippet->apps, *appId))) {
      return std::nullopt;
    }

    const SnippetExpander expander(m_appService);
    return VoiceExpansion{.name = snippet->name,
                          .text = expander.expandToString(QString::fromStdString(text->text), {})};
  }

private:
  struct UndoRecord {
    std::string trigger;
    QString expandedText;
  };

  void syncServerState() {
    for (const auto &snippet : m_db.snippets()) {
      if (const auto e = snippet.expansion) {
        m_server.registerSnippet(
            {.trigger = e->keyword,
             .mode = e->word ? snippet_gen::ExpansionMode::Word : snippet_gen::ExpansionMode::Keydown});
      }
    }

    if (!m_layout.empty()) { m_server.setKeymap({.layout = m_layout}); }
    if (m_keyDelayUs != DEFAULT_KEY_DELAY_US) { m_server.setKeyDelay(m_keyDelayUs); }
  }

  void handleUndo(const std::string &trigger) {
    if (!m_undoEnabled || !m_undoRecord || m_undoRecord->trigger != trigger) return;

    const int backspaceCount = static_cast<int>(m_undoRecord->expandedText.size()) - 1;
    m_undoRecord.reset();
    m_server.injectUndo(backspaceCount, trigger);
  }

  void handleKeywordTrigger(const std::string &keyword) {
    if (!m_enabled) return;

    const auto snippet = m_db.findByKeyword(keyword);
    if (!snippet || !snippet->expansion) return;

    bool terminal = false;

    const auto frontmost = m_appRuntime.focusTargetApp();

    if (frontmost) { terminal = frontmost->isTerminalEmulator() || frontmost->isTerminalApp(); }

    const auto &apps = snippet->apps;

    if (!apps.empty()) {
      if (!frontmost || !std::ranges::contains(apps, frontmost->id().toStdString())) return;
    }

    qInfo().nospace() << "Snippet expansion: keyword=\"" << keyword
                      << "\" app=" << (frontmost ? frontmost->id() : "<unknown>") << " terminal=" << terminal;

    const int charsToDelete = static_cast<int>(keyword.size()) + (snippet->expansion->word ? 1 : 0);

    const auto *text = std::get_if<snippet::TextSnippet>(&snippet->data);
    if (!text) return;

    SnippetExpander expander(m_appService);
    const auto result = expander.expand(QString::fromStdString(text->text), {});

    auto expanded = result.parts | std::views::transform([](auto &&part) { return part.text; }) |
                    std::views::join | std::ranges::to<QString>();

    if (snippet->expansion->word) { expanded.append(' '); }

    const bool usesClipboard = m_server.usesClipboard(expanded.size());

    if (usesClipboard) { m_clipboard.copyText(expanded, {.concealed = true}); }

    if (!result.cursorPos) {
      m_undoRecord = UndoRecord{.trigger = keyword, .expandedText = expanded};
    } else {
      m_undoRecord.reset();
    }

    int cursorLeftMoves = 0;
    if (result.cursorPos) {
      int moves = static_cast<int>(expanded.size()) - *result.cursorPos;
      if (moves > 0) { cursorLeftMoves = moves; }
    }

    m_server.injectExpand(expanded.toStdString(), charsToDelete, m_prePasteDelay * 1000, terminal,
                          cursorLeftMoves, usesClipboard);

    if (usesClipboard) {
      QTimer::singleShot(0, this, [this]() { m_clipboard.scheduleClipboardRestore(); });
    }
  }

  AbstractSnippetServer &m_server;
  SnippetDatabase m_db;
  AppRuntime &m_appRuntime;
  AppService &m_appService;
  ClipboardService &m_clipboard;
  bool m_enabled = true;
  bool m_undoEnabled = true;
  int m_prePasteDelay = DEFAULT_PRE_PASTE_DELAY_MS;
  int m_keyDelayUs = DEFAULT_KEY_DELAY_US;
  std::string m_layout;
  std::optional<UndoRecord> m_undoRecord;
};
