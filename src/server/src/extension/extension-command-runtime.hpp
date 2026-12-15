#pragma once
#include <QTimer>
#include <chrono>
#include "command/command.hpp"
#include "command/command-types.hpp"
#include "extension/extension-command.hpp"
#include "extension/manager/extension-manager.hpp"
#include "generated/tsapi.hpp"
#include <expected>
#include <functional>
#include <glaze/json/generic.hpp>
#include <qlogging.h>

class ExtUIService;
class ExtEventCoreService;
struct ApplicationContext;

struct ExtensionServer {
  tsapi::Server *server = nullptr;
  ExtUIService *ui = nullptr;
  ExtEventCoreService *eventCore = nullptr;
};

// the extension API a run of `command` is served over `transport`
ExtensionServer createExtensionServer(ApplicationContext &ctx, tsapi::RpcTransport &transport,
                                      const std::shared_ptr<ExtensionCommand> &command);

// what a run of `command` loads with, but its mode, launch type, arguments and preferences
manager::LoadOptions loadOptions(const ApplicationContext &ctx, const ExtensionCommand &command);

class ExtensionManagerBus : public tsapi::AbstractTransport {
public:
  ExtensionManagerBus(ExtensionManager &manager) : m_manager(manager) {}

  void send(std::string_view data) override {
    m_manager.client().manager()->messageExtension(m_sessionId, std::string{data});
  }

  void setSessionId(std::string str) { m_sessionId = std::move(str); }

private:
  ExtensionManager &m_manager;
  std::string m_sessionId;
};

class ExtensionLogger : public tsapi::AbstractLogger {
  void onRequest(std::string_view method) override { qDebug() << "-->" << method; }
  void onResponse(std::string_view method, bool ok, double latencyMs) override {
    qDebug() << "<-- " << method << latencyMs << "ms" << (ok ? "OK" : "ERROR");
  }
  void onEvent(std::string_view method) override { qDebug() << "--> " << method; }
};

class ExtensionCommandRuntime : public CommandContext {
public:
  using RunResult = std::expected<std::string, std::string>;
  using RunCallback = std::function<void(RunResult)>;

  struct ToolCall {
    glz::generic input;
  };

  static constexpr std::chrono::minutes HEADLESS_TIMEOUT{1};

private:
  void initialize();
  void finish(RunResult result);

public:
  void load(const LaunchProps &props) override;
  void unload() override;

  // the runtime deletes itself once the command finishes
  void setHeadless(RunCallback onFinished) {
    m_headless = true;
    m_onFinished = std::move(onFinished);
  }
  void cancel(std::string reason) { finish(std::unexpected(std::move(reason))); }

  void setToolCall(ToolCall call) { m_toolCall = std::move(call); }

  ExtensionCommandRuntime(const std::shared_ptr<ExtensionCommand> &command);

private:
  std::unique_ptr<ExtensionManagerBus> m_bus;
  std::unique_ptr<ExtensionLogger> m_logger;
  std::unique_ptr<tsapi::RpcTransport> m_transport;
  std::shared_ptr<ExtensionCommand> m_command;
  tsapi::Server *m_server = nullptr;
  ExtUIService *m_ui = nullptr;

  std::string m_sessionId;
  bool m_isDevMode = false;
  bool m_headless = false;
  RunCallback m_onFinished;
  QTimer m_timeout;
  std::optional<ToolCall> m_toolCall;
};
