#include "ui/views/qml-view-host.hpp"
#include <QCoreApplication>
#include <QTimer>
#include "navigation-controller.hpp"
#include "service-registry.hpp"
#include "services/builtin-icon/builtin-icon.hpp"
#include "services/clipboard/clipboard-service.hpp"
#include "theme/colors.hpp"
#include "ui/alert/alert.hpp"
#include "ui/views/view-utils.hpp"

QmlViewHost::QmlViewHost(QStringView component, QVariantMap properties)
    : m_component(component.toString()), m_properties(std::move(properties)) {}

QUrl QmlViewHost::qmlComponentUrl() const { return qml::componentUrl(m_component); }

QVariantMap QmlViewHost::qmlProperties() {
  auto properties = m_properties;
  properties.insert(QStringLiteral("host"), QVariant::fromValue(this));
  return properties;
}

void QmlViewHost::pop() { popSelf(); }

void QmlViewHost::popToRoot() { context()->navigation->popToRoot(); }

void QmlViewHost::push(const QString &component, const QVariantMap &properties) {
  context()->navigation->pushView(new QmlViewHost(component, properties));
}

void QmlViewHost::replace(const QString &component, const QVariantMap &properties) {
  context()->navigation->replaceView(new QmlViewHost(component, properties));
}

void QmlViewHost::closeWindow() { context()->navigation->closeWindow(); }

void QmlViewHost::showHud(const QString &text, const ImageUrl &icon) {
  context()->navigation->showHud(text, icon.isValid() ? std::optional(icon.imageUrl()) : std::nullopt);
}

void QmlViewHost::activatePrimaryAction() { executePrimaryAction(); }

void QmlViewHost::handle(const QString &name, Handler handler) { m_handlers[name] = std::move(handler); }

QVariant QmlViewHost::call(const QString &name, const QVariant &argument) {
  if (const auto it = m_handlers.find(name); it != m_handlers.end()) return it->second(argument);
  qWarning() << "View" << m_component << "called a handler nobody registered:" << name;
  return {};
}

void QmlViewHost::copyText(const QString &text) {
  if (!context()->services->clipman()->copyContent(Clipboard::Text{text}, {})) return;
  context()->navigation->showHud(QCoreApplication::translate("CopyToClipboardAction", "Copied to clipboard"),
                                 ImageURL::builtin(BuiltinIcon::CopyClipboard));
}

void QmlViewHost::confirm(const QString &title, const QString &description, const QJSValue &onConfirm,
                          const QString &confirmText) {
  auto *alert = new CallbackAlertWidget();
  alert->setTitle(title);
  alert->setMessage(description);
  if (!confirmText.isEmpty()) alert->setConfirmText(confirmText, SemanticColor::Red);
  alert->setConfirmCallback([onConfirm]() {
    if (const auto result = onConfirm.call(); result.isError()) {
      qWarning() << "confirm callback failed:" << result.toString();
    }
  });
  context()->navigation->setDialog(alert);
}

void QmlViewHost::textChanged(const QString &) { emit searchTextChanged(); }

bool QmlViewHost::inputFilter(QKeyEvent *event) { return m_keyHandler && m_keyHandler(event); }

void QmlViewHost::setTitle(const QString &title) {
  if (m_title == title) return;
  m_title = title;
  setNavigationTitle(title);
  emit changed();
}

void QmlViewHost::setIcon(const ImageUrl &icon) {
  if (m_icon == icon) return;
  m_icon = icon;
  if (icon.isValid()) setNavigationIcon(icon.imageUrl());
  emit changed();
}

void QmlViewHost::setSearchPlaceholder(const QString &text) {
  if (m_searchPlaceholder == text) return;
  m_searchPlaceholder = text;
  setSearchPlaceholderText(text);
  emit changed();
}

void QmlViewHost::applySearchInteractive(bool value) {
  if (m_searchInteractive == value) return;
  m_searchInteractive = value;
  setSearchInteractive(value);
  emit changed();
}

void QmlViewHost::applySearchVisible(bool value) {
  if (m_searchVisible == value) return;
  m_searchVisible = value;
  setSearchVisibility(value);
  emit changed();
}

void QmlViewHost::applyTopBarVisible(bool value) {
  if (m_topBarVisible == value) return;
  m_topBarVisible = value;
  setTopBarVisiblity(value);
  emit changed();
}

void QmlViewHost::applyStatusBarVisible(bool value) {
  if (m_statusBarVisible == value) return;
  m_statusBarVisible = value;
  setStatusBarVisiblity(value);
  emit changed();
}

void QmlViewHost::applyBackButtonVisible(bool value) {
  if (m_backButtonVisible == value) return;
  m_backButtonVisible = value;
  context()->navigation->setBackButtonVisibility(value, this);
  emit changed();
}

void QmlViewHost::applySearchRedacted(bool value) {
  if (m_searchRedacted == value) return;
  m_searchRedacted = value;
  setSearchRedacted(value);
  emit changed();
}

void QmlViewHost::applyLoading(bool value) {
  if (m_loading == value) return;
  m_loading = value;
  setLoading(value);
  emit changed();
}

void QmlViewHost::setSearchAccessory(QQmlComponent *component) {
  if (m_searchAccessory == component) return;
  m_searchAccessory = component;
  emit searchAccessoryChanged();
}

void QmlViewHost::setActions(std::unique_ptr<ActionPanelState> actions) {
  m_hasItemActions = true;
  BaseView::setActions(std::move(actions));
}

void QmlViewHost::clearActions() {
  m_hasItemActions = false;
  showDeclaredActions();
}

void QmlViewHost::setActionPanel(QmlActionPanel *panel) {
  if (m_actions == panel) return;
  if (m_actions) disconnect(m_actions, nullptr, this, nullptr);

  m_actions = panel;
  if (panel) connect(panel, &QmlActionPanel::changed, this, &QmlViewHost::scheduleActionRebuild);

  rebuildActions();
  emit changed();
}

void QmlViewHost::scheduleActionRebuild() {
  if (m_actionRebuildPending) return;
  m_actionRebuildPending = true;
  QTimer::singleShot(0, this, &QmlViewHost::rebuildActions);
}

void QmlViewHost::rebuildActions() {
  m_actionRebuildPending = false;
  if (!m_hasItemActions) showDeclaredActions();
}

void QmlViewHost::showDeclaredActions() {
  if (m_actions) {
    BaseView::setActions(m_actions->build());
  } else {
    BaseView::clearActions();
  }
}
