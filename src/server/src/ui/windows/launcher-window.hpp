#pragma once
#include "ui/qml-engine-scope.hpp"
#include "common/context.hpp"
#include "ui/image/image-url.hpp"
#include "ui/windows/launcher-placement.hpp"
#include <QObject>
#include <QQmlApplicationEngine>
#include <QTimer>
#include <QPoint>
#include <QRect>
#include <QVariantList>
#include <memory>
#include <qtmetamacros.h>
#include "widgets/widget-row-model.hpp"

class ActionPanelController;
class AlertModel;
class NavigationController;
class ConfigBridge;
class GlobalShortcutBridge;
class HudBridge;
class ImageSource;
class KeybindBridge;
class KeyboardBridge;
class PlatformBridge;
class ThemeBridge;
class ViewHostBase;
class QQuickWindow;
class QScreen;
class BaseView;
class DialogContentWidget;
class QKeyEvent;

class LauncherWindow : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(Launcher)
  QML_SINGLETON

public:
  static LauncherWindow *create(QQmlEngine *engine, QJSEngine *) {
    return QmlEngineScope::get<LauncherWindow>(engine);
  }

private:
  Q_PROPERTY(bool atRoot READ atRoot NOTIFY atRootChanged)
  Q_PROPERTY(bool canAskAI READ canAskAI NOTIFY canAskAIChanged)
  Q_PROPERTY(QVariantList askAITokens READ askAITokens CONSTANT)
  Q_PROPERTY(bool showBackButton READ showBackButton NOTIFY showBackButtonChanged)
  Q_PROPERTY(QString searchPlaceholder READ searchPlaceholder NOTIFY searchPlaceholderChanged)
  Q_PROPERTY(QUrl searchAccessoryUrl READ searchAccessoryUrl NOTIFY searchAccessoryChanged)
  Q_PROPERTY(QObject *commandViewHost READ commandViewHost NOTIFY commandViewHostChanged)
  Q_PROPERTY(QString navigationTitle READ navigationTitle NOTIFY navigationStatusChanged)
  Q_PROPERTY(ImageUrl navigationIcon READ navigationIcon NOTIFY navigationStatusChanged)
  Q_PROPERTY(bool toastActive READ toastActive NOTIFY toastActiveChanged)
  Q_PROPERTY(QString toastTitle READ toastTitle NOTIFY toastChanged)
  Q_PROPERTY(QString toastMessage READ toastMessage NOTIFY toastChanged)
  Q_PROPERTY(int toastStyle READ toastStyle NOTIFY toastChanged)
  Q_PROPERTY(AlertModel *alertModel READ alertModel CONSTANT)
  Q_PROPERTY(WidgetRowModel *widgets READ widgets CONSTANT)
  Q_PROPERTY(NavigationController *nav READ nav CONSTANT)
  Q_PROPERTY(ActionPanelController *actionPanel READ actionPanel CONSTANT)
  Q_PROPERTY(ActionPanelController *footerPanel READ footerPanel CONSTANT)
  Q_PROPERTY(bool isLoading READ isLoading NOTIFY isLoadingChanged)
  Q_PROPERTY(bool searchVisible READ searchVisible NOTIFY searchVisibleChanged)
  Q_PROPERTY(bool searchInteractive READ searchInteractive NOTIFY searchInteractiveChanged)
  Q_PROPERTY(bool searchRedacted READ searchRedacted NOTIFY searchRedactedChanged)
  Q_PROPERTY(bool statusBarVisible READ statusBarVisible NOTIFY statusBarVisibleChanged)
  Q_PROPERTY(bool compacted READ compacted NOTIFY compactedChanged)
  Q_PROPERTY(bool capturing READ capturing NOTIFY capturingChanged)
  Q_PROPERTY(bool hasCompleter READ hasCompleter NOTIFY completerChanged)
  Q_PROPERTY(bool popOnBackspace READ popOnBackspace)
  Q_PROPERTY(QVariantList completerArgs READ completerArgs NOTIFY completerChanged)
  Q_PROPERTY(QString completerIcon READ completerIcon NOTIFY completerChanged)
  Q_PROPERTY(QVariantList completerValues READ completerValues NOTIFY completerValuesChanged)
  Q_PROPERTY(int overrideWidth READ overrideWidth NOTIFY windowSizeOverrideChanged)
  Q_PROPERTY(int overrideHeight READ overrideHeight NOTIFY windowSizeOverrideChanged)
  Q_PROPERTY(bool hasOverlay READ hasOverlay NOTIFY overlayChanged)
  Q_PROPERTY(QUrl overlayUrl READ overlayUrl NOTIFY overlayChanged)
  Q_PROPERTY(QObject *overlayHost READ overlayHost NOTIFY overlayChanged)
  Q_PROPERTY(int lsLayer READ lsLayer NOTIFY lsChanged)
  Q_PROPERTY(int lsKeyboardInteractivity READ lsKeyboardInteractivity NOTIFY lsChanged)
  Q_PROPERTY(bool canPositionWindow READ canPositionWindow CONSTANT)
  Q_PROPERTY(bool commandHeld READ commandHeld NOTIFY commandHeldChanged)
  // the modifiers of the widget row's numbers are held: ⌥⌘ on macOS, Ctrl+Shift elsewhere
  Q_PROPERTY(bool rowNumbersHeld READ rowNumbersHeld NOTIFY rowNumbersHeldChanged)
  Q_PROPERTY(bool dragOverlayVisible READ dragOverlayVisible NOTIFY dragOverlayChanged)
  Q_PROPERTY(QRect dragOverlayGeometry READ dragOverlayGeometry NOTIFY dragOverlayChanged)
  Q_PROPERTY(QVariantList dragAnchors READ dragAnchors NOTIFY dragOverlayChanged)
  Q_PROPERTY(QVariantList dragGuideXs READ dragGuideXs NOTIFY dragOverlayChanged)
  Q_PROPERTY(QVariantList dragGuideYs READ dragGuideYs NOTIFY dragOverlayChanged)
  Q_PROPERTY(int dragActiveAnchor READ dragActiveAnchor NOTIFY dragActiveAnchorChanged)
  Q_PROPERTY(bool filePicking READ filePicking NOTIFY filePickingChanged)

public:
  explicit LauncherWindow(ApplicationContext &ctx, QObject *parent = nullptr);

  bool atRoot() const { return m_atRoot; }
  bool canAskAI() const { return m_canAskAI; }
  QVariantList askAITokens() const;
  bool showBackButton() const { return m_showBackButton; }
  QString searchPlaceholder() const { return m_searchPlaceholder; }
  QUrl searchAccessoryUrl() const { return m_searchAccessoryUrl; }
  QObject *commandViewHost() const { return m_commandViewHost; }

  QString navigationTitle() const { return m_navigationTitle; }
  ImageUrl navigationIcon() const { return m_navigationIcon; }
  bool toastActive() const { return m_toastActive; }
  QString toastTitle() const { return m_toastTitle; }
  QString toastMessage() const { return m_toastMessage; }
  int toastStyle() const { return m_toastStyle; }
  AlertModel *alertModel() const { return m_alertModel; }
  WidgetRowModel *widgets() const { return m_widgets; }
  NavigationController *nav() const;
  ActionPanelController *actionPanel() const { return m_actionPanel; }
  ActionPanelController *footerPanel() const { return m_footerPanel; }
  bool isLoading() const { return m_isLoading; }
  bool searchVisible() const { return m_searchVisible; }
  bool searchInteractive() const { return m_searchInteractive; }
  bool searchRedacted() const { return m_searchRedacted; }
  bool statusBarVisible() const { return m_statusBarVisible; }
  bool compacted() const { return m_compacted; }
  bool capturing() const { return m_capturing; }
  bool hasCompleter() const { return m_hasCompleter; }
  bool popOnBackspace();
  QVariantList completerArgs() const { return m_completerArgs; }
  QString completerIcon() const { return m_completerIcon; }
  QVariantList completerValues() const { return m_completerValues; }
  int overrideWidth() const { return m_overrideWidth; }
  int overrideHeight() const { return m_overrideHeight; }
  bool hasOverlay() const { return m_hasOverlay; }
  QUrl overlayUrl() const { return m_overlayUrl; }
  QObject *overlayHost() const { return m_overlayHost; }
  bool filePicking() const { return m_pendingLauncherFileChoice; }
  int lsLayer() const { return m_lsLayer; }
  int lsKeyboardInteractivity() const { return m_lsKeyboardInteractivity; }
  bool canPositionWindow() const;
  bool commandHeld() const { return m_commandHeld; }
  bool rowNumbersHeld() const { return m_rowNumbersHeld; }

  Q_INVOKABLE void expand();
  Q_INVOKABLE static bool foregroundLent();
  Q_INVOKABLE void forwardSearchText(const QString &text);
  Q_INVOKABLE void handleTab();
  Q_INVOKABLE bool forwardKey(int key, int modifiers = 0, int scanCode = 0);
  Q_INVOKABLE void handleEscape();
  Q_INVOKABLE void goBack();
  Q_INVOKABLE void popToRoot();
  Q_INVOKABLE void setCompleterValue(int index, const QString &value);
  Q_INVOKABLE QRect cursorScreenGeometry() const;
  Q_INVOKABLE void positionOnCursorScreen();
  Q_INVOKABLE bool restoreWindowPosition();
  Q_INVOKABLE void prepareShow();
  Q_INVOKABLE void beginWindowDrag();
  Q_INVOKABLE void updateWindowDrag();
  Q_INVOKABLE void endWindowDrag();
  Q_INVOKABLE void registerDragOverlay(QQuickWindow *window);

  bool dragOverlayVisible() const { return m_dragOverlayVisible; }
  QRect dragOverlayGeometry() const { return m_dragOverlayGeometry; }
  QVariantList dragAnchors() const { return m_dragAnchors; }
  QVariantList dragGuideXs() const { return m_dragGuideXs; }
  QVariantList dragGuideYs() const { return m_dragGuideYs; }
  int dragActiveAnchor() const { return m_dragActiveAnchor; }
  Q_INVOKABLE void openFooterMenu();

signals:
  void compactedChanged();
  void atRootChanged();
  void canAskAIChanged();
  void showBackButtonChanged();
  void searchPlaceholderChanged();
  void searchAccessoryChanged();
  void commandViewHostChanged();
  void searchTextUpdated(const QString &text);
  void viewNavigatedBack();
  void commandViewPushed(const QUrl &componentUrl, const QVariantMap &properties);
  void commandViewReplaced(const QUrl &componentUrl, const QVariantMap &properties);
  void commandViewPopped();
  void navigationStatusChanged();
  void toastActiveChanged();
  void toastChanged();
  void isLoadingChanged();
  void searchVisibleChanged();
  void searchInteractiveChanged();
  void searchRedactedChanged();
  void statusBarVisibleChanged();
  void completerChanged();
  void completerValuesChanged();
  void completerValidationFailed();
  void completerFocusRequested();
  void windowSizeOverrideChanged();
  void overlayChanged();
  void lsChanged();
  void commandHeldChanged();
  void rowNumbersHeldChanged();
  void dragOverlayChanged();
  void dragActiveAnchorChanged();
  void filePickingChanged();
  void rootSearchChanged();
  void capturingChanged();

private:
  bool eventFilter(QObject *obj, QEvent *event) override;
  void loadRoot();
  void unloadRoot();
  void reloadRoot();
  void replayViewStack();
  void handleVisibilityChanged(bool visible);
  void handleCurrentViewChanged();
  void handleViewPoped(const BaseView *view);
  void updateWindowTitle();
  void applyPendingWindowTitle(int framesRemaining);
  void setCompacted(bool value);
  void tryCompaction();
  void updateWidgetRow();
  bool handleWidgetKey(QKeyEvent *event);
  void applyWindowConfig();
  void applyShowPlacement();
  void saveWindowPosition();
  void computeDragAnchors(QScreen *screen);
  void updateActiveDragAnchor(QPoint windowPos);
  bool isLayerShellActive() const;
  void setExclusiveFocus(bool exclusive);
  void updateLayerShellProps();
  void buildFooterMenu();
  void setCommandHeld(bool held);
  void setRowNumbersHeld(bool held);
  void syncCommandHeld(const QKeyEvent *event);
  void captureFrame();

  ApplicationContext &m_ctx;
  ActionPanelController *m_actionPanel;
  ActionPanelController *m_footerPanel;
  AlertModel *m_alertModel = nullptr;
  WidgetRowModel *m_widgets = nullptr;
  ConfigBridge *m_configBridge;

  QQmlApplicationEngine m_engine;
  QQuickWindow *m_window = nullptr;
  std::unique_ptr<LauncherPlacement> m_placement;
  QString m_defaultWindowTitle;
  QString m_pendingWindowTitle;
  bool m_compacted = false;
  bool m_capturing = false;
  void refreshQuickAIAvailability();
  void updateCanAskAI();

  bool m_atRoot = true;
  bool m_quickAIAvailable = false;
  bool m_canAskAI = false;
  bool m_showBackButton = true;
  bool m_isLoading = false;
  bool m_searchVisible = true;
  bool m_searchInteractive = true;
  bool m_searchRedacted = false;
  bool m_statusBarVisible = true;
  bool m_viewWasPopped = false;
  bool m_viewWasReplaced = false;

  QPoint m_dragOffset;
  QQuickWindow *m_dragOverlayWindow = nullptr;
  QScreen *m_dragScreen = nullptr;
  QList<QPoint> m_dragAnchorTargets;
  QVariantList m_dragAnchors;
  QVariantList m_dragGuideXs;
  QVariantList m_dragGuideYs;
  QRect m_dragOverlayGeometry;
  int m_dragActiveAnchor = -1;
  bool m_dragOverlayVisible = false;
  bool m_pendingLauncherFileChoice = false;
  QString m_searchPlaceholder;
  QUrl m_searchAccessoryUrl;
  QMetaObject::Connection m_searchAccessoryConnection;
  QObject *m_commandViewHost = nullptr;

  QString m_navigationTitle;
  ImageUrl m_navigationIcon;

  bool m_toastActive = false;
  QString m_toastTitle;
  QString m_toastMessage;
  int m_toastStyle = 0;

  HudBridge *m_hudBridge = nullptr;

  int m_overrideWidth = 0;
  int m_overrideHeight = 0;
  bool m_hasOverlay = false;
  QUrl m_overlayUrl;
  QObject *m_overlayHost = nullptr;

  bool m_closeOnFocusLoss = false;
  bool m_cloakedWhileHidden = false;
  int m_lsLayer = 2;                 // LayerShellQt::Window::LayerTop
  int m_lsKeyboardInteractivity = 2; // LayerShellQt::Window::KeyboardInteractivityOnDemand
  bool m_hasCompleter = false;
  bool m_commandHeld = false;
  QTimer m_commandHoldTimer;
  bool m_rowNumbersHeld = false;
  QTimer m_rowNumbersHoldTimer;
  QVariantList m_completerArgs;
  QString m_completerIcon;
  QVariantList m_completerValues;
};
