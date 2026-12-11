#include <chrono>
#include "extension-command-runtime.hpp"
#include "extension/extension-preferences.hpp"
#include "command/command-types.hpp"
#include "common/context.hpp"
#include "extension/views/extension-error-view-host.hpp"
#include "extension/api/application-service.hpp"
#include "extension/api/ext-browser-extension-service.hpp"
#include "extension/api/clipboard-service.hpp"
#include "extension/api/command-service.hpp"
#include "extension/api/event-core-service.hpp"
#include "extension/api/file-search-service.hpp"
#include "extension/api/oauth-service.hpp"
#include "extension/api/storage-service.hpp"
#include "extension/api/ui-service.hpp"
#include "extension/api/wm-service.hpp"
#include "extension/api/wallpaper-service.hpp"
#include "extension/api/ai-service.hpp"
#include "generated/tsapi.hpp"
#include "glaze-qt.hpp"
#include "service-registry.hpp"
#include "services/app-service/app-service.hpp"
#include "services/asset-resolver/asset-resolver.hpp"
#include <QString>
#include <glaze/json/generic.hpp>
#include <glaze/json/prettify.hpp>
#include <glaze/json/write.hpp>
#include <qfuturewatcher.h>
#include <qlogging.h>
#include <ranges>
#include "services/root-item-manager/root-item-manager.hpp"
#include "extension/manager/extension-manager.hpp"
#include "services/toast/toast.hpp"
#include "vicinae.hpp"
#include "generated/manager.hpp"

ExtensionServer createExtensionServer(ApplicationContext &ctx, tsapi::RpcTransport &transport,
                                      const std::shared_ptr<ExtensionCommand> &command) {
  const auto *services = ctx.services;
  const QString storageNamespace = QString("%1:data").arg(command->uniqueId().provider.c_str());

  auto *eventCore = new ExtEventCoreService(transport);
  auto *app = new ExtApplicationService(transport, *services->appDb(), *services->trash());
  auto *ui = new ExtUIService(transport, ctx.navigation.get(), command, eventCore, *services->toastService(),
                              *services->selectionService());
  auto *wm = new ExtWindowManagementService(transport, *services->windowManager(), *services->appDb(),
                                            *services->appRuntime(), *ctx.navigation);
  auto *clipboard = new ExtClipboardService(transport, *services->clipman(), *services->pasteService());
  auto *storage = new ExtStorageService(transport, *services->localStorage(), storageNamespace);
  auto *fileSearch = new ExtFileSearchService(transport, *services->fileService());
  auto *commands =
      new ExtCommandService(transport, command, services->rootItemManager(), *ctx.settings, *ctx.navigation);
  auto *oauth = new ExtOAuthService(transport, command->extensionId(), ctx);
  auto *wallpaper = new ExtWallpaperService(transport, *services->wallpaperManager());
  auto *browserExtension = new ExtBrowserExtensionService(transport, *services->browserExtension());
  auto *ai = new ExtensionAIRouter(transport, *services->ai(), *services->config());

  return {
      .server = new tsapi::Server(transport, app, ui, wm, clipboard, storage, fileSearch, commands, oauth,
                                  wallpaper, browserExtension, eventCore, ai),
      .ui = ui,
      .eventCore = eventCore,
  };
}

manager::LoadOptions loadOptions(const ApplicationContext &ctx, const ExtensionCommand &command) {
  const auto *services = ctx.services;
  manager::LoadOptions opts;
  opts.env = services->extensionManager()->hasDevelopmentSession(command.extensionId())
                 ? manager::CommandEnv::Development
                 : manager::CommandEnv::Production;
  opts.entrypoint = command.manifest().entrypoint.string();
  opts.extension_id = command.extensionId().toStdString();
  opts.vicinae_path = Omnicast::dataDir().string();
  opts.command_name = command.commandId().toStdString();
  opts.extension_name = command.repositoryName().toStdString();
  opts.extension_title = command.repositoryDisplayName().toStdString();
  opts.owner_or_author_name = command.author().toStdString();
  opts.is_raycast = command.isRaycast();
  opts.capabilities.browserExtension = !services->browserExtension()->browsers().empty();
  opts.capabilities.windowManagement = services->windowManager()->isCapable();
  opts.capabilities.wallpaper = services->wallpaperManager()->canSetWallpaper();
  opts.capabilities.fileSearch = services->fileService()->isAvailable();
  return opts;
}

void ExtensionCommandRuntime::initialize() {
  auto manager = context()->services->extensionManager();

  m_bus = std::make_unique<ExtensionManagerBus>(*manager);
  m_logger = std::make_unique<ExtensionLogger>();
  m_transport = std::make_unique<tsapi::RpcTransport>(*m_bus);

  RelativeAssetResolver::instance()->addPath(m_command->assetPath());

  m_isDevMode = manager->hasDevelopmentSession(m_command->extensionId());

  const auto server = createExtensionServer(*context(), *m_transport, m_command);
  m_ui = server.ui;
  m_server = server.server;
  m_server->setLogger(m_logger.get());
  m_server->setParent(this);

  if (m_headless) {
    m_timeout.setSingleShot(true);
    m_timeout.setInterval(HEADLESS_TIMEOUT);
    connect(&m_timeout, &QTimer::timeout, this, [this] {
      cancel(QCoreApplication::translate("ExtensionCommandRuntime", "The command timed out.").toStdString());
    });
    m_timeout.start();
  }
}

void ExtensionCommandRuntime::load(const LaunchProps &props) {
  initialize();

  const auto *services = context()->services;
  const auto definitions = m_command->mergedPreferences();
  auto preferenceValues = preferences::forLaunch(m_command->preferenceValues(*services->rootItemManager()),
                                                 definitions, *services->appDb());

  if (const auto *missing = preferences::missingRequired(definitions, preferenceValues);
      m_headless && missing) {
    cancel(QCoreApplication::translate("ExtensionCommandRuntime",
                                       "Set the \"%1\" preference in extension settings first.")
               .arg(missing->title())
               .toStdString());
    return;
  }

  auto manager = services->extensionManager();
  auto opts = loadOptions(*context(), *m_command);

  if (m_command->mode() == CommandModeView) {
    // We push the first view immediately, waiting for the initial render to come
    // in and "hydrate" it.
    m_server->UI()->pushView();
  }

  if (m_isDevMode && !m_headless) {
    context()->navigation->setNavigationSuffixIcon(
        ImageURL::builtin(BuiltinIcon::Hammer).setFill(SemanticColor::Green));
  }

  if (m_toolCall) {
    opts.mode = manager::CommandMode::Tool;
  } else if (m_command->mode() == CommandMode::CommandModeView) {
    opts.mode = manager::CommandMode::View;
  } else {
    opts.mode = manager::CommandMode::NoView;
  }

  opts.cwd = props.cwd.transform([](const QString &s) { return s.toStdString(); });
  opts.fallbackText = props.fallbackText.transform([](const QString &s) { return s.toStdString(); });
  opts.preferences = std::move(preferenceValues);
  opts.launch_context = props.launchContext;

  if (m_toolCall) {
    opts.arguments = m_toolCall->input;
  } else {
    opts.arguments = props.arguments |
                     std::views::transform([](auto &&pair) -> std::pair<std::string, std::string> {
                       return {pair.first.toStdString(), pair.second.toStdString()};
                     }) |
                     std::ranges::to<std::unordered_map<std::string, std::string>>();
  }

  // FIXME: relying on the presence of props.cwd to infer CommandLine mode is not
  // very accurate and could break in the future, we probably want to pass the activation
  // mode in the props at some point and map them to the figura types.
  if (props.cwd) {
    opts.launch_type = manager::LaunchType::CommandLine;
  } else if (m_headless) {
    opts.launch_type = manager::LaunchType::Background;
  } else {
    opts.launch_type = manager::LaunchType::User;
  }

  auto watcher = new QFutureWatcher<std::expected<manager::LoadResponse, std::string>>(this);

  connect(manager, &ExtensionManager::extensionMessageReceived, this,
          [this](const std::string &sessionId, std::string_view data) {
            if (sessionId != m_sessionId) return; // not for us
            m_server->route(data);
          });

  connect(manager, &ExtensionManager::extensionCrashed, this,
          [this](const std::string &sessionId, const std::string &reason) {
            if (sessionId != m_sessionId) return;

            qCritical() << "Got crash" << reason;

            finish(std::unexpected(reason));
            if (m_headless) return;

            auto &nav = context()->navigation;

            nav->popToRoot();
            nav->pushView(new ExtensionErrorViewHost(QString::fromStdString(reason)));
            nav->setNavigationTitle(QString("%1 - Crash handler").arg(m_command->name()));
            nav->setNavigationIcon(m_command->iconUrl());
          });

  connect(watcher, &QFutureWatcherBase::finished, this, [this, manager, watcher]() {
    if (!watcher->isCanceled()) {
      auto res = watcher->result();

      if (!res) {
        qWarning() << "Failed to load extension" << res.error();
        finish(std::unexpected(res.error()));
      } else {
        m_sessionId = res->session_id;
        m_bus->setSessionId(m_sessionId);
        manager->client()
            .manager()
            ->ready(res->session_id)
            .then(this, [this](const std::expected<manager::LaunchResult, std::string> &launch) {
              if (!launch) {
                finish(std::unexpected(launch.error()));
              } else if (launch->error) {
                finish(std::unexpected(*launch->error));
              } else {
                finish(launch->output.value_or(""));
              }
            });
      }
    }

    watcher->deleteLater();
  });

  watcher->setFuture(manager->client().manager()->load(opts));
}

void ExtensionCommandRuntime::finish(RunResult result) {
  if (!m_onFinished) return;
  m_timeout.stop();
  std::exchange(m_onFinished, nullptr)(std::move(result));
  unload();
  deleteLater();
}

void ExtensionCommandRuntime::unload() {
  RelativeAssetResolver::instance()->removePath(m_command->assetPath());
  auto manager = context()->services->extensionManager();
  auto toast = context()->services->toastService();

  // make sure we are not carrying any loading state outside of the command
  // it's fine to let other toasts dismiss themselves automatically after the default timeout.
  if (auto const current = toast->currentToast()) {
    if (current->priority() == ToastStyle::Dynamic) toast->clear();
  }

  if (!m_sessionId.empty()) manager->client().manager()->unload(m_sessionId);

  if (!m_headless) context()->navigation->setNavigationSuffixIcon(std::nullopt);
}

ExtensionCommandRuntime::ExtensionCommandRuntime(const std::shared_ptr<ExtensionCommand> &command)
    : CommandContext(command), m_command(command) {}
