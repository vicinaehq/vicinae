#pragma once
#include <QJSValue>
#include <QPointer>
#include <QQmlComponent>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>
#include <functional>
#include <unordered_map>
#include "ui/action-panel/qml-action-panel.hpp"
#include "ui/image/image-url.hpp"
#include "ui/views/bridge-view.hpp"

/**
 * The one view of the navigation stack that is written in QML: it is named by its component and
 * receives its arguments as initial properties. The QML side drives the launcher chrome through this
 * object (see ViewPage.qml), creates the models it needs and talks to services through their singletons.
 */
class QmlViewHost : public ViewHostBase {
  Q_OBJECT
  QML_NAMED_ELEMENT(ViewHost)
  QML_UNCREATABLE("")
  Q_PROPERTY(QString title READ title WRITE setTitle NOTIFY changed)
  Q_PROPERTY(ImageUrl icon READ icon WRITE setIcon NOTIFY changed)
  Q_PROPERTY(QString searchText READ searchText WRITE setSearchText NOTIFY searchTextChanged)
  Q_PROPERTY(QString searchPlaceholder READ searchPlaceholder WRITE setSearchPlaceholder NOTIFY changed)
  Q_PROPERTY(bool searchInteractive READ searchInteractive WRITE applySearchInteractive NOTIFY changed)
  Q_PROPERTY(bool searchVisible READ supportsSearch WRITE applySearchVisible NOTIFY changed)
  Q_PROPERTY(bool topBarVisible READ needsGlobalTopBar WRITE applyTopBarVisible NOTIFY changed)
  Q_PROPERTY(bool statusBarVisible READ needsGlobalStatusBar WRITE applyStatusBarVisible NOTIFY changed)
  Q_PROPERTY(bool backButtonVisible READ showBackButton WRITE applyBackButtonVisible NOTIFY changed)
  Q_PROPERTY(bool searchRedacted READ searchRedacted WRITE applySearchRedacted NOTIFY changed)
  Q_PROPERTY(bool loading READ loading WRITE applyLoading NOTIFY changed)
  Q_PROPERTY(QmlActionPanel *actions READ actions WRITE setActionPanel NOTIFY changed)
  Q_PROPERTY(QQmlComponent *searchAccessory READ searchAccessory WRITE setSearchAccessory NOTIFY
                 searchAccessoryChanged)

signals:
  void changed();
  void searchTextChanged();
  void searchAccessoryChanged();
  /// The view is on the navigation stack and its QML component was created.
  void loaded();
  void activated();
  void deactivated();
  void reactivated();
  void aboutToPop();
  void actionExecuting();
  void argumentsChanged();

public:
  using KeyHandler = std::function<bool(QKeyEvent *)>;

  explicit QmlViewHost(QStringView component, QVariantMap properties = {});

  Q_INVOKABLE void pop();
  Q_INVOKABLE void popToRoot();
  /// Pushes another QML view, named by its component, on top of this one.
  Q_INVOKABLE void push(const QString &component, const QVariantMap &properties = {});
  /// Pushes another QML view in place of this one.
  Q_INVOKABLE void replace(const QString &component, const QVariantMap &properties = {});
  Q_INVOKABLE void closeWindow();
  Q_INVOKABLE void showHud(const QString &text, const ImageUrl &icon = {});
  Q_INVOKABLE void activatePrimaryAction();
  /// Calls the handler the code that pushed this view registered under that name.
  Q_INVOKABLE QVariant call(const QString &name, const QVariant &argument = {});
  /// Copies the text and tells the user, like the copy actions built in C++.
  Q_INVOKABLE void copyText(const QString &text);
  /// Asks before running `onConfirm`. A confirm text marks the choice as destructive.
  Q_INVOKABLE void confirm(const QString &title, const QString &description, const QJSValue &onConfirm,
                           const QString &confirmText = {});

  QUrl qmlComponentUrl() const override;
  QVariantMap qmlProperties() override;

  bool searchInteractive() const override { return m_searchInteractive; }
  bool supportsSearch() const override { return m_searchVisible; }
  bool needsGlobalTopBar() const override { return m_topBarVisible; }
  bool needsGlobalStatusBar() const override { return m_statusBarVisible; }
  bool showBackButton() const override { return m_backButtonVisible; }

  void loadInitialData() override { emit loaded(); }
  void textChanged(const QString &text) override;
  void onActivate() override { emit activated(); }
  void onDeactivate() override { emit deactivated(); }
  void onReactivated() override { emit reactivated(); }
  void beforePop() override { emit aboutToPop(); }
  void beforeActionExecuted(const AbstractAction *) override { emit actionExecuting(); }
  void argumentValuesChanged(const std::vector<std::pair<QString, QString>> &) override {
    emit argumentsChanged();
  }
  bool inputFilter(QKeyEvent *event) override;

  /// The panel of the selected item. Without one, the actions declared by the view are shown.
  void setActions(std::unique_ptr<ActionPanelState> actions) override;
  void clearActions() override;

  using Handler = std::function<QVariant(const QVariant &)>;
  /// Lets the C++ code that pushes the view answer what the view asks with `host.call(name, argument)`.
  void handle(const QString &name, Handler handler);

  /// One more initial property of the view, for what can only be created once the host exists.
  void setViewProperty(const QString &name, const QVariant &value) { m_properties.insert(name, value); }

  /// Gets first pick at key presses while the view is the current one.
  void setKeyHandler(KeyHandler handler) { m_keyHandler = std::move(handler); }

  const QString &title() const { return m_title; }
  const ImageUrl &icon() const { return m_icon; }
  const QString &searchPlaceholder() const { return m_searchPlaceholder; }
  bool searchRedacted() const { return m_searchRedacted; }
  bool loading() const { return m_loading; }
  QmlActionPanel *actions() const { return m_actions; }
  QQmlComponent *searchAccessory() const { return m_searchAccessory; }

  void setTitle(const QString &title);
  void setIcon(const ImageUrl &icon);
  void setSearchPlaceholder(const QString &text);
  void applySearchInteractive(bool value);
  void applySearchVisible(bool value);
  void applyTopBarVisible(bool value);
  void applyStatusBarVisible(bool value);
  void applyBackButtonVisible(bool value);
  void applySearchRedacted(bool value);
  void applyLoading(bool value);
  void setActionPanel(QmlActionPanel *panel);
  void setSearchAccessory(QQmlComponent *component);

private:
  void scheduleActionRebuild();
  void rebuildActions();
  void showDeclaredActions();

  QString m_component;
  QVariantMap m_properties;
  QString m_title;
  ImageUrl m_icon;
  QString m_searchPlaceholder;
  bool m_searchInteractive = true;
  bool m_searchVisible = true;
  bool m_topBarVisible = true;
  bool m_statusBarVisible = true;
  bool m_backButtonVisible = true;
  bool m_searchRedacted = false;
  bool m_loading = false;
  bool m_actionRebuildPending = false;
  bool m_hasItemActions = false;
  QPointer<QmlActionPanel> m_actions;
  QPointer<QQmlComponent> m_searchAccessory;
  KeyHandler m_keyHandler;
  std::unordered_map<QString, Handler> m_handlers;
};
