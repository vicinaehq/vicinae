#include "ui/windows/settings-window.hpp"
#include "common/entrypoint.hpp"
#include "ui/bridges/config-bridge.hpp"
#include "ui/qml-dev-loader.hpp"
#include "ui/qml-engine-scope.hpp"
#include "ui/settings/ai-settings-model.hpp"
#include "ui/settings/extension-settings-model.hpp"
#include "ui/settings/general-settings-model.hpp"
#include "ui/image/image-source.hpp"
#include "ui/bridges/keyboard-bridge.hpp"
#include "ui/bridges/global-shortcut-bridge.hpp"
#include "ui/bridges/platform-bridge.hpp"
#include "ui/bridges/style-bridge.hpp"
#include "ui/settings/keybind-settings-model.hpp"
#include "ui/settings/settings-sidebar-model.hpp"
#include "ui/bridges/theme-bridge.hpp"
#include "ui/views/view-utils.hpp"
#include "config/config.hpp"
#include "extension/extension.hpp"
#include "builtins/vicinae/bug-report-url.hpp"
#include "root-search/extensions/extension-root-provider.hpp"
#include "service-registry.hpp"
#include "services/global-shortcuts/global-shortcut-service.hpp"
#include "services/file-chooser/file-chooser-service.hpp"
#include "services/app-service/app-service.hpp"
#include "services/root-item-manager/root-item-manager.hpp"
#include "ui/settings/settings-controller.hpp"
#include "vicinae.hpp"
#include "generated/version.h"
#include "fuzzy/fuzzy-searchable.hpp"
#include <QDebug>
#include <QQmlContext>
#include <QQuickWindow>
#ifdef Q_OS_MACOS
#include "ui/quick/macos-chrome-attached.hpp"
#endif

SettingsWindow::SettingsWindow(ApplicationContext &ctx, QObject *parent) : QObject(parent), m_ctx(ctx) {}

void SettingsWindow::ensureInitialized() {
  if (m_initialized) return;
  m_initialized = true;

  m_configBridge = new ConfigBridge(ConfigBridge::OpaqueSurfaces, this);
  m_generalModel = new GeneralSettingsModel(this);
  m_widgetCatalog = new WidgetCatalogModel(*m_ctx.widgets, false, this);
  m_widgetRow = new WidgetRowModel(*m_ctx.widgets, this, true);
  m_keybindModel = new KeybindSettingsModel(this);
  m_extensionModel = new ExtensionSettingsModel(*m_ctx.services->tools(), this);
  m_extensionWidgets = new WidgetCatalogModel(*m_ctx.widgets, true, this);
  m_extensionWidgets->setProvider(m_extensionModel->selectedProviderId());
  connect(m_extensionModel, &ExtensionSettingsModel::selectedChanged, m_extensionWidgets,
          [this] { m_extensionWidgets->setProvider(m_extensionModel->selectedProviderId()); });
  m_sidebarModel = new SettingsSidebarModel(m_extensionModel, *m_ctx.services->tools(), this);
  m_aiModel = new AISettingsModel(*m_ctx.services, this);

  QmlDevLoader::attach(&m_engine, [this]() { reloadRoot(); });
  QmlEngineScope::set(&m_engine, this);
  QmlEngineScope::set(&m_engine, m_configBridge);

  loadRoot();
}

void SettingsWindow::loadRoot() {
  m_engine.load(
#ifdef Q_OS_MACOS
      qml::componentUrl(u"SettingsWindowMacOS")
#elif defined(Q_OS_WIN)
      qml::componentUrl(u"SettingsWindowWindows")
#else
      qml::componentUrl(u"SettingsWindow")
#endif
  );

  auto rootObjects = m_engine.rootObjects();
  if (!rootObjects.isEmpty()) { m_window = qobject_cast<QQuickWindow *>(rootObjects.first()); }
  if (!m_window) { qWarning() << "settings window did not load synchronously: no root window"; }

  if (m_window) {
    connect(m_window, &QQuickWindow::closing, this,
            [this](QQuickCloseEvent *) { m_ctx.settings->closeWindow(); });
  }
}

void SettingsWindow::reloadRoot() {
  const bool wasVisible = m_window && m_window->isVisible();
  const QRect geometry = m_window ? m_window->geometry() : QRect();
  m_window = nullptr;
  const auto roots = m_engine.rootObjects();
  for (auto *root : roots)
    delete root;

  loadRoot();
  if (!wasVisible || !m_window) return;
  m_window->setGeometry(geometry);
  show();
}

void SettingsWindow::setCurrentPage(const QString &page) { navigate({.page = page}); }

void SettingsWindow::setCurrentSubpage(const QString &subpage) {
  navigate({.page = m_route.page, .subpage = subpage});
}

void SettingsWindow::navigate(const Route &route) {
  if (m_route == route) return;
  if (!m_navigatingHistory) {
    m_backStack.append(m_route);
    m_forwardStack.clear();
  }
  const bool pageChanged = m_route.page != route.page;
  const bool subpageChanged = m_route.subpage != route.subpage;
  m_route = route;
  if (pageChanged) emit currentPageChanged();
  if (subpageChanged) emit currentSubpageChanged();
  emit historyChanged();
}

void SettingsWindow::goBack() {
  if (m_backStack.isEmpty()) return;
  m_forwardStack.append(m_route);
  m_navigatingHistory = true;
  navigate(m_backStack.takeLast());
  m_navigatingHistory = false;
}

void SettingsWindow::goForward() {
  if (m_forwardStack.isEmpty()) return;
  m_backStack.append(m_route);
  m_navigatingHistory = true;
  navigate(m_forwardStack.takeLast());
  m_navigatingHistory = false;
}

void SettingsWindow::setPendingCommandId(const QString &id) {
  if (m_pendingCommandId != id) {
    m_pendingCommandId = id;
    emit pendingCommandIdChanged();
  }
}

QString SettingsWindow::version() const { return QStringLiteral(VICINAE_GIT_TAG); }
QString SettingsWindow::commitHash() const { return QStringLiteral(VICINAE_GIT_COMMIT_HASH); }
QString SettingsWindow::buildInfo() const { return QStringLiteral(BUILD_INFO); }
QString SettingsWindow::headline() const { return Omnicast::HEADLINE; }

void SettingsWindow::openUrl(const QString &url) { m_ctx.services->appDb()->openTarget(url); }

void SettingsWindow::reportBug() { openUrl(makeVicinaeBugReportUrl().toString(QUrl::FullyEncoded)); }

void SettingsWindow::close() {
  if (m_window) m_window->close();
}

void SettingsWindow::requestDefaultFocus() { emit defaultFocusRequested(); }

void SettingsWindow::show() {
  ensureInitialized();
  if (!m_window) return;
  m_window->show();
  m_window->raise();
  m_window->requestActivate();
#ifdef Q_OS_MACOS
  macosActivateApp();
#endif
}

void SettingsWindow::hide() {
  if (m_window) m_window->hide();
}

void SettingsWindow::openTab(const QString &tabId) {
  ensureInitialized();
  if (tabId == "keybinds" || tabId == "shortcuts") {
    setCurrentPage(QStringLiteral("keybindings"));
  } else if (tabId == "extensions") {
    setCurrentPage(QStringLiteral("general"));
  } else {
    setCurrentPage(tabId);
  }
}

void SettingsWindow::selectExtension(const QString &entrypointId) {
  ensureInitialized();
  auto providerId = QString::fromStdString(EntrypointId::fromSerialized(entrypointId.toStdString()).provider);
  if (providerId.isEmpty()) return;
  m_extensionModel->selectProviderById(providerId);
  // Page first so the surviving (new) page handles the pending command.
  setCurrentPage(providerId);
  setPendingCommandId(entrypointId);
}

void SettingsWindow::setPendingToolKey(const QString &key) {
  if (m_pendingToolKey == key) return;
  m_pendingToolKey = key;
  emit pendingToolKeyChanged();
}

void SettingsWindow::selectTool(const QString &providerId, const QString &toolKey) {
  ensureInitialized();
  m_extensionModel->selectProviderById(providerId);
  setCurrentPage(providerId);
  setPendingToolKey(toolKey);
}

void SettingsWindow::selectWidget(const QString &providerId, const QString &widgetName) {
  ensureInitialized();
  m_extensionModel->selectProviderById(providerId);
  setCurrentPage(providerId);
  setPendingWidgetId(
      QString::fromStdString(EntrypointId(providerId.toStdString(), widgetName.toStdString())));
}

void SettingsWindow::setPendingWidgetId(const QString &id) {
  if (m_pendingWidgetId == id) return;
  m_pendingWidgetId = id;
  emit pendingWidgetIdChanged();
}

void SettingsWindow::openSubpage(const QString &providerId, const QString &subpage) {
  ensureInitialized();
  m_extensionModel->selectProviderById(providerId);
  navigate({.page = providerId, .subpage = subpage});
}
