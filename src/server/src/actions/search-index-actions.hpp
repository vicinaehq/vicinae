#pragma once
#include <QCoreApplication>
#include <QUrl>
#include <array>
#include <cstddef>
#include <filesystem>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>

#include "actions/clipboard-actions.hpp"
#include "command/command-types.hpp"
#include "common/context.hpp"
#include "common/entrypoint.hpp"
#include "ipc/ipc-command-handler.hpp"
#include "navigation-controller.hpp"
#include "service-registry.hpp"
#include "services/app-service/app-service.hpp"
#include "services/builtin-icon/builtin-icon.hpp"
#include "services/clipboard/clipboard-service.hpp"
#include "services/files-service/file-service.hpp"
#include "services/paste/paste-service.hpp"
#include "services/search-index/search-index-service.hpp"
#include "services/search-index/search-index-types.hpp"
#include "services/toast/toast-service.hpp"
#include "ui/action-panel/action-panel-state.hpp"
#include "ui/action-panel/action.hpp"
#include "ui/image/url.hpp"
#include "utils/file-list-item.hpp"

namespace search_index {
namespace detail {

inline void recordVisit(ApplicationContext *ctx, const std::string &source, const std::string &id) {
  if (ctx && ctx->services && ctx->services->searchIndex())
    ctx->services->searchIndex()->recordVisit(source, id);
}

inline void showFailure(ApplicationContext *ctx, const QString &message) {
  if (ctx && ctx->services && ctx->services->toastService()) ctx->services->toastService()->failure(message);
}

inline void closeWindow(ApplicationContext *ctx) {
  if (ctx && ctx->navigation) ctx->navigation->closeWindow({.clearRootSearch = true});
}

inline std::optional<ImageURL> resolveSingleIcon(std::string_view raw) {
  if (raw.empty()) return std::nullopt;

  auto const qraw = QString::fromUtf8(raw.data(), static_cast<qsizetype>(raw.size()));

  if (raw.starts_with("icon://")) {
    ImageURL const url(qraw);
    if (url.isValid()) return url;
    return std::nullopt;
  }

  if (raw.starts_with("http://") || raw.starts_with("https://")) {
    QUrl const url(qraw);
    if (!url.isValid()) return std::nullopt;
    return ImageURL::http(url);
  }

  if (raw.starts_with("builtin:")) {
    auto const name = raw.substr(8);
    if (name.empty()) return std::nullopt;
    return ImageURL::builtinByName(QString::fromUtf8(name.data(), static_cast<qsizetype>(name.size())));
  }

  if (raw.starts_with("favicon:")) {
    auto const domain = raw.substr(8);
    if (domain.empty()) return std::nullopt;
    return ImageURL::favicon(QString::fromUtf8(domain.data(), static_cast<qsizetype>(domain.size())));
  }

  if (raw.starts_with("file://")) {
    QUrl const url(qraw);
    if (!url.isValid()) return std::nullopt;
    auto const localPath = url.toLocalFile();
    if (localPath.isEmpty()) return std::nullopt;
    return ImageURL::local(localPath);
  }

  {
    std::error_code ec;
    if (std::filesystem::exists(std::filesystem::path(std::string(raw)), ec) && !ec) {
      return ImageURL::local(std::filesystem::path(std::string(raw)));
    }
  }

  ImageURL const url(ImageLikeModel(ExtensionImageModel{.source = qraw}));
  if (url.type() != ImageURLType::Invalid) return url;

  return std::nullopt;
}

inline BuiltinIcon fallbackIcon(ActionType actionType) {
  switch (actionType) {
  case ActionType::OpenUrl:
    return BuiltinIcon::Link;
  case ActionType::OpenPath:
    return BuiltinIcon::BlankDocument;
  case ActionType::CopyText:
    return BuiltinIcon::CopyClipboard;
  case ActionType::PasteText:
    return BuiltinIcon::CopyClipboard;
  case ActionType::RevealPath:
    return BuiltinIcon::Folder;
  case ActionType::LaunchCommand:
    return BuiltinIcon::Terminal;
  case ActionType::Deeplink:
    return BuiltinIcon::Link;
  }
  return BuiltinIcon::Link;
}

inline QString primaryActionTitle(const IndexedItem &item) {
  if (item.action.title && !item.action.title->empty()) return QString::fromStdString(*item.action.title);

  switch (item.action.type) {
  case ActionType::OpenUrl:
    return QCoreApplication::translate("SearchIndexActions", "Open in Browser");
  case ActionType::OpenPath:
    return QCoreApplication::translate("SearchIndexActions", "Open");
  case ActionType::CopyText:
    return QCoreApplication::translate("SearchIndexActions", "Copy to Clipboard");
  case ActionType::PasteText:
    return QCoreApplication::translate("SearchIndexActions", "Paste to Active App");
  case ActionType::RevealPath:
    return QCoreApplication::translate("SearchIndexActions", "Reveal in File Browser");
  case ActionType::LaunchCommand:
    return QCoreApplication::translate("SearchIndexActions", "Open Command");
  case ActionType::Deeplink:
    return QCoreApplication::translate("SearchIndexActions", "Open Deeplink");
  }
  return QCoreApplication::translate("SearchIndexActions", "Open");
}

inline bool launchWithApp(ApplicationContext *ctx, const QString &target,
                          const std::optional<std::string> &appId, bool targetIsUrl) {
  auto *appDb = ctx && ctx->services ? ctx->services->appDb() : nullptr;
  if (!appDb) return false;

  if (appId && !appId->empty()) {
    auto app = appDb->findById(QString::fromStdString(*appId));
    if (!app) return false;
    return appDb->launch(*app, {target});
  }

  return targetIsUrl ? appDb->openTarget(QUrl(target)) : appDb->openTarget(target);
}

inline void executePrimaryAction(const IndexedItem &item, ApplicationContext *ctx) {
  if (!ctx || !ctx->services) return;

  const auto &action = item.action;
  auto const target = QString::fromStdString(action.target);
  auto *toast = ctx->services->toastService();

  recordVisit(ctx, item.source, item.id);

  switch (action.type) {
  case ActionType::OpenUrl: {
    if (launchWithApp(ctx, target, action.app, true)) {
      closeWindow(ctx);
    } else if (toast) {
      toast->failure(QCoreApplication::translate("SearchIndexActions", "Failed to open URL"));
    }
    break;
  }
  case ActionType::OpenPath: {
    if (launchWithApp(ctx, target, action.app, false)) {
      if (auto *files = ctx->services->fileService()) {
        std::filesystem::path const path(action.target);
        std::error_code ec;
        if (std::filesystem::exists(path, ec) && !ec) files->recordAccess(path);
      }
      closeWindow(ctx);
    } else if (toast) {
      toast->failure(QCoreApplication::translate("SearchIndexActions", "Failed to open file"));
    }
    break;
  }
  case ActionType::CopyText: {
    auto *clipman = ctx->services->clipman();
    bool const copied =
        clipman && clipman->copyContent(Clipboard::Text(target), {.concealed = action.concealed});
    if (copied) {
      if (ctx->navigation) {
        ctx->navigation->showHud(QCoreApplication::translate("SearchIndexActions", "Copied to clipboard"),
                                 ImageURL::builtin(BuiltinIcon::CopyClipboard));
      }
    } else if (toast) {
      toast->failure(QCoreApplication::translate("SearchIndexActions", "Failed to copy to clipboard"));
    }
    break;
  }
  case ActionType::PasteText: {
    if (auto *paste = ctx->services->pasteService()) {
      paste->pasteContent(Clipboard::Text(target), {.concealed = action.concealed});
    }
    closeWindow(ctx);
    break;
  }
  case ActionType::RevealPath: {
    auto *appDb = ctx->services->appDb();
    bool const revealed = appDb && appDb->showInFileBrowser(std::filesystem::path(action.target), true);
    if (revealed) {
      closeWindow(ctx);
    } else if (toast) {
      toast->failure(QCoreApplication::translate("SearchIndexActions", "Failed to reveal in file browser"));
    }
    break;
  }
  case ActionType::LaunchCommand: {
    auto const entrypoint = EntrypointId::fromSerialized(action.target);
    if (!entrypoint.isValid() || !ctx->navigation) {
      if (toast) {
        toast->failure(QCoreApplication::translate("SearchIndexActions", "Failed to open command"));
      }
      break;
    }
    LaunchProps props;
    if (action.fallbackText) props.fallbackText = QString::fromStdString(*action.fallbackText);
    props.source = LaunchSource::Launcher;
    if (!ctx->navigation->activateEntrypoint(entrypoint,
                                             {.props = std::move(props), .toggleIfAlreadyActive = false}) &&
        toast) {
      toast->failure(QCoreApplication::translate("SearchIndexActions", "Failed to open command"));
    }
    break;
  }
  case ActionType::Deeplink: {
    IpcCommandHandler handler(*ctx);
    if (auto result = handler.handleUrl(QUrl(target)); !result && toast) {
      toast->failure(QCoreApplication::translate("SearchIndexActions", "Failed to open deeplink"),
                     QString::fromStdString(result.error()));
    }
    break;
  }
  }
}

} // namespace detail

inline ImageURL resolveIndexIcon(const std::optional<std::string> &itemIcon,
                                 const std::optional<std::string> &sourceIcon, ActionType actionType) {
  if (itemIcon) {
    if (auto icon = detail::resolveSingleIcon(*itemIcon)) return *icon;
  }
  if (sourceIcon) {
    if (auto icon = detail::resolveSingleIcon(*sourceIcon)) return *icon;
  }
  return ImageURL::builtin(detail::fallbackIcon(actionType));
}

inline std::unique_ptr<ActionPanelState> buildActionPanel(const IndexedItem &item,
                                                          const ApplicationContext *ctx) {
  (void)ctx;

  auto const &action = item.action;
  auto const target = QString::fromStdString(action.target);

  auto panel = std::make_unique<ListActionPanelState>();
  auto *primary = panel->createSection();

  auto *primaryAction = new StaticAction(
      detail::primaryActionTitle(item), resolveIndexIcon(item.icon, item.sourceIcon, action.type),
      [item](ApplicationContext *actx) { detail::executePrimaryAction(item, actx); });
  primaryAction->setPrimary(true);
  primary->addAction(primaryAction);

  switch (action.type) {
  case ActionType::OpenUrl:
    primary->addAction(new CopyToClipboardAction(
        Clipboard::Text(target), QCoreApplication::translate("SearchIndexActions", "Copy URL")));
    break;
  case ActionType::OpenPath:
    primary->addAction(new FileActions::RevealFileInFolderAction(std::filesystem::path(action.target)));
    primary->addAction(new CopyToClipboardAction(
        Clipboard::Text(target), QCoreApplication::translate("SearchIndexActions", "Copy Path")));
    break;
  case ActionType::RevealPath: {
    auto *open =
        new StaticAction(QCoreApplication::translate("SearchIndexActions", "Open"),
                         ImageURL::builtin(BuiltinIcon::BlankDocument), [target](ApplicationContext *actx) {
                           if (!actx || !actx->services || !actx->services->appDb()) return;
                           if (actx->services->appDb()->openTarget(target)) {
                             detail::closeWindow(actx);
                           } else {
                             detail::showFailure(actx, QCoreApplication::translate("SearchIndexActions",
                                                                                   "Failed to open file"));
                           }
                         });
    primary->addAction(open);
    primary->addAction(new CopyToClipboardAction(
        Clipboard::Text(target), QCoreApplication::translate("SearchIndexActions", "Copy Path")));
    break;
  }
  case ActionType::CopyText: {
    auto *paste = new PasteToFocusedWindowAction(Clipboard::Text(target));
    paste->setConcealed(action.concealed);
    primary->addAction(paste);
    break;
  }
  case ActionType::PasteText:
    primary->addAction(new CopyToClipboardAction(
        Clipboard::Text(target), QCoreApplication::translate("SearchIndexActions", "Copy to Clipboard"),
        {.concealed = action.concealed}));
    break;
  case ActionType::LaunchCommand:
  case ActionType::Deeplink:
    break;
  }

  auto *meta = panel->createSection();

  meta->addAction(new CopyToClipboardAction(Clipboard::Text(QString::fromStdString(item.title)),
                                            QCoreApplication::translate("SearchIndexActions", "Copy Title")));

  auto *removeAct = new StaticAction(
      QCoreApplication::translate("SearchIndexActions", "Remove from Index"),
      ImageURL::builtin(BuiltinIcon::Trash), [item](ApplicationContext *actx) {
        if (!actx || !actx->services || !actx->services->searchIndex()) return;
        auto *toast = actx->services->toastService();
        std::array<std::string, 1> ids{item.id};
        auto result =
            actx->services->searchIndex()->removeItems(item.source, std::span<const std::string>(ids));
        if (!result && toast) {
          toast->failure(QCoreApplication::translate("SearchIndexActions", "Failed to remove from index"),
                         QString::fromStdString(result.error()));
        } else if (toast) {
          toast->success(QCoreApplication::translate("SearchIndexActions", "Removed from index"));
        }
      });
  removeAct->setStyle(AbstractAction::Style::Danger);
  meta->addAction(removeAct);

  return panel;
}

} // namespace search_index
