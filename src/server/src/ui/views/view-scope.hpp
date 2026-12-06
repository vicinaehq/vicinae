#pragma once
#include "common/context.hpp"
#include "navigation-controller.hpp"
#include "service-registry.hpp"
#include "ui/views/base-view.hpp"

class ViewScope {
public:
  ViewScope() = default;
  ViewScope(ApplicationContext *ctx, const BaseView *owner) : m_ctx(ctx), m_owner(owner) {}

  void setActions(std::unique_ptr<ActionPanelState> panel) const {
    nav()->setActions(std::move(panel), m_owner);
  }
  void clearActions() const { nav()->clearActions(m_owner); }
  void setNavigationTitle(const QString &title) const { nav()->setNavigationTitle(title, m_owner); }
  void setLoading(bool value) const { nav()->setLoading(value, m_owner); }

  bool executePrimaryAction() const { return nav()->executePrimaryAction(); }
  void closeWindow(const CloseWindowOptions &opts = {}) const { nav()->closeWindow(opts); }
  void pushView(BaseView *view) const { nav()->pushView(view); }
  void showHud(const QString &title, const std::optional<ImageURL> &icon = std::nullopt) const {
    nav()->showHud(title, icon);
  }
  void confirmAlert(const QString &title, const QString &desc, const std::function<void()> &onConfirm) const {
    nav()->confirmAlert(title, desc, onConfirm);
  }
  const NavigationController::ViewState *topState() const { return nav()->topState(); }
  ArgumentValues completionValues() const { return nav()->completionValues(); }
  void createCompletion(const ArgumentList &args, const ImageURL &icon) const {
    nav()->createCompletion(args, icon);
  }
  void destroyCurrentCompletion() const { nav()->destroyCurrentCompletion(); }

  CommandController *command() const { return m_owner->command(); }
  /// Whether the view this scope belongs to is the one currently shown.
  bool isCurrentView() const {
    const auto *state = topState();
    return state && state->sender == m_owner;
  }
  ServiceRegistry *services() const { return m_ctx->services; }
  ApplicationContext *appContext() const { return m_ctx; }

private:
  NavigationController *nav() const { return m_ctx->navigation.get(); }

  ApplicationContext *m_ctx = nullptr;
  const BaseView *m_owner = nullptr;
};
