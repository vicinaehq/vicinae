#pragma once
#include <QJsonArray>
#include <QObject>
#include <QTimer>
#include <chrono>
#include <memory>
#include <optional>
#include <string>
#include "extension/model/model-parser.hpp"
#include "generated/tsapi.hpp"

struct ApplicationContext;
class ExtensionWidgetCommand;
class ExtensionManagerBus;
class ExtUIService;
class ExtEventCoreService;

/**
 * One run of a widget in the extension runtime, from its launch until it is stopped.
 * A run is complete once the widget renders with `isLoading={false}`.
 */
class WidgetSession : public QObject {
  Q_OBJECT

signals:
  void rendered(const WidgetModel &model);
  // the run stopped: a render error, a crash, a timeout. The session is unusable afterwards.
  void failed(const QString &error);

public:
  static constexpr std::chrono::seconds BACKGROUND_TIMEOUT{30};
  static constexpr std::chrono::seconds VISIBLE_TIMEOUT{60};

  WidgetSession(ApplicationContext &ctx, std::shared_ptr<ExtensionWidgetCommand> widget,
                QObject *parent = nullptr);
  ~WidgetSession() override;

  void start(std::chrono::milliseconds timeout);
  void stop();

  bool isRunning() const { return m_running; }
  bool isComplete() const { return m_complete; }

  // runs a handler of the current render, such as an action's
  void activate(const QString &handler, const QJsonArray &args = {});

  const std::shared_ptr<ExtensionWidgetCommand> &widget() const { return m_widget; }

private:
  void initialize();
  void handleRender(const RenderModel &model);
  void fail(const QString &error);

  ApplicationContext &m_ctx;
  std::shared_ptr<ExtensionWidgetCommand> m_widget;
  std::unique_ptr<ExtensionManagerBus> m_bus;
  std::unique_ptr<tsapi::RpcTransport> m_transport;
  tsapi::Server *m_server = nullptr;
  ExtUIService *m_ui = nullptr;
  ExtEventCoreService *m_eventCore = nullptr;
  QTimer m_timeout;
  std::string m_sessionId;
  bool m_running = false;
  bool m_complete = false;
};
