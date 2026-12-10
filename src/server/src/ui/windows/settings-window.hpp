#pragma once
#include "ui/qml-engine-scope.hpp"
#include "common/context.hpp"
#include <QObject>
#include <QQmlApplicationEngine>
#include <QVariantList>
#include <string>
#include <unordered_map>
#include <vector>

class ConfigBridge;
class ImageSource;
class ThemeBridge;
class KeyboardBridge;
class GlobalShortcutBridge;
class PlatformBridge;
class GeneralSettingsModel;
class KeybindSettingsModel;
class ExtensionSettingsModel;
class SettingsSidebarModel;
class AISettingsModel;
#include "widgets/widget-catalog-model.hpp"
#include "widgets/widget-row-model.hpp"
class QQuickWindow;

class SettingsWindow : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(Settings)
  QML_SINGLETON

public:
  static SettingsWindow *create(QQmlEngine *engine, QJSEngine *) {
    return QmlEngineScope::get<SettingsWindow>(engine);
  }

private:
  Q_PROPERTY(QString currentPage READ currentPage WRITE setCurrentPage NOTIFY currentPageChanged)
  Q_PROPERTY(QString currentSubpage READ currentSubpage WRITE setCurrentSubpage NOTIFY currentSubpageChanged)
  Q_PROPERTY(bool canGoBack READ canGoBack NOTIFY historyChanged)
  Q_PROPERTY(bool canGoForward READ canGoForward NOTIFY historyChanged)
  Q_PROPERTY(
      QString pendingCommandId READ pendingCommandId WRITE setPendingCommandId NOTIFY pendingCommandIdChanged)
  Q_PROPERTY(QString pendingToolKey READ pendingToolKey WRITE setPendingToolKey NOTIFY pendingToolKeyChanged)
  Q_PROPERTY(SettingsSidebarModel *sidebarModel READ sidebarModel CONSTANT)
  Q_PROPERTY(QString version READ version CONSTANT)
  Q_PROPERTY(QString commitHash READ commitHash CONSTANT)
  Q_PROPERTY(QString buildInfo READ buildInfo CONSTANT)
  Q_PROPERTY(QString headline READ headline CONSTANT)
  Q_PROPERTY(GeneralSettingsModel *generalModel READ generalModel CONSTANT)
  Q_PROPERTY(KeybindSettingsModel *keybindModel READ keybindModel CONSTANT)
  Q_PROPERTY(ExtensionSettingsModel *extensionModel READ extensionModel CONSTANT)
  Q_PROPERTY(AISettingsModel *aiModel READ aiModel CONSTANT)
  Q_PROPERTY(WidgetCatalogModel *widgetCatalog READ widgetCatalog CONSTANT)
  Q_PROPERTY(WidgetRowModel *widgetRow READ widgetRow CONSTANT)
  Q_PROPERTY(WidgetCatalogModel *extensionWidgets READ extensionWidgets CONSTANT)
  Q_PROPERTY(
      QString pendingWidgetId READ pendingWidgetId WRITE setPendingWidgetId NOTIFY pendingWidgetIdChanged)

public:
  explicit SettingsWindow(ApplicationContext &ctx, QObject *parent = nullptr);

  QString currentPage() const { return m_route.page; }
  void setCurrentPage(const QString &page);
  QString currentSubpage() const { return m_route.subpage; }
  void setCurrentSubpage(const QString &subpage);

  QString pendingCommandId() const { return m_pendingCommandId; }
  void setPendingCommandId(const QString &id);
  QString pendingToolKey() const { return m_pendingToolKey; }
  void setPendingToolKey(const QString &key);

  SettingsSidebarModel *sidebarModel() const { return m_sidebarModel; }

  QString version() const;
  QString commitHash() const;
  QString buildInfo() const;
  QString headline() const;

  GeneralSettingsModel *generalModel() const { return m_generalModel; }
  KeybindSettingsModel *keybindModel() const { return m_keybindModel; }
  ExtensionSettingsModel *extensionModel() const { return m_extensionModel; }
  AISettingsModel *aiModel() const { return m_aiModel; }
  WidgetCatalogModel *widgetCatalog() const { return m_widgetCatalog; }
  WidgetRowModel *widgetRow() const { return m_widgetRow; }
  WidgetCatalogModel *extensionWidgets() const { return m_extensionWidgets; }
  QString pendingWidgetId() const { return m_pendingWidgetId; }
  void setPendingWidgetId(const QString &id);

  bool canGoBack() const { return !m_backStack.isEmpty(); }
  bool canGoForward() const { return !m_forwardStack.isEmpty(); }
  Q_INVOKABLE void goBack();
  Q_INVOKABLE void goForward();

  Q_INVOKABLE void openUrl(const QString &url);
  Q_INVOKABLE void reportBug();
  Q_INVOKABLE void close();
  Q_INVOKABLE void requestDefaultFocus();

  void show();
  void hide();

  void openTab(const QString &tabId);
  Q_INVOKABLE void selectExtension(const QString &entrypointId);
  Q_INVOKABLE void selectTool(const QString &providerId, const QString &toolKey);
  Q_INVOKABLE void selectWidget(const QString &providerId, const QString &widgetName);
  void openSubpage(const QString &providerId, const QString &subpage);

signals:
  void pendingWidgetIdChanged();
  void currentPageChanged();
  void currentSubpageChanged();
  void pendingCommandIdChanged();
  void pendingToolKeyChanged();
  void defaultFocusRequested();
  void historyChanged();

private:
  void ensureInitialized();
  void loadRoot();
  void reloadRoot();

  ApplicationContext &m_ctx;
  QQmlApplicationEngine m_engine;
  ConfigBridge *m_configBridge = nullptr;
  GeneralSettingsModel *m_generalModel = nullptr;
  KeybindSettingsModel *m_keybindModel = nullptr;
  ExtensionSettingsModel *m_extensionModel = nullptr;
  SettingsSidebarModel *m_sidebarModel = nullptr;
  AISettingsModel *m_aiModel = nullptr;
  WidgetCatalogModel *m_widgetCatalog = nullptr;
  WidgetRowModel *m_widgetRow = nullptr;
  WidgetCatalogModel *m_extensionWidgets = nullptr;
  QString m_pendingWidgetId;
  QQuickWindow *m_window = nullptr;
  struct Route {
    QString page;
    QString subpage;
    bool operator==(const Route &) const = default;
  };

  void navigate(const Route &route);

  Route m_route{.page = QStringLiteral("general")};
  QString m_pendingCommandId;
  QString m_pendingToolKey;
  QList<Route> m_backStack;
  QList<Route> m_forwardStack;
  bool m_navigatingHistory = false;
  bool m_initialized = false;
};
