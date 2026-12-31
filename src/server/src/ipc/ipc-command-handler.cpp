#include "ipc/ipc-command-handler.hpp"
#include "command/command-types.hpp"
#include <QDebug>
#include <QFutureWatcher>
#include "common/entrypoint.hpp"
#include "services/oauth/oauth-service.hpp"
#include "theme/theme-db.hpp"
#include "services/root-item-manager/root-item-manager.hpp"
#include "services/toast/toast-service.hpp"
#include "ui/settings/settings-controller.hpp"
#include "services/extension-registry/extension-registry.hpp"
#include <algorithm>
#include <QGuiApplication>
#include <format>
#include <qfuturewatcher.h>
#include <qlogging.h>
#include <qobjectdefs.h>
#include "extension/manager/extension-manager.hpp"
#include <qurl.h>
#include <qurlquery.h>
#include <qjsondocument.h>
#include <qjsonobject.h>
#include <qjsonarray.h>
#include "navigation-controller.hpp"
#include "service-registry.hpp"
#include "theme/theme.hpp"
#include "builtins/dictation/dictation.hpp"
#include "builtins/root/provider-search-view-host.hpp"
#include "builtins/raycast/raycast-store-detail-host.hpp"
#include "builtins/vicinae/vicinae-store-detail-host.hpp"
#include "services/dictation/dictation-service.hpp"
#include "services/toast/toast.hpp"
#include "vicinae.hpp"

std::expected<void, std::string> IpcCommandHandler::handleUrl(const QUrl &url) {
  if (!Omnicast::APP_SCHEMES.contains(url.scheme())) {
    return std::unexpected("Unsupported url scheme " + url.scheme().toStdString());
  }

  qDebug() << "got deeplink" << url.toString();

  // Keep the query percent-encoded here: QUrlQuery needs the raw '&'/'=' delimiters to split
  // pairs correctly. Each value is fully decoded on retrieval instead.
  QUrlQuery const query(url.query(QUrl::FullyEncoded));

  // Command may be in host (raycast://) or as first part of path (com.raycast:/)
  QString command = url.host();
  QString path = url.path();

  if (command.isEmpty() && !path.isEmpty()) {
    QStringList const pathParts = path.split('/', Qt::SkipEmptyParts);
    if (pathParts.isEmpty()) return std::unexpected("Empty path in deeplink");
    command = pathParts.at(0);
    path = "/" + pathParts.mid(1).join('/');
  }

  // TODO: add a "quit" command to handle graceful shutdown (requires more work than you would expect)
  if (command == "kill") {
    qInfo() << "Killing vicinae server because a new instance was started";
    QCoreApplication::exit(1);
    return {};
  }

  if (command == "ping") { return {}; }

  if (command == "toggle") {
    m_ctx.navigation->toggleWindow();
    if (query.hasQueryItem("fallbackText")) {
      m_ctx.navigation->setSearchText(query.queryItemValue("fallbackText", QUrl::FullyDecoded));
    }
    return {};
  }

  if (command == "settings") {
    if (path == "/open") {
      m_ctx.settings->openWindow();

      if (auto text = query.queryItemValue("tab", QUrl::FullyDecoded); !text.isEmpty()) {
        m_ctx.settings->openTab(text);
      }

      return {};
    }
    if (path == "/close") {
      m_ctx.settings->closeWindow();
      return {};
    }
  }

  if (command == "close") {
    if (!m_ctx.navigation->isWindowOpened()) return std::unexpected("Already closed");

    CloseWindowOptions opts;

    if (auto text = query.queryItemValue("popToRootType", QUrl::FullyDecoded); !text.isEmpty()) {
      if (text == "immediate") { opts.popToRootType = PopToRootType::Immediate; }
      if (text == "suspended") { opts.popToRootType = PopToRootType::Suspended; }
    }

    if (auto text = query.queryItemValue("clearRootSearch", QUrl::FullyDecoded); !text.isEmpty()) {
      opts.clearRootSearch = text == "true" || text == "1";
    }

    m_ctx.navigation->closeWindow(opts);
    return {};
  }

  if (command == "capture-frame") {
    if (!m_ctx.navigation->isWindowOpened()) return std::unexpected("Window is closed");
    m_ctx.navigation->captureFrame();
    return {};
  }

  if (command == "open") {
    if (m_ctx.navigation->isWindowOpened()) return std::unexpected("Already opened");
    if (auto text = query.queryItemValue("popToRoot", QUrl::FullyDecoded); text == "true" || text == "1") {
      m_ctx.navigation->popToRoot();
    }

    m_ctx.navigation->showWindow();

    if (query.hasQueryItem("fallbackText")) {
      m_ctx.navigation->setSearchText(query.queryItemValue("fallbackText", QUrl::FullyDecoded));
    }

    return {};
  }

  if (command == "launch") {
    if (auto item = query.queryItemValue("toggle", QUrl::FullyDecoded);
        item == "true" && m_ctx.navigation->isWindowOpened()) {
      m_ctx.navigation->closeWindow();
      return {};
    }

    auto root = m_ctx.services->rootItemManager();

    std::string str = path.sliced(1).toStdString();

    if (str.ends_with('/')) { str.erase(str.end() - 1); }

    // if the string directly matches a provider, we show a search view
    // for that provider only.
    if (auto provider = root->findProviderById(str.c_str())) {
      m_ctx.navigation->popToRoot({.clearSearch = false});
      m_ctx.navigation->setInstantDismiss();
      m_ctx.navigation->pushView(new ProviderSearchViewHost(*provider));

      if (auto text = query.queryItemValue("fallbackText", QUrl::FullyDecoded); !text.isEmpty()) {
        m_ctx.navigation->setSearchText(text);
      }

      if (!m_ctx.navigation->isRootSearch() && m_ctx.navigation->activeCommand()->isView()) {
        m_ctx.navigation->setBackButtonVisibility(false);
        m_ctx.navigation->showWindow();
      }

      return {};
    }

    // otherwise we just launch the command

    auto idx = str.find_last_of('/');

    if (idx == std::string::npos) { return std::unexpected("Invalid format for launch deeplink"); }

    EntrypointId id{str.substr(0, idx), str.substr(idx + 1)};

    if (!root->findItemById(id)) {
      return std::unexpected{std::format("{} does not refer to a valid entrypoint", std::string{id})};
    }

    ArgumentValues arguments;
    if (query.hasQueryItem("arguments")) {
      QString const argsText = query.queryItemValue("arguments", QUrl::FullyDecoded);
      QJsonParseError parseError;
      QJsonDocument const doc = QJsonDocument::fromJson(argsText.toUtf8(), &parseError);
      if (parseError.error == QJsonParseError::NoError && doc.isObject()) {
        QJsonObject obj = doc.object();
        for (auto it = obj.begin(); it != obj.end(); ++it) {
          arguments.emplace_back(it.key(), it.value().toString());
        }
      } else {
        qWarning() << "Failed to parse arguments JSON:" << parseError.errorString();
      }
    }

    LaunchProps props{.arguments = std::move(arguments),
                      .fallbackText = query.queryItemValue("fallbackText", QUrl::FullyDecoded),
                      .source = LaunchSource::External};

    if (!m_ctx.navigation->activateEntrypoint(id, {.props = props})) {
      return std::unexpected("No primary action for this root item");
    }

    return {};
  }

  if (command == "dictation") {
    const auto verb = path.sliced(1);
    auto *dictation = m_ctx.services->dictation();
    const auto start = [this, dictation]() -> std::expected<void, std::string> {
      if (dictation->hasActiveSession()) return {};
      const EntrypointId id{std::string(Dictation::REPOSITORY_ID), "dictate"};
      if (!m_ctx.navigation->activateEntrypoint(id, {.props = {.source = LaunchSource::External}})) {
        return std::unexpected("Could not start dictation");
      }
      return {};
    };

    if (verb == "start") return start();
    if (verb == "toggle") {
      if (dictation->acceptSession()) return {};
      return start();
    }
    if (verb == "stop") {
      if (!dictation->acceptSession()) return std::unexpected("Not recording");
      return {};
    }
    if (verb == "cancel") {
      if (!dictation->cancelSession()) return std::unexpected("No active dictation");
      return {};
    }
    return std::unexpected("Usage: vicinae://dictation/<start|stop|cancel|toggle>");
  }

  if (command == "pop_current") {
    m_ctx.navigation->popCurrentView();
    return {};
  }

  if (command == "pop_to_root") {
    PopToRootOptions opts;

    if (auto text = query.queryItemValue("clearSearch", QUrl::FullyDecoded); !text.isEmpty()) {
      opts.clearSearch = text == "true" || text == "1";
    }

    m_ctx.navigation->popToRoot(opts);
    return {};
  }

  if (command == "extensions") {
    auto segments = path.sliced(1).split('/', Qt::SkipEmptyParts);

    if (segments.size() != 2) return std::unexpected("Usage: vicinae://extensions/<author>/<extension-name>");

    auto scheme = url.scheme();
    BaseView *host = (scheme == "raycast" || scheme == "com.raycast")
                         ? static_cast<BaseView *>(new RaycastStoreDetailHost(segments[0], segments[1]))
                         : static_cast<BaseView *>(new VicinaeStoreDetailHost(segments[0], segments[1]));

    m_ctx.navigation->popToRoot({.clearSearch = false});
    m_ctx.navigation->pushView(host);
    m_ctx.navigation->showWindow();

    return {};
  }

  if (command == "theme") {
    auto components = path.sliced(1).split('/');
    const auto &verb = components.at(0);

    if (verb == "set") {
      if (components.size() != 2) {
        return std::unexpected("Correct usage is vicinae://theme/set/<theme_id>");
      }

      QString const &id = components.at(1);

      if (!ThemeService::instance().selectTheme(id, *m_ctx.services->config())) {
        return std::unexpected(std::string("theme with id ") + id.toStdString() + " does not exist");
      }

      if (auto text = query.queryItemValue("openWindow", QUrl::FullyDecoded); text == "true" || text == "1") {
        m_ctx.navigation->showWindow();
      }

      return {};
    }
  }

  if (command == "oauth") {
    auto oauth = m_ctx.services->oauthService();
    QString const code = query.queryItemValue("code", QUrl::FullyDecoded);
    QString const state = query.queryItemValue("state", QUrl::FullyDecoded);
    oauth->fullfillRequest(state, code);
    return {};
  }

  if (command == "api") {
    auto registry = m_ctx.services->extensionRegistry();
    auto id = query.queryItemValue("id", QUrl::FullyDecoded);

    if (id.isEmpty()) {
      qWarning() << "Missing valid extension id from URI";
      return {};
    }

    if (path == "/extensions/develop/start") {
      m_ctx.services->extensionManager()->addDevelopmentSession(id);

      qInfo() << "Start extension development session for" << id;
      // the caller should have created or updated a new extension bundle at that point
      // so all we have to do is to rescan.
      // this hook is how we can know to launch an extension in development mode instead of production
      registry->requestScan();
      return {};
    }

    if (path == "/extensions/develop/refresh") {
      qInfo() << "Refreshing extension development for" << id;

      // we just rescan all bundles, we don't really need to do it incrementally for now
      // an extension is "hot reloaded" although state is not preserved (this is a very tricky thing to
      // implement properly)
      registry->requestScan();

      if (auto cmd = m_ctx.navigation->activeCommand(); cmd && cmd->extensionId() == id) {
        qInfo() << "Reloading active command following extension refresh";
        m_ctx.navigation->reloadActiveCommand();
      }

      return {};
    }

    if (path == "/extensions/develop/stop") {
      m_ctx.services->extensionManager()->removeDevelopmentSession(id);
      qInfo() << "Stopping extension development for" << id;
      // stopping a development session doesn't remove the bundle, but if a command
      // from the extension is launched outside of dev mode it's going to be run in
      // the production environment (although the bundle itself won't be optimized for production)
      return {};
    }
  }

  return std::unexpected(std::string("invalid deeplink ") + url.toString().toStdString());
}

IpcCommandHandler::IpcCommandHandler(ApplicationContext &ctx) : m_ctx(ctx) {}
