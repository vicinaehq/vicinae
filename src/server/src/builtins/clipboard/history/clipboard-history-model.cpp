#include "builtins/clipboard/history/clipboard-history-model.hpp"
#include "actions/app-actions.hpp"
#include "actions/save-as-action.hpp"
#include "common/context.hpp"
#include "builtins/clipboard/history/clipboard-history-actions.hpp"
#include "internal/keyboard/keybind.hpp"
#include "navigation-controller.hpp"
#include "services/clipboard/clipboard-db.hpp"
#include "services/clipboard/clipboard-mime.hpp"
#include "ui/settings/settings-controller.hpp"
#include "service-registry.hpp"
#include "services/clipboard/clipboard-service.hpp"
#include "services/paste/paste-service.hpp"
#include "ui/action-panel/action.hpp"
#include "utils/utils.hpp"
#include <QCoreApplication>
#include <QDateTime>
#include <QMimeDatabase>
#include <filesystem>
#include <qlogging.h>
#include <qnamespace.h>

static std::string suggestedFileName(const ClipboardHistoryEntry &entry) {
  QMimeDatabase const db;
  auto suffix = db.mimeTypeForName(Utils::normalizeMimeName(entry.mimeType)).preferredSuffix();

  if (suffix.isEmpty() && entry.kind != ClipboardOfferKind::Image) suffix = QStringLiteral("txt");

  auto name = QStringLiteral("clipboard-") +
              QDateTime::fromSecsSinceEpoch(entry.updatedAt).toString(QStringLiteral("yyyyMMdd-HHmmss"));

  if (!suffix.isEmpty()) name += u'.' + suffix;

  return name.toStdString();
}

static SaveAsAction *saveSelectionAction(ClipboardService *clipman, const ClipboardHistoryEntry &entry) {
  auto save =
      new SaveAsAction([clipman, id = entry.id,
                        name = suggestedFileName(entry)]() -> std::expected<SaveAsAction::Payload, QString> {
        auto data = clipman->getMainOfferData(id);
        if (!data) {
          return std::unexpected(
              QCoreApplication::translate("ClipboardHistorySection", "Failed to read clipboard data"));
        }
        return SaveAsAction::Payload{.suggestedName = name, .content = std::move(*data)};
      });
  save->setShortcut(Keybind::SaveAction);
  return save;
}

static SaveAsAction *saveFileAction(std::filesystem::path path) {
  auto save = new SaveAsAction([path = std::move(path)]() -> std::expected<SaveAsAction::Payload, QString> {
    return SaveAsAction::Payload{.suggestedName = path.filename().string(), .content = path};
  });
  save->setShortcut(Keybind::SaveAction);
  return save;
}

void ClipboardHistorySection::setEntries(const PaginatedResponse<ClipboardHistoryEntry> &page) {
  m_entries = page.data;
  syncSelectedEntries();
  notifyChanged();
}

QStringList ClipboardHistorySection::visibleIds() const {
  QStringList ids;
  ids.reserve(m_entries.size());
  for (const auto &entry : m_entries)
    ids.append(entry.id);
  return ids;
}

void ClipboardHistorySection::clearSelection() {
  const bool refresh = !m_selection.ids().isEmpty();
  m_selection = {};
  m_selected.clear();
  if (refresh) notifyItemsRefreshed();
}

void ClipboardHistorySection::select(int current, int target, Qt::KeyboardModifiers modifiers) {
  if (target < 0 || target >= count()) return;
  if (modifiers.testFlag(Qt::ShiftModifier)) {
    m_selection.range(visibleIds(), current, target);
  } else {
    m_selection.toggle(itemId(target));
  }
  syncSelectedEntries();
  notifyItemsRefreshed();
}

void ClipboardHistorySection::syncSelectedEntries() {
  const auto &ids = m_selection.ids();
  const QSet<QString> wanted(ids.cbegin(), ids.cend());
  m_selected.removeIf([&](auto it) { return !wanted.contains(it.key()); });
  for (const auto &entry : m_entries) {
    if (wanted.contains(entry.id)) m_selected.insert(entry.id, entry);
  }
}

void ClipboardHistorySection::removeSelection(const QString &id) {
  m_selection.remove(id);
  if (m_selected.remove(id)) notifyItemsRefreshed();
}

QStringList ClipboardHistorySection::selectedTitles() const {
  QStringList titles;
  for (const auto &id : m_selection.ids()) {
    const auto it = m_selected.constFind(id);
    if (it != m_selected.cend()) titles.append(it->textPreview.isEmpty() ? it->mimeType : it->textPreview);
  }
  return titles;
}

int ClipboardHistorySection::hiddenCount() const {
  int hidden = static_cast<int>(m_selected.size());
  for (const auto &entry : m_entries) {
    if (m_selected.contains(entry.id)) --hidden;
  }
  return hidden;
}

void ClipboardHistorySection::restoreHiddenActions() const {
  if (hasSelection() && m_entries.empty()) scope().setActions(actionPanel(-1));
}

QString ClipboardHistorySection::itemId(int i) const { return m_entries[i].id; }

QString ClipboardHistorySection::itemTitle(int i) const { return m_entries[i].textPreview; }

QString ClipboardHistorySection::itemSubtitle(int i) const {
  auto dt = QDateTime::fromSecsSinceEpoch(m_entries[i].updatedAt);
  return getRelativeTimeString(dt);
}

std::optional<ImageURL> ClipboardHistorySection::itemIcon(int i) const { return iconForEntry(m_entries[i]); }

ImageURL ClipboardHistorySection::iconForEntry(const ClipboardHistoryEntry &entry) const {
  switch (entry.kind) {
  case ClipboardOfferKind::Image:
    return ImageURL::builtin(BuiltinIcon::Image);
  case ClipboardOfferKind::Link:
    if (entry.urlHost)
      return ImageURL::favicon(*entry.urlHost).withFallback(ImageURL::builtin(BuiltinIcon::Link));
    return ImageURL::builtin(BuiltinIcon::Link);
  case ClipboardOfferKind::Text:
    return ImageURL::builtin(BuiltinIcon::Text);
  case ClipboardOfferKind::File:
    return ImageURL::builtin(BuiltinIcon::Folder);
  default:
    return ImageURL::builtin(BuiltinIcon::QuestionMarkCircle);
  }
}

bool ClipboardHistorySection::isDraggable(int idx) const { return true; }

std::unique_ptr<QMimeData> ClipboardHistorySection::dragMimeData(int idx) const {
  auto clipman = scope().services()->clipman();
  auto selection = clipman->retrieveSelectionById(m_entries[idx].id);

  if (!selection) return nullptr;

  return clipman->dragMimeDataForSelection(*std::move(selection));
}

struct SelectedClip {
  QString id;
  ClipboardOfferKind kind;
  std::string fileName;
};

static std::optional<Clipboard::Content> combinedContent(ClipboardService &service,
                                                         std::span<const SelectedClip> clips) {
  if (clips.size() == 1) return Clipboard::SelectionRecordHandle{clips.front().id};

  QStringList lines;
  Clipboard::Urls files;
  files.values.reserve(clips.size());
  for (const auto &clip : clips) {
    if (clip.kind == ClipboardOfferKind::Image) {
      auto path = service.exportMainOffer(clip.id, clip.fileName, ClipboardService::ExportMode::Snapshot);
      if (!path) return std::nullopt;
      files.values.emplace_back(QUrl::fromLocalFile(QString::fromStdString(path->string())));
    } else if (clip.kind == ClipboardOfferKind::File) {
      auto selection = service.retrieveSelectionById(clip.id);
      if (!selection) return std::nullopt;
      const auto urls = Clipboard::mimeDataForSelection(*selection)->urls();
      if (urls.isEmpty()) return std::nullopt;
      files.values.insert(files.values.end(), urls.begin(), urls.end());
    } else {
      auto text = service.selectionPlainText(clip.id);
      if (!text) return std::nullopt;
      lines.append(std::move(*text));
    }
  }
  if (lines.isEmpty()) return files;
  if (!files.values.empty()) return std::nullopt;
  return Clipboard::Text{lines.join(u'\n')};
}

std::unique_ptr<ActionPanelState> ClipboardHistorySection::actionPanel(int i) const {
  auto panel = std::make_unique<ListActionPanelState>();
  auto clipman = scope().services()->clipman();
  auto mainSection = panel->createSection();
  if (!m_selection.ids().isEmpty()) {
    std::vector<SelectedClip> clips;
    clips.reserve(m_selection.ids().size());
    for (const auto &id : m_selection.ids()) {
      const auto it = m_selected.constFind(id);
      if (it == m_selected.cend()) return panel;
      clips.emplace_back(id, it->kind, "paste-" + id.toStdString() + "-" + suggestedFileName(*it));
    }

    const auto run = [clips = std::move(clips)](ApplicationContext *ctx, bool paste) {
      auto service = ctx->services->clipman();
      auto data = combinedContent(*service, clips);
      if (!data) {
        ctx->services->toastService()->failure(QCoreApplication::translate(
            "ClipboardHistorySection",
            "Cannot combine these items. Select only text or only images and files."));
        return;
      }
      if (paste) {
        if (!ctx->services->pasteService()->pasteContent(*data, {.concealed = true})) {
          ctx->services->toastService()->failure(
              QCoreApplication::translate("ClipboardHistorySection", "Failed to paste selection"));
          return;
        }
        ctx->navigation->closeWindow();
      } else if (service->copyContent(std::move(*data), {.concealed = true})) {
        ctx->navigation->showHud(
            QCoreApplication::translate("ClipboardHistorySection", "Selection copied to clipboard"));
      } else {
        ctx->services->toastService()->failure(
            QCoreApplication::translate("ClipboardHistorySection", "Failed to copy to clipboard"));
      }
    };
    const auto size = static_cast<int>(m_selection.ids().size());
    if (scope().services()->pasteService()->supportsPaste()) {
      auto paste = new StaticAction(
          size == 1 ? QCoreApplication::translate("ClipboardHistorySection", "Paste 1 item")
                    : QCoreApplication::translate("ClipboardHistorySection", "Paste %n items", nullptr, size),
          BuiltinIcon::CopyClipboard, [run](ApplicationContext *ctx) { run(ctx, true); });
      paste->addShortcut(Keybind::PasteAction);
      mainSection->addAction(paste);
    }
    auto copy = new StaticAction(
        size == 1 ? QCoreApplication::translate("ClipboardHistorySection", "Copy 1 item")
                  : QCoreApplication::translate("ClipboardHistorySection", "Copy %n items", nullptr, size),
        BuiltinIcon::CopyClipboard, [run](ApplicationContext *ctx) { run(ctx, false); });
    copy->addShortcut(Keybind::CopyAction);
    mainSection->addAction(copy);
    return panel;
  }
  const auto &entry = m_entries.at(i);
  auto appDb = scope().services()->appDb();
  bool const isCopyable = entry.encryption == ClipboardEncryptionType::None || clipman->isEncryptionReady();

  if (!isCopyable) {
    mainSection->addAction(
        new StaticAction(QCoreApplication::translate("ClipboardHistorySection", "Open Settings"),
                         BuiltinIcon::Cog, [](ApplicationContext *ctx) {
                           ctx->settings->openTab(QStringLiteral("advanced"));
                           ctx->navigation->closeWindow();
                         }));
  }

  auto pasteService = scope().services()->pasteService();
  auto pin = new PinClipboardAction(entry.id, !entry.pinnedAt);
  auto editKeywords = new EditClipboardKeywordsAction(entry.id);
  auto remove = new RemoveSelectionAction(entry.id);
  auto removeAll = new RemoveAllSelectionsAction();

  editKeywords->setShortcut(Keybind::EditAction);
  remove->setStyle(AbstractAction::Style::Danger);
  remove->setShortcut(Keybind::RemoveAction);
  removeAll->setShortcut(Keybind::DangerousRemoveAction);
  pin->setShortcut(Keybind::PinAction);

  if (isCopyable) {
    auto copy = new CopyClipboardSelection(entry.id);
    copy->addShortcut(Keybind::CopyAction);

    if (pasteService->supportsPaste()) {
      auto paste = new PasteClipboardSelection(entry.id);
      paste->addShortcut(Keybind::PasteAction);
      if (m_defaultAction == DefaultAction::Copy) {
        mainSection->addAction(copy);
        mainSection->addAction(paste);
      } else {
        mainSection->addAction(paste);
        mainSection->addAction(copy);
      }
    } else {
      mainSection->addAction(copy);
    }

    bool const isTextual = entry.kind == ClipboardOfferKind::Text || entry.kind == ClipboardOfferKind::Link;

    if (isTextual && Clipboard::hasDroppableFormatting(entry.offerMimeTypes)) {
      auto copyPlain = new CopyClipboardSelectionAsPlainText(entry.id);

      if (pasteService->supportsPaste()) {
        auto pastePlain = new PasteClipboardSelectionAsPlainText(entry.id);
        if (m_defaultAction == DefaultAction::Copy) {
          mainSection->addAction(copyPlain);
          mainSection->addAction(pastePlain);
        } else {
          mainSection->addAction(pastePlain);
          mainSection->addAction(copyPlain);
        }
      } else {
        mainSection->addAction(copyPlain);
      }
    }
  }

  {
    if (entry.kind == ClipboardOfferKind::File) {
      if (const auto data = clipman->getMainOfferData(entry.id)) {
        auto urls = QString{*data}.split("\r\n", Qt::SkipEmptyParts);
        if (urls.size() == 1) {
          if (QUrl url{urls.front()}; QFile::exists(url.path())) {
            if (auto app = appDb->findDefaultOpener(url.path())) {
              auto open = new OpenAppAction(app, "Open", {url.path()});
              open->setShortcut(Keybind::OpenAction);
              mainSection->addAction(open);
            }

            auto openWith = new OpenWithAction(url.path());
            openWith->setShortcut(Keyboard::Shortcut(Qt::Key_O, Qt::ControlModifier).shifted());
            mainSection->addAction(openWith);

            std::error_code ec;
            std::filesystem::path path = url.toLocalFile().toStdString();
            if (std::filesystem::is_regular_file(path, ec)) {
              mainSection->addAction(saveFileAction(std::move(path)));
            }
          }
        }
      }
    }

    else if (entry.kind == ClipboardOfferKind::Link) {
      if (const auto data = clipman->getMainOfferData(entry.id)) {
        if (auto app = appDb->findDefaultOpener(*data)) {
          auto open = new OpenAppAction(app, "Open", {*data});
          open->setShortcut(Keybind::OpenAction);
          mainSection->addAction(open);
        }

        auto openWith = new OpenWithAction(*data);
        openWith->setShortcut(Keyboard::Shortcut(Qt::Key_O, Qt::ControlModifier).shifted());
        mainSection->addAction(openWith);
      }
    }

    else if (isCopyable) {
      const auto mime = Utils::normalizeMimeName(entry.mimeType);
      auto fileName = suggestedFileName(entry);

      if (auto app = appDb->findDefaultOpenerForMime(mime)) {
        auto open = new OpenClipboardSelectionAction(
            app, QCoreApplication::translate("ClipboardHistorySection", "Open"), entry.id, fileName);
        open->setShortcut(Keybind::OpenAction);
        mainSection->addAction(open);
      }

      auto openWith = new OpenClipboardSelectionWithAction(entry.id, mime, std::move(fileName));
      openWith->setShortcut(Keyboard::Shortcut(Qt::Key_O, Qt::ControlModifier).shifted());
      mainSection->addAction(openWith);
    }
  }

  if (isCopyable && entry.kind != ClipboardOfferKind::File) {
    mainSection->addAction(saveSelectionAction(clipman, entry));
  }

  auto toolsSection = panel->createSection();
  auto dangerSection = panel->createSection();
  toolsSection->addAction(pin);
  toolsSection->addAction(editKeywords);
  dangerSection->addAction(remove);
  dangerSection->addAction(removeAll);

  return panel;
}
