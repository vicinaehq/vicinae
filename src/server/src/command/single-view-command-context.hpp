#pragma once
#include "command/command-controller.hpp"
#include "command/command-database.hpp"
#include "command/command.hpp"
#include "command/command-types.hpp"
#include "ui/views/base-view.hpp"
#include "ui/views/qml-view-host.hpp"
#include "navigation-controller.hpp"

/**
 * A command whose single view is written in QML, named by its component.
 */
class QmlViewCommandContext : public CommandContext {
public:
  QmlViewCommandContext(const std::shared_ptr<AbstractCmd> &command, QString component)
      : CommandContext(command), m_component(std::move(component)) {}

  void load(const LaunchProps &props) override {
    context()->navigation->pushView(new QmlViewHost(m_component));
  }

private:
  QString m_component;
};

class BuiltinQmlViewCommand : public BuiltinCommand {
public:
  virtual QString viewComponent() const = 0;

  CommandMode mode() const final { return CommandMode::CommandModeView; }
  CommandContext *createContext(const std::shared_ptr<AbstractCmd> &command) const override {
    return new QmlViewCommandContext(command, viewComponent());
  }
};

class CallbackContext : public CommandContext {
  using Callback = std::function<void(const LaunchProps &props, ApplicationContext *)>;

  Callback m_cb;

public:
  void load(const LaunchProps &props) override { m_cb(props, context()); }

  CallbackContext(const std::shared_ptr<AbstractCmd> &command, const Callback &cb)
      : CommandContext(command), m_cb(cb) {}
};

class BuiltinCallbackCommand : public BuiltinCommand {
public:
  CommandMode mode() const override { return CommandMode::CommandModeNoView; }

  /**
   * The code to execute when running the command.
   * The command controller that is passed over is only valid for the time
   * of the execution.
   * You can, however, access the global application state by calling the
   * `context` method of the controller.
   */
  virtual void execute(CommandController &controller) const {}

  CommandContext *createContext(const std::shared_ptr<AbstractCmd> &command) const override {
    return new CallbackContext(command, [this, command](auto &&props, auto &&ctx) {
      CommandController ctrl(*ctx, *command, props);
      execute(ctrl);
    });
  }
};

/**
 * A view command gated by some logic
 */
class GuardedBuiltinCallbackCommand : public BuiltinCallbackCommand {
  CommandMode mode() const override { return CommandMode::CommandModeView; }
};
