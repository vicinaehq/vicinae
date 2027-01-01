#include "wm-extension.hpp"
#include "builtins/wm/window-layout.hpp"
#include "services/builtin-icon/builtin-icon.hpp"
#include "service-registry.hpp"
#include "services/window-manager/abstract-window-manager.hpp"
#include "services/window-manager/window-manager.hpp"
#include "services/toast/toast-service.hpp"
#include "builtins/wm/switch-windows-view-host.hpp"
#include "builtins/wm/switch-workspaces-view-host.hpp"
#include "ui/image/url.hpp"
#include "command/single-view-command-context.hpp"
#include "theme/theme.hpp"
#include <qcontainerfwd.h>
#include "theme/colors.hpp"
#include <QCoreApplication>

namespace {
const auto COLOR = SemanticColor::Blue;

class ToggleFullscreenWindowCommand : public BuiltinCallbackCommand {
  QString id() const override { return "toggle-fullscreen"; }
  QString name() const override {
    return QCoreApplication::translate("ToggleFullscreenWindowCommand", "Toggle Fullscreen");
  }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Fullscreen).setBackgroundTint(COLOR);
  }
  void execute(CommandController &ctrl) const override {
    auto wm = ctrl.context()->services->windowManager();
    auto toast = ctrl.context()->services->toastService();

    if (auto window = wm->provider()->getFocusedWindowSync()) {
      if (wm->isOnActiveWorkspace(*window)) {
        wm->provider()->toggleFullscreen(*window);
      } else {
        toast->failure(QCoreApplication::translate("ToggleFullscreenWindowCommand",
                                                   "Active window is not on the current workspace"));
      }
      ctrl.context()->navigation->closeWindow();
    } else {
      toast->failure(QCoreApplication::translate("ToggleFullscreenWindowCommand", "No window to fullscreen"));
    }
  }
};

class ToggleFloatingWindowCommand : public BuiltinCallbackCommand {
  QString id() const override { return "toggle-floating"; }
  QString name() const override {
    return QCoreApplication::translate("ToggleFloatingWindowCommand", "Toggle Floating");
  }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::FloatingWindow).setBackgroundTint(COLOR);
  }
  void execute(CommandController &ctrl) const override {
    auto wm = ctrl.context()->services->windowManager();
    auto toast = ctrl.context()->services->toastService();

    if (auto window = wm->provider()->getFocusedWindowSync()) {
      if (wm->isOnActiveWorkspace(*window)) {
        wm->provider()->toggleFloating(*window);
      } else {
        toast->failure(QCoreApplication::translate("ToggleFloatingWindowCommand",
                                                   "Active window is not on the current workspace"));
      }
      ctrl.context()->navigation->closeWindow();
    } else {
      toast->failure(QCoreApplication::translate("ToggleFloatingWindowCommand", "No window to toggle"));
    }
  }
};

class ToggleOverviewCommand : public BuiltinCallbackCommand {
  QString id() const override { return "toggle-overview"; }
  QString name() const override {
    return QCoreApplication::translate("ToggleOverviewCommand", "Toggle Overview");
  }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Overview).setBackgroundTint(COLOR);
  }
  void execute(CommandController &controller) const override {
    auto wm = controller.context()->services->windowManager();
    wm->provider()->toggleOverview();
    controller.context()->navigation->closeWindow();
  }
};

class SwitchWindowsCommand : public BuiltinViewCommand<SwitchWindowsViewHost> {
  QString id() const override { return "switch-windows"; }
  QString name() const override {
    return QCoreApplication::translate("SwitchWindowsCommand", "Switch Windows");
  }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::SwitchWindows).setBackgroundTint(COLOR);
  }
};

class SwitchWorkspacesCommand : public BuiltinViewCommand<SwitchWorkspacesViewHost> {
  QString id() const override { return "switch-workspaces"; }
  QString name() const override {
#ifdef Q_OS_WIN
    return QCoreApplication::translate("SwitchWorkspacesCommand", "Switch Desktops");
#else
    return QCoreApplication::translate("SwitchWorkspacesCommand", "Switch Workspaces");
#endif
  }
  std::vector<QString> keywords() const override {
    return {"workspaces", "desktops", "virtual desktops", "spaces"};
  }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Carousel).setBackgroundTint(COLOR);
  }
};

QString layoutId(wm::LayoutAction action) {
  using A = wm::LayoutAction;
  switch (action) {
  case A::LeftHalf:
    return "left-half";
  case A::RightHalf:
    return "right-half";
  case A::TopHalf:
    return "top-half";
  case A::BottomHalf:
    return "bottom-half";
  case A::TopLeftQuarter:
    return "top-left-quarter";
  case A::TopRightQuarter:
    return "top-right-quarter";
  case A::BottomLeftQuarter:
    return "bottom-left-quarter";
  case A::BottomRightQuarter:
    return "bottom-right-quarter";
  case A::FirstThird:
    return "first-third";
  case A::CenterThird:
    return "center-third";
  case A::LastThird:
    return "last-third";
  case A::FirstTwoThirds:
    return "first-two-thirds";
  case A::LastTwoThirds:
    return "last-two-thirds";
  case A::Maximize:
    return "maximize";
  case A::AlmostMaximize:
    return "almost-maximize";
  case A::Center:
    return "center";
  case A::NextDisplay:
    return "next-display";
  case A::PreviousDisplay:
    return "previous-display";
  case A::Restore:
    return "restore";
  }
  return {};
}

QString layoutName(wm::LayoutAction action) {
  using A = wm::LayoutAction;
  switch (action) {
  case A::LeftHalf:
    return QCoreApplication::translate("WindowLayoutCommand", "Left Half");
  case A::RightHalf:
    return QCoreApplication::translate("WindowLayoutCommand", "Right Half");
  case A::TopHalf:
    return QCoreApplication::translate("WindowLayoutCommand", "Top Half");
  case A::BottomHalf:
    return QCoreApplication::translate("WindowLayoutCommand", "Bottom Half");
  case A::TopLeftQuarter:
    return QCoreApplication::translate("WindowLayoutCommand", "Top Left Quarter");
  case A::TopRightQuarter:
    return QCoreApplication::translate("WindowLayoutCommand", "Top Right Quarter");
  case A::BottomLeftQuarter:
    return QCoreApplication::translate("WindowLayoutCommand", "Bottom Left Quarter");
  case A::BottomRightQuarter:
    return QCoreApplication::translate("WindowLayoutCommand", "Bottom Right Quarter");
  case A::FirstThird:
    return QCoreApplication::translate("WindowLayoutCommand", "First Third");
  case A::CenterThird:
    return QCoreApplication::translate("WindowLayoutCommand", "Center Third");
  case A::LastThird:
    return QCoreApplication::translate("WindowLayoutCommand", "Last Third");
  case A::FirstTwoThirds:
    return QCoreApplication::translate("WindowLayoutCommand", "First Two Thirds");
  case A::LastTwoThirds:
    return QCoreApplication::translate("WindowLayoutCommand", "Last Two Thirds");
  case A::Maximize:
    return QCoreApplication::translate("WindowLayoutCommand", "Maximize");
  case A::AlmostMaximize:
    return QCoreApplication::translate("WindowLayoutCommand", "Almost Maximize");
  case A::Center:
    return QCoreApplication::translate("WindowLayoutCommand", "Center");
  case A::NextDisplay:
    return QCoreApplication::translate("WindowLayoutCommand", "Next Display");
  case A::PreviousDisplay:
    return QCoreApplication::translate("WindowLayoutCommand", "Previous Display");
  case A::Restore:
    return QCoreApplication::translate("WindowLayoutCommand", "Restore Window");
  }
  return {};
}

std::vector<QString> layoutKeywords(wm::LayoutAction action) {
  using A = wm::LayoutAction;
  switch (action) {
  case A::NextDisplay:
  case A::PreviousDisplay:
    return {"window", "move", "display", "monitor", "screen"};
  case A::Restore:
    return {"window", "undo", "restore", "previous", "bounds"};
  default:
    return {"window", "tile", "snap", "resize", "layout"};
  }
}

constexpr BuiltinIcon layoutIcon(wm::LayoutAction action) {
  using A = wm::LayoutAction;
  switch (action) {
  case A::LeftHalf:
  case A::FirstThird:
  case A::FirstTwoThirds:
    return BuiltinIcon::AppWindowSidebarLeft;
  case A::RightHalf:
  case A::LastThird:
  case A::LastTwoThirds:
    return BuiltinIcon::AppWindowSidebarRight;
  case A::TopHalf:
    return BuiltinIcon::ArrowUp;
  case A::BottomHalf:
    return BuiltinIcon::ArrowDown;
  case A::TopLeftQuarter:
  case A::TopRightQuarter:
  case A::BottomLeftQuarter:
  case A::BottomRightQuarter:
    return BuiltinIcon::AppWindowGrid2x2;
  case A::CenterThird:
    return BuiltinIcon::AppWindowGrid3x3;
  case A::Maximize:
  case A::AlmostMaximize:
    return BuiltinIcon::Maximize;
  case A::Center:
    return BuiltinIcon::Center;
  case A::NextDisplay:
  case A::PreviousDisplay:
    return BuiltinIcon::Monitor;
  case A::Restore:
    return BuiltinIcon::ArrowCounterClockwise;
  }
  return BuiltinIcon::AppWindow;
}

void executeLayoutAction(CommandController &ctrl, wm::LayoutAction action) {
  auto wm = ctrl.context()->services->windowManager();
  auto toast = ctrl.context()->services->toastService();
  auto *nav = ctrl.context()->navigation.get();

  auto window = wm->getFocusedWindow();
  if (!window) {
    toast->failure(QCoreApplication::translate("WindowLayoutCommand", "No active window"));
    return;
  }

  if (!wm->isOnActiveWorkspace(*window)) {
    toast->failure(
        QCoreApplication::translate("WindowLayoutCommand", "Active window is not on the current workspace"));
    return;
  }

  if (window->fullScreen()) {
    toast->failure(QCoreApplication::translate("WindowLayoutCommand", "Cannot resize a fullscreen window"));
    return;
  }

  if (action == wm::LayoutAction::Restore) {
    auto previous = wm->previousBounds(window->id());
    if (!previous) {
      toast->failure(QCoreApplication::translate("WindowLayoutCommand",
                                                 "No previous bounds to restore for this window"));
      return;
    }

    if (!wm->provider()->setWindowBounds(*window, *previous)) {
      toast->failure(QCoreApplication::translate("WindowLayoutCommand", "Failed to restore window bounds"));
      return;
    }
    wm->clearPreviousBounds(window->id());
    if (nav->isWindowOpened()) nav->closeWindow();
    return;
  }

  const auto currentBounds = wm->provider()->getWindowBounds(*window);
  const auto screens = wm->provider()->listScreensSync(nav->window());
  const auto targetBounds = wm::computeLayoutBounds(action, currentBounds, screens);

  if (!targetBounds) {
    if (action == wm::LayoutAction::NextDisplay || action == wm::LayoutAction::PreviousDisplay) {
      toast->failure(QCoreApplication::translate("WindowLayoutCommand", "Only one display is available"));
    } else {
      toast->failure(
          QCoreApplication::translate("WindowLayoutCommand", "Unable to compute target window bounds"));
    }
    return;
  }

  if (!wm->provider()->setWindowBounds(*window, *targetBounds)) {
    toast->failure(QCoreApplication::translate("WindowLayoutCommand", "Failed to move or resize window"));
    return;
  }

  if (currentBounds && *currentBounds != *targetBounds) {
    wm->recordPreviousBounds(window->id(), *currentBounds);
  }

  if (nav->isWindowOpened()) nav->closeWindow();
}

template <wm::LayoutAction Action> class WindowLayoutCommand : public BuiltinCallbackCommand {
  QString id() const override { return layoutId(Action); }
  QString name() const override { return layoutName(Action); }
  std::vector<QString> keywords() const override { return layoutKeywords(Action); }
  ImageURL iconUrl() const override { return ImageURL::builtin(layoutIcon(Action)).setBackgroundTint(COLOR); }
  void execute(CommandController &ctrl) const override { executeLayoutAction(ctrl, Action); }
};
} // namespace

WindowManagementExtension::WindowManagementExtension(const ServiceRegistry &services) {
  using Cap = AbstractWindowManager::Capability;
  auto wm = services.windowManager()->provider();

  registerCommand<SwitchWindowsCommand>();

  if (wm->hasWorkspaces()) { registerCommand<SwitchWorkspacesCommand>(); }
  if (wm->supports(Cap::Fullscreen)) { registerCommand<ToggleFullscreenWindowCommand>(); }
  if (wm->supports(Cap::ToggleFloating)) { registerCommand<ToggleFloatingWindowCommand>(); }
  if (wm->supports(Cap::ToggleOverview)) { registerCommand<ToggleOverviewCommand>(); }
  if (wm->supports(Cap::SetBounds)) {
    using A = wm::LayoutAction;
    registerCommand<WindowLayoutCommand<A::LeftHalf>>();
    registerCommand<WindowLayoutCommand<A::RightHalf>>();
    registerCommand<WindowLayoutCommand<A::TopHalf>>();
    registerCommand<WindowLayoutCommand<A::BottomHalf>>();
    registerCommand<WindowLayoutCommand<A::TopLeftQuarter>>();
    registerCommand<WindowLayoutCommand<A::TopRightQuarter>>();
    registerCommand<WindowLayoutCommand<A::BottomLeftQuarter>>();
    registerCommand<WindowLayoutCommand<A::BottomRightQuarter>>();
    registerCommand<WindowLayoutCommand<A::FirstThird>>();
    registerCommand<WindowLayoutCommand<A::CenterThird>>();
    registerCommand<WindowLayoutCommand<A::LastThird>>();
    registerCommand<WindowLayoutCommand<A::FirstTwoThirds>>();
    registerCommand<WindowLayoutCommand<A::LastTwoThirds>>();
    registerCommand<WindowLayoutCommand<A::Maximize>>();
    registerCommand<WindowLayoutCommand<A::AlmostMaximize>>();
    registerCommand<WindowLayoutCommand<A::Center>>();
    registerCommand<WindowLayoutCommand<A::NextDisplay>>();
    registerCommand<WindowLayoutCommand<A::PreviousDisplay>>();
    registerCommand<WindowLayoutCommand<A::Restore>>();
  }
  if (wm->supports(AbstractWindowManager::Capability::SetSticky)) {}
}

QString WindowManagementExtension::id() const { return "wm"; }

QString WindowManagementExtension::displayName() const {
  return QCoreApplication::translate("WindowManagementExtension", "Window Management");
}
ImageURL WindowManagementExtension::iconUrl() const {
  return ImageURL::builtin(BuiltinIcon::AppWindow).setBackgroundTint(COLOR);
}
