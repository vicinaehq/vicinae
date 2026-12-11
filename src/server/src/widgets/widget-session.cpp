#include "widgets/widget-session.hpp"
#include <QCoreApplication>
#include <QPointer>
#include "common/context.hpp"
#include "extension/api/event-core-service.hpp"
#include "extension/api/ui-service.hpp"
#include "extension/extension-command-runtime.hpp"
#include "extension/extension-preferences.hpp"
#include "extension/extension-widget.hpp"
#include "extension/manager/extension-manager.hpp"
#include "generated/manager.hpp"
#include "glaze-qt.hpp"
#include "service-registry.hpp"
#include "services/asset-resolver/asset-resolver.hpp"
#include "services/root-item-manager/root-item-manager.hpp"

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
  m_bus = std::make_unique<ExtensionManagerBus>(*m_ctx.services->extensionManager());
  m_transport = std::make_unique<tsapi::RpcTransport>(*m_bus);

  const auto server = createExtensionServer(m_ctx, *m_transport, m_widget);
  m_ui = server.ui;
  m_eventCore = server.eventCore;
  m_server = server.server;
  m_ui->setRenderSink([this](const RenderModel &model) { handleRender(model); });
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

  const auto *services = m_ctx.services;
  auto opts = loadOptions(m_ctx, *m_widget);
  opts.mode = manager::CommandMode::Widget;
  opts.preferences = preferences::forLaunch(m_widget->preferenceValues(*services->rootItemManager()),
                                            m_widget->mergedPreferences(), *services->appDb());
  opts.arguments = glz::generic::object_t{};
  opts.launch_type = manager::LaunchType::Background;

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

  // bound to the manager: a session stopped and deleted before the reply still unloads the worker it started
  manager->client().manager()->load(opts).then(
      manager,
      [self = QPointer(this), manager](const std::expected<manager::LoadResponse, std::string> &res) {
        if (!self || !self->m_running) {
          if (res) manager->client().manager()->unload(res->session_id);
          return;
        }
        if (!res) {
          self->fail(QString::fromStdString(res.error()));
          return;
        }
        self->m_sessionId = res->session_id;
        self->m_bus->setSessionId(self->m_sessionId);
        manager->client()
            .manager()
            ->ready(self->m_sessionId)
            .then(self, [self](const std::expected<manager::LaunchResult, std::string> &launch) {
              if (!launch) {
                self->fail(QString::fromStdString(launch.error()));
              } else if (launch->error) {
                self->fail(errorMessage(*launch->error));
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
