#include "widgets/widget-session.hpp"
#include <QCoreApplication>
#include "common/context.hpp"
#include "extension/api/ai-service.hpp"
#include "extension/api/application-service.hpp"
#include "extension/api/clipboard-service.hpp"
#include "extension/api/command-service.hpp"
#include "extension/api/event-core-service.hpp"
#include "extension/api/ext-browser-extension-service.hpp"
#include "extension/api/file-search-service.hpp"
#include "extension/api/oauth-service.hpp"
#include "extension/api/storage-service.hpp"
#include "extension/api/ui-service.hpp"
#include "extension/api/wallpaper-service.hpp"
#include "extension/api/wm-service.hpp"
#include "extension/extension-command-runtime.hpp"
#include "extension/extension-preferences.hpp"
#include "extension/extension-widget.hpp"
#include "extension/manager/extension-manager.hpp"
#include "generated/manager.hpp"
#include "glaze-qt.hpp"
#include "service-registry.hpp"
#include "services/app-service/app-service.hpp"
#include "services/asset-resolver/asset-resolver.hpp"
#include "services/root-item-manager/root-item-manager.hpp"
#include "vicinae.hpp"

namespace {

// a crash comes as the stack of what was thrown: the card shows what it says
QString errorMessage(const std::string &reason) {
  auto line = QString::fromStdString(reason).section('\n', 0, 0).trimmed();
  static const QRegularExpression PREFIX(QStringLiteral(R"(^[A-Za-z_$][\w$]*: )"));
  if (const auto match = PREFIX.match(line); match.hasMatch() && match.captured(0).contains("Error"))
    line.remove(0, match.capturedLength());
  return line;
}

} // namespace

WidgetSession::WidgetSession(ApplicationContext &ctx, std::shared_ptr<ExtensionWidgetCommand> widget,
                             QObject *parent)
    : QObject(parent), m_ctx(ctx), m_widget(std::move(widget)) {
  m_timeout.setSingleShot(true);
  connect(&m_timeout, &QTimer::timeout, this,
          [this] { fail(QCoreApplication::translate("WidgetSession", "Widget refresh timed out.")); });
}

// NOLINTBEGIN(bugprone-exception-escape)
WidgetSession::~WidgetSession() { stop(); }
// NOLINTEND(bugprone-exception-escape)

void WidgetSession::initialize() {
  const auto *services = m_ctx.services;
  auto *manager = services->extensionManager();

  m_bus = std::make_unique<ExtensionManagerBus>(*manager);
  m_transport = std::make_unique<tsapi::RpcTransport>(*m_bus);

  const QString storageNamespace = QString("%1:data").arg(m_widget->uniqueId().provider.c_str());

  m_eventCore = new ExtEventCoreService(*m_transport);
  auto *app = new ExtApplicationService(*m_transport, *services->appDb(), *services->trash());
  m_ui = new ExtUIService(*m_transport, m_ctx.navigation.get(), m_widget, m_eventCore,
                          *services->toastService(), *services->selectionService());
  m_ui->setRenderSink([this](const RenderModel &model) { handleRender(model); });
  auto *wm = new ExtWindowManagementService(*m_transport, *services->windowManager(), *services->appDb(),
                                            *services->appRuntime(), *m_ctx.navigation);
  auto *clipboard = new ExtClipboardService(*m_transport, *services->clipman(), *services->pasteService());
  auto *storage = new ExtStorageService(*m_transport, *services->localStorage(), storageNamespace);
  auto *fileSearch = new ExtFileSearchService(*m_transport, *services->fileService());
  auto *command = new ExtCommandService(*m_transport, m_widget, services->rootItemManager(), *m_ctx.settings,
                                        *m_ctx.navigation);
  auto *oauth = new ExtOAuthService(*m_transport, m_widget->extensionId(), m_ctx);
  auto *wallpaper = new ExtWallpaperService(*m_transport, *services->wallpaperManager());
  auto *browserExtension = new ExtBrowserExtensionService(*m_transport, *services->browserExtension());
  auto *ai = new ExtensionAIRouter(*m_transport, *services->ai(), *services->config());

  m_server = new tsapi::Server(*m_transport, app, m_ui, wm, clipboard, storage, fileSearch, command, oauth,
                               wallpaper, browserExtension, m_eventCore, ai);
  m_server->setParent(this);
}

void WidgetSession::start(std::chrono::milliseconds timeout) {
  if (m_running) return;

  auto *manager = m_ctx.services->extensionManager();
  if (!manager->isRunning()) {
    emit failed(QCoreApplication::translate("WidgetSession", "The extension runtime is not running."));
    return;
  }

  initialize();
  m_running = true;
  m_complete = false;
  RelativeAssetResolver::instance()->addPath(m_widget->assetPath());

  const auto *appDb = m_ctx.services->appDb();
  auto values = preferences::resolveApplications(
      m_widget->preferenceValues(*m_ctx.services->rootItemManager()), m_widget->mergedPreferences(),
      [appDb](const std::string &id) -> glz::generic {
        const auto app = appDb->findById(QString::fromStdString(id));
        if (!app) return {};
        return glz::generic::object_t{
            {"id", app->id().toStdString()},
            {"name", app->displayName().toStdString()},
            {"icon", app->iconUrl().toString().toStdString()},
            {"path", app->path().string()},
        };
      });
  for (auto it = values.begin(); it != values.end();) {
    it = it->second.is_null() ? values.erase(it) : std::next(it);
  }

  manager::LoadOptions opts;
  opts.env = manager->hasDevelopmentSession(m_widget->extensionId()) ? manager::CommandEnv::Development
                                                                     : manager::CommandEnv::Production;
  opts.mode = manager::CommandMode::Widget;
  opts.entrypoint = m_widget->manifest().entrypoint.string();
  opts.extension_id = m_widget->extensionId().toStdString();
  opts.vicinae_path = Omnicast::dataDir().string();
  opts.command_name = m_widget->commandId().toStdString();
  opts.extension_name = m_widget->repositoryName().toStdString();
  opts.extension_title = m_widget->repositoryDisplayName().toStdString();
  opts.owner_or_author_name = m_widget->author().toStdString();
  opts.is_raycast = m_widget->isRaycast();
  opts.preferences = std::move(values);
  opts.arguments = glz::generic::object_t{};
  opts.launch_type = manager::LaunchType::Background;
  opts.capabilities.browserExtension = !m_ctx.services->browserExtension()->browsers().empty();
  opts.capabilities.windowManagement = m_ctx.services->windowManager()->isCapable();
  opts.capabilities.wallpaper = m_ctx.services->wallpaperManager()->canSetWallpaper();
  opts.capabilities.fileSearch = m_ctx.services->fileService()->isAvailable();

  connect(manager, &ExtensionManager::extensionMessageReceived, this,
          [this](const std::string &sessionId, std::string_view data) {
            if (sessionId == m_sessionId && m_server) m_server->route(data);
          });
  connect(manager, &ExtensionManager::extensionCrashed, this,
          [this](const std::string &sessionId, const std::string &reason) {
            if (sessionId != m_sessionId) return;
            qWarning() << "Widget" << m_widget->commandId() << "stopped:" << reason;
            fail(errorMessage(reason));
          });

  m_timeout.start(timeout);

  manager->client().manager()->load(opts).then(
      this, [this, manager](const std::expected<manager::LoadResponse, std::string> &res) {
        if (!m_running) {
          if (res) manager->client().manager()->unload(res->session_id);
          return;
        }
        if (!res) {
          fail(QString::fromStdString(res.error()));
          return;
        }
        m_sessionId = res->session_id;
        m_bus->setSessionId(m_sessionId);
        manager->client()
            .manager()
            ->ready(m_sessionId)
            .then(this, [this](const std::expected<manager::LaunchResult, std::string> &launch) {
              if (!launch) {
                fail(QString::fromStdString(launch.error()));
              } else if (launch->error) {
                fail(errorMessage(*launch->error));
              }
            });
      });
}

void WidgetSession::handleRender(const RenderModel &model) {
  if (!m_running) return;

  if (const auto *invalid = std::get_if<InvalidModel>(&model)) {
    // suspended or not rendered yet
    if (invalid->error == EMPTY_VIEW_ROOT) return;
    fail(invalid->error);
    return;
  }

  const auto *widget = std::get_if<WidgetModel>(&model);
  if (!widget) {
    fail(QCoreApplication::translate("WidgetSession", "A widget must return one of the Widget templates."));
    return;
  }

  for (const auto &warning : widget->warnings)
    qWarning() << "Widget" << m_widget->commandId() << ":" << warning;

  if (!widget->isLoading && !m_complete) {
    m_complete = true;
    m_timeout.stop();
  }

  auto rendered = *widget;
  rendered.assets = m_widget->assetPath();
  emit this->rendered(rendered);
}

void WidgetSession::activate(const QString &handler, const QJsonArray &args) {
  if (!m_running || !m_eventCore || m_sessionId.empty()) return;
  m_eventCore->emithandlerActivated(handler.toStdString(), qJsonValueToGlazeGeneric(args).get_array());
}

void WidgetSession::fail(const QString &error) {
  // a run stopped on purpose has nothing more to say
  if (!m_running) return;
  stop();
  emit failed(error);
}

void WidgetSession::stop() {
  m_timeout.stop();
  if (!m_running) return;
  m_running = false;

  RelativeAssetResolver::instance()->removePath(m_widget->assetPath());
  if (!m_sessionId.empty()) m_ctx.services->extensionManager()->client().manager()->unload(m_sessionId);
  m_sessionId.clear();
  disconnect(m_ctx.services->extensionManager(), nullptr, this, nullptr);
}
