#pragma once
#include "services/app-runtime/app-runtime.hpp"
#include "services/app-service/app-service.hpp"
#include "services/clipboard/clipboard-service.hpp"
#include "services/snippet/snippet-expander.hpp"
#include "services/window-manager/abstract-window-manager.hpp"
#include "services/window-manager/window-manager.hpp"
#include "abstract-snippet-server.hpp"
#include "snippet-db.hpp"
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

#ifdef Q_OS_MACOS
  static constexpr int DEFAULT_PRE_PASTE_DELAY_MS = 25;
#else
  static constexpr int DEFAULT_PRE_PASTE_DELAY_MS = 0;
#endif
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

  static int utf8CodepointCount(std::string_view text) {
    return static_cast<int>(
        std::ranges::count_if(text, [](char c) { return (static_cast<unsigned char>(c) & 0xC0) != 0x80; }));
  }

  static int utf16CodepointCount(QStringView text) {
    int count = 0;
    for (qsizetype i = 0; i < text.size(); ++i) {
      if (text[i].isHighSurrogate() && i + 1 < text.size() && text[i + 1].isLowSurrogate()) { ++i; }
      ++count;
    }
    return count;
  }

  void handleUndo(const std::string &trigger) {
    if (!m_undoEnabled || !m_undoRecord || m_undoRecord->trigger != trigger) return;

    const int backspaceCount = std::max(0, utf16CodepointCount(m_undoRecord->expandedText) - 1);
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

    const int charsToDelete = utf8CodepointCount(keyword) + (snippet->expansion->word ? 1 : 0);

    const auto *text = std::get_if<snippet::TextSnippet>(&snippet->data);
    if (!text) return;

    SnippetExpander expander(m_appService);
    const auto result = expander.expand(QString::fromStdString(text->text), {});

    auto expanded = result.parts | std::views::transform([](auto &&part) { return part.text; }) |
                    std::views::join | std::ranges::to<QString>();

    if (snippet->expansion->word) { expanded.append(' '); }

    const bool usesClipboard = m_server.usesClipboard(expanded.size());

    if (usesClipboard) {
      m_clipboard.snapshotClipboard();
      m_clipboard.copyText(expanded, {.concealed = true, .transient = true});
    }

    if (!result.cursorPos) {
      m_undoRecord = UndoRecord{.trigger = keyword, .expandedText = expanded};
    } else {
      m_undoRecord.reset();
    }

    int cursorLeftMoves = 0;
    if (result.cursorPos && *result.cursorPos < expanded.size()) {
      cursorLeftMoves = utf16CodepointCount(QStringView(expanded).sliced(*result.cursorPos));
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
