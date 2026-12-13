#include "ui/views/view-scope.hpp"
#include "common/context.hpp"
#include "navigation-controller.hpp"

void ViewScope::setActions(std::unique_ptr<ActionPanelState> panel) const {
  nav()->setActions(std::move(panel), m_owner);
}
void ViewScope::clearActions() const { nav()->clearActions(m_owner); }
void ViewScope::setNavigationTitle(const QString &title) const { nav()->setNavigationTitle(title, m_owner); }
void ViewScope::setLoading(bool value) const { nav()->setLoading(value, m_owner); }

bool ViewScope::executePrimaryAction() const { return nav()->executePrimaryAction(); }
void ViewScope::closeWindow() const { nav()->closeWindow(); }
void ViewScope::closeWindow(const CloseWindowOptions &opts) const { nav()->closeWindow(opts); }
void ViewScope::pushView(BaseView *view) const { nav()->pushView(view); }
void ViewScope::showHud(const QString &title) const { nav()->showHud(title, std::nullopt); }
void ViewScope::showHud(const QString &title, const std::optional<ImageURL> &icon) const {
  nav()->showHud(title, icon);
}
void ViewScope::confirmAlert(const QString &title, const QString &desc,
                             const std::function<void()> &onConfirm) const {
  nav()->confirmAlert(title, desc, onConfirm);
}
ArgumentValues ViewScope::completionValues() const { return nav()->completionValues(); }
void ViewScope::createCompletion(const ArgumentList &args, const ImageURL &icon) const {
  nav()->createCompletion(args, icon);
}
void ViewScope::destroyCurrentCompletion() const { nav()->destroyCurrentCompletion(); }

ServiceRegistry *ViewScope::services() const { return m_ctx->services; }
NavigationController *ViewScope::nav() const { return m_ctx->navigation.get(); }
