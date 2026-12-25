#include <chrono>
#include "extension-command-runtime.hpp"
#include "extension/extension-preferences.hpp"
#include "extension/extension-render-tap.hpp"
#include "ui/views/view-utils.hpp"
#include "services/search-index/search-index-service.hpp"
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
#include <QPointer>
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

void ExtensionCommandRuntime::initialize() {
  auto manager = context()->services->extensionManager();

  m_bus = std::make_unique<ExtensionManagerBus>(*manager);
  m_logger = std::make_unique<ExtensionLogger>();
  m_transport = std::make_unique<tsapi::RpcTransport>(*m_bus);

  if (!m_renderTapOnly) {
    RelativeAssetResolver::instance()->addPath(m_command->assetPath());
    m_assetPathRegistered = true;
  }

  m_isDevMode = manager->hasDevelopmentSession(m_command->extensionId());

  QString const storageNamespace = QString("%1:data").arg(m_command->uniqueId().provider.c_str());

  auto services = context()->services;
  auto &ctx = *context();

  auto *eventCore = new ExtEventCoreService(*m_transport);
  auto *app = new ExtApplicationService(*m_transport, *services->appDb(), *services->trash());
  m_ui = new ExtUIService(*m_transport, context()->navigation.get(), m_command, eventCore,
                          *services->toastService(), *services->selectionService());
  if (m_renderTapOnly) {
    m_ui->setHeadlessRenderSink([this](const RenderModel &model) { handleHeadlessRender(model); });
    m_dropdownTapFallback.setSingleShot(true);
    m_dropdownTapFallback.setInterval(std::chrono::milliseconds(400));
    connect(&m_dropdownTapFallback, &QTimer::timeout, this, [this] {
      if (m_pendingDropdownTap) {
        auto pending = std::exchange(m_pendingDropdownTap, std::nullopt);
        commitRenderTap(*pending);
      }
    });
  }
  if (m_headless) {
    m_timeout.setSingleShot(true);
    m_timeout.setInterval(m_renderTapOnly ? m_renderTapTimeout : HEADLESS_TIMEOUT);
    connect(&m_timeout, &QTimer::timeout, this, [this] {
      cancel(QCoreApplication::translate("ExtensionCommandRuntime", "The command timed out.").toStdString());
    });
    m_timeout.start();
  }
  auto *wm = new ExtWindowManagementService(*m_transport, *services->windowManager(), *services->appDb(),
                                            *services->appRuntime(), *ctx.navigation);
  auto *clipboard = new ExtClipboardService(*m_transport, *services->clipman(), *services->pasteService());
  auto *storage = new ExtStorageService(*m_transport, *services->localStorage(), storageNamespace);
  auto *fileSearch = new ExtFileSearchService(*m_transport, *services->fileService());
  auto *command = new ExtCommandService(*m_transport, m_command, services->rootItemManager(), *ctx.settings,
                                        *ctx.navigation);
  auto *oauth = new ExtOAuthService(*m_transport, m_command->extensionId(), ctx, m_headless);
  auto wallpaper = new ExtWallpaperService(*m_transport, *services->wallpaperManager());
  auto browserExtension = new ExtBrowserExtensionService(*m_transport, *services->browserExtension());
  auto *ai = new ExtensionAIRouter(*m_transport, *services->ai(), *services->config());

  m_server = new tsapi::Server(*m_transport, app, m_ui, wm, clipboard, storage, fileSearch, command, oauth,
                               wallpaper, browserExtension, eventCore, ai);
  m_server->setLogger(m_logger.get());
  m_server->setParent(this);
}

// app pickers are stored as app ids, but extensions expect the `Application` shape of the applications
// API. A manifest default is not always an id, because it can also be a path or an application name.
PreferenceValues ExtensionCommandRuntime::resolvePreferenceValues(PreferenceValues values) const {
  auto *appDb = context()->services->appDb();

  const auto resolve = [&](const std::string &reference) -> glz::generic {
    const auto target = QString::fromStdString(reference);
    auto app = appDb->find(target);
    if (!app) app = appDb->findByPathOrName(target);
    if (!app) return {};
    return glz::generic::object_t{
        {"id", app->id().toStdString()},
        {"name", app->displayName().toStdString()},
        {"icon", app->iconUrl().toString().toStdString()},
        {"path", app->path().string()},
    };
  };

  auto resolved =
      preferences::resolveApplications(std::move(values), m_command->mergedPreferences(), resolve);

  // An unset preference is left out rather than sent as null, because an extension reads it as
  // `const { pref = fallback } = getPreferenceValues()` and a default only applies to a missing key.
  for (auto it = resolved.begin(); it != resolved.end();) {
    if (it->second.is_null()) {
      it = resolved.erase(it);
    } else {
      ++it;
    }
  }

  return resolved;
}

void ExtensionCommandRuntime::load(const LaunchProps &props) {
  initialize();

  const auto preferenceValues =
      resolvePreferenceValues(m_command->preferenceValues(*context()->services->rootItemManager()));

  if (const auto missing = missingRequiredPreference(preferenceValues); m_headless && missing) {
    cancel(QCoreApplication::translate("ExtensionCommandRuntime",
                                       "Set the \"%1\" preference in extension settings first.")
               .arg(QString::fromStdString(*missing))
               .toStdString());
    return;
  }

  auto manager = context()->services->extensionManager();
  manager::LoadOptions opts;

  if (m_command->mode() == CommandModeView) {
    // We push the first view immediately, waiting for the initial render to come
    // in and "hydrate" it.
    m_server->UI()->pushView();
  }

  if (m_isDevMode) {
    if (!m_headless)
      context()->navigation->setNavigationSuffixIcon(
          ImageURL::builtin(BuiltinIcon::Hammer).setFill(SemanticColor::Green));
    opts.env = manager::CommandEnv::Development;
  } else {
    opts.env = manager::CommandEnv::Production;
  }

  opts.entrypoint = m_command->manifest().entrypoint.string();

  if (m_toolCall) {
    opts.mode = manager::CommandMode::Tool;
  } else if (m_command->mode() == CommandMode::CommandModeView) {
    opts.mode = manager::CommandMode::View;
  } else {
    opts.mode = manager::CommandMode::NoView;
  }

  opts.cwd = props.cwd.transform([](const QString &s) { return s.toStdString(); });
  opts.fallbackText = props.fallbackText.transform([](const QString &s) { return s.toStdString(); });
  opts.extract_primary_action =
      m_renderTapOnly || context()->services->rootItemManager()->isIndexedInRootSearch(m_command->uniqueId());
  opts.extension_id = m_command->extensionId().toStdString();
  opts.vicinae_path = Omnicast::dataDir().string();
  opts.command_name = m_command->commandId().toStdString();
  opts.extension_name = m_command->repositoryName().toStdString();
  opts.owner_or_author_name = m_command->author().toStdString();
  opts.is_raycast = m_command->isRaycast();
  opts.preferences = preferenceValues;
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

  opts.capabilities.browserExtension = !context()->services->browserExtension()->browsers().empty();
  opts.capabilities.windowManagement = context()->services->windowManager()->isCapable();
  opts.capabilities.wallpaper = context()->services->wallpaperManager()->canSetWallpaper();
  opts.capabilities.fileSearch = context()->services->fileService()->isAvailable();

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

  // Parent the load watcher to the manager so that if this runtime times out or unloads before
  // `load()` resolves, we still observe the session_id and unload the orphaned worker.
  auto *watcher = new QFutureWatcher<std::expected<manager::LoadResponse, std::string>>(manager);
  QPointer<ExtensionCommandRuntime> self(this);
  QPointer<ExtensionManager> mgr(manager);

  connect(manager, &ExtensionManager::extensionMessageReceived, this,
          [this](const std::string &sessionId, std::string_view data) {
            if (m_unloaded || sessionId != m_sessionId) return; // not for us
            m_server->route(data);
          });

  connect(manager, &ExtensionManager::extensionCrashed, this,
          [this](const std::string &sessionId, const std::string &reason) {
            if (m_unloaded || sessionId != m_sessionId) return;

            qCritical() << "Got crash" << reason;

            finish(std::unexpected(reason));
            if (m_headless) return;

            auto &nav = context()->navigation;

            nav->popToRoot();
            nav->pushView(new ExtensionErrorViewHost(QString::fromStdString(reason)));
            nav->setNavigationTitle(QString("%1 - Crash handler").arg(m_command->name()));
            nav->setNavigationIcon(m_command->iconUrl());
          });

  connect(watcher, &QFutureWatcherBase::finished, manager, [self, mgr, watcher]() {
    if (!watcher->isCanceled()) {
      auto res = watcher->result();

      if (!self || self->m_unloaded) {
        if (res && mgr) { mgr->client().manager()->unload(res->session_id); }
      } else if (!res) {
        qWarning() << "Failed to load extension" << res.error();
        self->finish(std::unexpected(res.error()));
      } else {
        self->m_sessionId = res->session_id;
        self->m_bus->setSessionId(self->m_sessionId);
        mgr->client()
            .manager()
            ->ready(res->session_id)
            .then(self.data(), [self](const std::expected<manager::LaunchResult, std::string> &launch) {
              if (!self || self->m_unloaded) return;
              if (!launch) {
                self->finish(std::unexpected(launch.error()));
              } else if (launch->error) {
                self->finish(std::unexpected(*launch->error));
              } else if (!self->m_renderTapOnly) {
                self->finish(launch->output.value_or(""));
              }
            });
      }
    }

    watcher->deleteLater();
  });

  watcher->setFuture(manager->client().manager()->load(opts));
}

std::optional<std::string>
ExtensionCommandRuntime::missingRequiredPreference(const PreferenceValues &values) const {
  for (const auto &pref : m_command->mergedPreferences()) {
    if (!pref.required()) continue;
    const auto *value = preferences::find(values, pref.name().toStdString());
    if (!value || preferences::isEmpty(*value)) return pref.title().toStdString();
  }
  return std::nullopt;
}

void ExtensionCommandRuntime::commitRenderTap(const search_index::UpsertRequest &req) {
  auto *searchIndex = context()->services->searchIndex();
  if (!searchIndex) {
    finishRenderTap(std::unexpected("search index service unavailable"));
    return;
  }

  finishRenderTap(searchIndex->upsert(req));
}

void ExtensionCommandRuntime::handleHeadlessRender(const RenderModel &model) {
  if (!m_renderTapOnly || !m_onRenderTapFinished || m_unloaded) return;

  auto triggerDropdownIfNeeded = [this](const DropdownModel *dropdown) -> bool {
    if (!dropdown || m_headlessDropdownFired || !dropdown->onChange) return false;

    QString value;
    if (dropdown->value) {
      value = QString::fromStdString(*dropdown->value);
    } else if (dropdown->defaultValue) {
      value = QString::fromStdString(*dropdown->defaultValue);
    } else if (auto first = qml::firstDropdownItemValue(dropdown->children)) {
      value = *first;
    }

    if (!value.isEmpty()) {
      m_headlessDropdownFired = true;
      m_ui->notifyHandler(*dropdown->onChange, {value});
      return true;
    }
    return false;
  };

  extension_render_tap::TapCommandContext tap;
  tap.entrypointId = std::string{m_command->uniqueId()};
  tap.commandTitle = m_command->name().toStdString();
  tap.assetDir = m_command->assetPath();

  if (auto iconUrl = m_command->iconUrl(); iconUrl.type() != ImageURLType::Invalid) {
    auto icon = iconUrl.url().toString().toStdString();
    if (!icon.empty()) tap.icon = std::move(icon);
  }

  bool firedDropdownNow = false;
  std::optional<search_index::UpsertRequest> req;
  if (auto *list = std::get_if<ListModel>(&model)) {
    if (list->searchBarAccessory) {
      firedDropdownNow = triggerDropdownIfNeeded(std::get_if<DropdownModel>(&*list->searchBarAccessory));
    }
    req = extension_render_tap::buildListUpsertRequest(*list, tap, "", true);
  } else if (auto *grid = std::get_if<GridModel>(&model)) {
    if (grid->searchBarAccessory) {
      firedDropdownNow = triggerDropdownIfNeeded(std::get_if<DropdownModel>(&*grid->searchBarAccessory));
    }
    req = extension_render_tap::buildGridUpsertRequest(*grid, tap, "", true);
  }

  // If dropdown onChange was just fired on this initial frame, defer committing briefly so the
  // extension can process onChange and emit its dropdown-settled render first.
  if (firedDropdownNow) {
    if (req) {
      m_pendingDropdownTap = std::move(req);
      m_dropdownTapFallback.start();
    }
    return;
  }

  // Any subsequent render supersedes the pre-dropdown fallback (e.g., extension entered isLoading=true).
  if (m_dropdownTapFallback.isActive()) {
    m_dropdownTapFallback.stop();
    m_pendingDropdownTap.reset();
  }

  if (!req) return;
  commitRenderTap(*req);
}

void ExtensionCommandRuntime::finish(RunResult result) {
  if (m_onRenderTapFinished) {
    if (!result) {
      finishRenderTap(std::unexpected(std::move(result.error())));
    } else {
      finishRenderTap(std::unexpected("command finished without rendering indexable items"));
    }
    return;
  }
  if (!m_onFinished) return;
  m_timeout.stop();
  std::exchange(m_onFinished, nullptr)(std::move(result));
  unload();
  deleteLater();
}

void ExtensionCommandRuntime::finishRenderTap(RenderTapResult result) {
  if (!m_onRenderTapFinished) return;
  m_timeout.stop();
  m_dropdownTapFallback.stop();
  m_pendingDropdownTap.reset();
  std::exchange(m_onRenderTapFinished, nullptr)(std::move(result));
  unload();
  deleteLater();
}

void ExtensionCommandRuntime::unload() {
  if (m_unloaded) return;
  m_unloaded = true;
  m_timeout.stop();
  m_dropdownTapFallback.stop();
  m_pendingDropdownTap.reset();

  if (m_ui && m_renderTapOnly) { m_ui->stopHeadless(); }
  if (std::exchange(m_assetPathRegistered, false)) {
    RelativeAssetResolver::instance()->removePath(m_command->assetPath());
  }

  auto manager = context()->services->extensionManager();
  auto toast = context()->services->toastService();

  // make sure we are not carrying any loading state outside of the command
  // it's fine to let other toasts dismiss themselves automatically after the default timeout.
  if (!m_renderTapOnly) {
    if (auto const current = toast->currentToast()) {
      if (current->priority() == ToastStyle::Dynamic) toast->clear();
    }
  }

  if (!m_sessionId.empty()) {
    auto session = std::exchange(m_sessionId, {});
    manager->client().manager()->unload(session);
  }

  if (!m_headless) context()->navigation->setNavigationSuffixIcon(std::nullopt);
}

ExtensionCommandRuntime::ExtensionCommandRuntime(const std::shared_ptr<ExtensionCommand> &command)
    : CommandContext(command), m_command(command) {}
