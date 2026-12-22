#pragma once
#include <QTimer>
#include <chrono>
#include "command/command.hpp"
#include "command/command-types.hpp"
#include "extension/extension-command.hpp"
#include "extension/manager/extension-manager.hpp"
#include "extension/model/model-parser.hpp"
#include "generated/tsapi.hpp"
#include "services/search-index/search-index-types.hpp"
#include <expected>
#include <functional>
#include <glaze/json/generic.hpp>
#include <qlogging.h>

class ExtUIService;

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
  using RenderTapResult = std::expected<search_index::UpsertResult, std::string>;
  using RenderTapCallback = std::function<void(RenderTapResult)>;

  struct ToolCall {
    glz::generic input;
  };

  static constexpr std::chrono::minutes HEADLESS_TIMEOUT{1};
  static constexpr std::chrono::seconds HEADLESS_RENDER_TAP_TIMEOUT{15};

private:
  void initialize();
  PreferenceValues resolvePreferenceValues(PreferenceValues values) const;
  std::optional<std::string> missingRequiredPreference(const PreferenceValues &values) const;
  void handleHeadlessRender(const RenderModel &model);
  void commitRenderTap(const search_index::UpsertRequest &req);
  void finish(RunResult result);
  void finishRenderTap(RenderTapResult result);

public:
  void load(const LaunchProps &props) override;
  void unload() override;

  // the runtime deletes itself once the command finishes
  void setHeadless(RunCallback onFinished) {
    m_headless = true;
    m_onFinished = std::move(onFinished);
  }
  void setHeadlessRenderTap(RenderTapCallback onFinished,
                            std::chrono::milliseconds timeout = HEADLESS_RENDER_TAP_TIMEOUT) {
    m_headless = true;
    m_renderTapOnly = true;
    m_renderTapTimeout = timeout;
    m_onRenderTapFinished = std::move(onFinished);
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
  bool m_renderTapOnly = false;
  bool m_unloaded = false;
  bool m_assetPathRegistered = false;
  bool m_headlessDropdownFired = false;
  std::chrono::milliseconds m_renderTapTimeout{HEADLESS_RENDER_TAP_TIMEOUT};
  RunCallback m_onFinished;
  RenderTapCallback m_onRenderTapFinished;
  QTimer m_timeout;
  QTimer m_dropdownTapFallback;
  std::optional<search_index::UpsertRequest> m_pendingDropdownTap;
  std::optional<ToolCall> m_toolCall;
};
