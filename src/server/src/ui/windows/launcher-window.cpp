#include "ui/windows/launcher-window.hpp"
#include "widgets/widget-controller.hpp"
#include "widgets/widget-row-model.hpp"
#include "ui/windows/launcher-window-platform.hpp"
#include "ui/qml-dev-loader.hpp"
#include "ui/qml-engine-scope.hpp"
#ifdef Q_OS_LINUX
#include "internal/wayland/xdg-activation.hpp"
#endif
#ifdef WAYLAND_LAYER_SHELL
#include "ui/windows/launcher-zone.hpp"
#endif
#include "ui/bridges/global-shortcut-bridge.hpp"
#include "ui/windows/hud-bridge.hpp"
#include "ui/bridges/keybind-bridge.hpp"
#include "ui/bridges/keyboard-bridge.hpp"
#include "ui/views/view-utils.hpp"
#include "ui/action-panel/action-panel-controller.hpp"
#include "ui/image/image-renderer.hpp"
#include "services/news/news-service.hpp"
#include "ui/alert/alert-model.hpp"
#include "ui/views/bridge-view.hpp"
#include "ui/image/image-source.hpp"
#include "ui/image/image-url.hpp"
#include "ui/bridges/config-bridge.hpp"
#include "ui/bridges/platform-bridge.hpp"
#include "ui/bridges/style-bridge.hpp"
#include "ui/bridges/theme-bridge.hpp"
#include "navigation-controller.hpp"
#include "ui/windows/overlay-controller.hpp"
#include "builtins/vicinae/bug-report-url.hpp"
#include "builtins/vicinae/vicinae-store-view-host.hpp"
#include "builtins/ai/ai.hpp"
#include "builtins/ai/ai.hpp"
#include "services/ai/ai-preferences.hpp"
#include "services/ai/ai-service.hpp"
#include "services/ai/ai-service.hpp"
#include "services/root-item-manager/root-item-manager.hpp"
#include "ui/settings/settings-controller.hpp"
#include "services/toast/toast-service.hpp"
#include "services/update/update-service.hpp"
#include "config/config.hpp"
#include "services/keybinding/keybinding-service.hpp"
#include "service-registry.hpp"
#include "services/app-service/app-service.hpp"
#include "services/file-chooser/file-chooser-service.hpp"
#include "environment.hpp"
#include "vicinae.hpp"
#include "internal/keyboard/keyboard.hpp"
#include "ui/views/base-view.hpp"
#include "ui/action-panel/action-panel-state.hpp"
#include <QCursor>
#include <QDateTime>
#include <QDir>
#include <QGuiApplication>
#include <QQmlContext>
#include <QQuickWindow>
#include <QScreen>
#include <QStandardPaths>
#include <QWindow>
#include <QKeyEvent>
#include <utility>
#include <qcoreevent.h>
#include <qlogging.h>
#include <algorithm>
#include <filesystem>
#include <memory>
#include <glaze/glaze.hpp>

struct SavedWindowPosition {
  std::string screen;
  int x = 0;
  int y = 0;
};

namespace {

constexpr int DRAG_SNAP_DISTANCE = 32;
constexpr int MIN_VISIBLE_ON_RESTORE = 40;
constexpr int COMMAND_HOLD_DELAY = 250;
// as in Raycast, the row's numbers show once the modifiers are held for about 430 ms
constexpr int ROW_NUMBERS_HOLD_DELAY = 430;
#ifdef Q_OS_MACOS
constexpr Qt::KeyboardModifiers ROW_NUMBER_MODIFIERS = Qt::ControlModifier | Qt::AltModifier;
#else
constexpr Qt::KeyboardModifiers ROW_NUMBER_MODIFIERS = Qt::ControlModifier | Qt::ShiftModifier;
#endif

std::filesystem::path windowPositionPath() { return Omnicast::stateDir() / "launcher-window.json"; }

class WindowPlacement : public LauncherPlacement {
public:
  explicit WindowPlacement(QWindow *window) : m_window(window) {}

  QPoint pointer() const override { return QCursor::pos(); }
  QScreen *pointerScreen() const override { return QGuiApplication::screenAt(QCursor::pos()); }
  QRect screenRect(QScreen *screen) const override { return screen->geometry(); }
  QRect availableRect(QScreen *screen) const override { return screen->availableGeometry(); }
  QRect reachableRect(QScreen *screen) const override { return screen->virtualGeometry(); }

  // as if fully expanded so compact mode keeps the same top edge
  QPoint defaultPosition(QScreen *screen, int expandedHeight) const override {
    const QRect avail = screen->availableGeometry();
    return {avail.left() + (avail.width() - m_window->width()) / 2,
            avail.top() + (avail.height() - expandedHeight) / 3};
  }

  QPoint position() const override { return m_window->position(); }
  QSize size() const override { return m_window->size(); }
  QPoint setPosition(QPoint pos) override {
    m_window->setPosition(pos);
    return pos;
  }

private:
  QWindow *m_window;
};

} // namespace

LauncherWindow::LauncherWindow(ApplicationContext &ctx, QObject *parent)
    : QObject(parent), m_ctx(ctx), m_actionPanel(new ActionPanelController(ctx, this)),
      m_footerPanel(new ActionPanelController(ctx, this)),
      m_alertModel(new AlertModel(*ctx.navigation, this)), m_widgets(new WidgetRowModel(*ctx.widgets, this)),
      m_configBridge(new ConfigBridge(this)) {

#ifndef Q_OS_MACOS
  // Ensure Wayland app_id / X11 WM_CLASS is "vicinae"
  QGuiApplication::setDesktopFileName(QStringLiteral("vicinae"));
#endif

  qRegisterMetaType<ImageUrl>("ImageUrl");

  QmlDevLoader::attach(&m_engine, [this]() { reloadRoot(); });
  QmlEngineScope::set(&m_engine, this);
  QmlEngineScope::set(&m_engine, m_configBridge);

  updateLayerShellProps();
  buildFooterMenu();

  auto *services = m_ctx.services;
  connect(services->ai(), &AI::Service::modelsChanged, this, &LauncherWindow::refreshQuickAIAvailability);
  connect(services->config(), &config::Manager::configChanged, this,
          &LauncherWindow::refreshQuickAIAvailability);
  connect(services->rootItemManager(), &RootItemManager::itemsChanged, this,
          &LauncherWindow::refreshQuickAIAvailability);
  connect(this, &LauncherWindow::atRootChanged, this, [this] { updateCanAskAI(); });
  connect(m_widgets, &WidgetRowModel::rowChanged, this, &LauncherWindow::updateWidgetRow);
  connect(this, &LauncherWindow::overlayChanged, this, &LauncherWindow::updateWidgetRow);
  connect(this, &LauncherWindow::completerChanged, this, [this] { updateCanAskAI(); });
  refreshQuickAIAvailability();

  m_commandHoldTimer.setSingleShot(true);
  m_commandHoldTimer.setInterval(COMMAND_HOLD_DELAY);
  connect(&m_commandHoldTimer, &QTimer::timeout, this, [this]() { setCommandHeld(true); });
  m_rowNumbersHoldTimer.setSingleShot(true);
  m_rowNumbersHoldTimer.setInterval(ROW_NUMBERS_HOLD_DELAY);
  connect(&m_rowNumbersHoldTimer, &QTimer::timeout, this, [this] { setRowNumbersHeld(true); });
  connect(qGuiApp, &QGuiApplication::focusWindowChanged, this, [this](QWindow *focus) {
    if (focus != m_window) {
      setCommandHeld(false);
      setRowNumbersHeld(false);
    }
  });

  if (!Environment::isHudDisabled()) {
    m_hudBridge = new HudBridge(this);
    QmlEngineScope::set(&m_engine, m_hudBridge);
  }

  loadRoot();

  auto *nav = ctx.navigation.get();

  m_closeOnFocusLoss = ctx.services->config()->value().closeOnFocusLoss;

  connect(nav, &NavigationController::windowVisiblityChanged, this, &LauncherWindow::handleVisibilityChanged);

  // View lifecycle - viewPoped fires BEFORE ViewState is destroyed
  connect(nav, &NavigationController::viewPoped, this, &LauncherWindow::handleViewPoped);
  connect(nav, &NavigationController::viewReplaced, this, [this]() { m_viewWasReplaced = true; });

  connect(nav, &NavigationController::currentViewChanged, this,
          [this](const NavigationController::ViewState &) { handleCurrentViewChanged(); });

  auto cloakIfHidden = [this]() {
    if (!m_window || m_window->isVisible() || m_cloakedWhileHidden) return;
    LauncherWindowPlatform::cloak(m_window);
    m_cloakedWhileHidden = true;
  };
  connect(nav, &NavigationController::currentViewChanged, this, cloakIfHidden);
  connect(nav, &NavigationController::searchTextTampered, this, cloakIfHidden);

  connect(nav, &NavigationController::loadingChanged, this, [this](bool loading) {
    if (m_isLoading != loading) {
      m_isLoading = loading;
      emit isLoadingChanged();
    }
  });

  connect(nav, &NavigationController::searchVisibilityChanged, this, [this](bool visible) {
    if (m_searchVisible != visible) {
      m_searchVisible = visible;
      emit searchVisibleChanged();
    }
  });

  // Search interactivity (for form views: bar visible but input disabled)
  connect(nav, &NavigationController::searchInteractiveChanged, this, [this](bool interactive) {
    if (m_searchInteractive != interactive) {
      m_searchInteractive = interactive;
      emit searchInteractiveChanged();
    }
  });

  connect(nav, &NavigationController::searchRedactedChanged, this, [this](bool redacted) {
    if (m_searchRedacted != redacted) {
      m_searchRedacted = redacted;
      emit searchRedactedChanged();
    }
  });

  // Window size override (e.g. dmenu --width/--height)
  connect(nav, &NavigationController::windowSizeRequested, this, [this](QSize size) {
    m_overrideWidth = size.width();
    m_overrideHeight = size.height();
    emit windowSizeOverrideChanged();
  });

  connect(nav, &NavigationController::backButtonVisibilityChanged, this, [this](bool visible) {
    if (m_showBackButton != visible) {
      m_showBackButton = visible;
      emit showBackButtonChanged();
    }
  });

  connect(nav, &NavigationController::statusBarVisiblityChanged, this, [this](bool visible) {
    if (m_statusBarVisible != visible) {
      m_statusBarVisible = visible;
      emit statusBarVisibleChanged();
    }
  });

  // Search state: programmatic text changes (e.g. from extensions)
  connect(nav, &NavigationController::searchTextTampered, this, [this](const QString &text) {
    emit searchTextUpdated(text);
    tryCompaction();
  });

  connect(nav, &NavigationController::searchPlaceholderTextChanged, this, [this](const QString &text) {
    if (m_searchPlaceholder != text) {
      m_searchPlaceholder = text;
      emit searchPlaceholderChanged();
    }
  });

  connect(nav, &NavigationController::activeActionPanelChanged, this,
          [this, nav]() { m_actionPanel->syncToView(nav->topState()->sender); });

  connect(nav, &NavigationController::viewPushed, this, [this](const BaseView *) {
    m_actionPanel->close();
    m_footerPanel->close();
  });

  connect(m_footerPanel, &ActionPanelController::openChanged, this, [this]() {
    if (m_footerPanel->isOpen()) {
      setCompacted(false);
      m_actionPanel->close();
    }
  });
  connect(m_actionPanel, &ActionPanelController::openChanged, this, [this]() {
    if (m_actionPanel->isOpen()) {
      setCompacted(false);
      m_footerPanel->close();
    }
  });

  connect(nav, &NavigationController::navigationStatusChanged, this,
          [this](const QString &title, const ImageURL &icon) {
            m_navigationTitle = title;
            m_navigationIcon = ImageUrl(icon);
            emit navigationStatusChanged();
          });

  connect(nav, &NavigationController::completerFocusedRequested, this,
          &LauncherWindow::completerFocusRequested);
  connect(nav, &NavigationController::completionCreated, this, [this](const CompleterState &state) {
    m_hasCompleter = true;
    m_completerArgs.clear();
    for (const auto &arg : state.args) {
      QVariantMap map;
      map[QStringLiteral("name")] = arg.name;
      map[QStringLiteral("placeholder")] = arg.placeholder;
      map[QStringLiteral("required")] = arg.required;
      map[QStringLiteral("type")] = arg.type == CommandArgument::Password   ? QStringLiteral("password")
                                    : arg.type == CommandArgument::Dropdown ? QStringLiteral("dropdown")
                                                                            : QStringLiteral("text");
      if (arg.data) {
        QVariantList items;
        for (const auto &d : *arg.data) {
          items.append(QVariantMap{{QStringLiteral("title"), d.title}, {QStringLiteral("value"), d.value}});
        }
        map[QStringLiteral("data")] = items;
      }
      m_completerArgs.append(map);
    }
    m_completerIcon = qml::imageSourceFor(state.icon);
    // Initialize values from state (may already have values from restore)
    m_completerValues.clear();
    for (const auto &arg : state.args) {
      m_completerValues.append(
          QVariantMap{{QStringLiteral("name"), arg.name}, {QStringLiteral("value"), QString()}});
    }
    emit completerChanged();
    emit completerValuesChanged();
    updateCanAskAI();
  });

  connect(nav, &NavigationController::completionDestroyed, this, [this]() {
    m_hasCompleter = false;
    m_completerArgs.clear();
    m_completerIcon.clear();
    m_completerValues.clear();
    emit completerChanged();
    emit completerValuesChanged();
    updateCanAskAI();
  });

  connect(nav, &NavigationController::completionValuesChanged, this, [this](const ArgumentValues &values) {
    m_completerValues.clear();
    for (const auto &[name, value] : values) {
      m_completerValues.append(QVariantMap{{QStringLiteral("name"), name}, {QStringLiteral("value"), value}});
    }
    emit completerValuesChanged();
  });

  connect(nav, &NavigationController::invalidCompletionFired, this,
          &LauncherWindow::completerValidationFailed);

  connect(nav, &NavigationController::frameCaptureRequested, this, &LauncherWindow::captureFrame);

  if (m_hudBridge) {
    connect(nav, &NavigationController::showHudRequested, m_hudBridge, &HudBridge::show);
    connect(nav, &NavigationController::dictationHudRequested, m_hudBridge, &HudBridge::showDictation);
    connect(nav, &NavigationController::activityHudRequested, m_hudBridge, &HudBridge::showActivity);
  }

  auto *toast = m_ctx.services->toastService();
  connect(toast, &ToastService::toastActivated, this, [this](const Toast *t) {
    m_toastActive = true;
    m_toastTitle = t->title();
    m_toastMessage = t->message();
    m_toastStyle = static_cast<int>(t->priority());
    tryCompaction(); // we don't want to compact if there is a toast to show
    emit toastChanged();
    emit toastActiveChanged();
  });
  connect(toast, &ToastService::toastHidden, this, [this]() {
    m_toastActive = false;
    emit toastActiveChanged();
  });

  connect(m_ctx.services->updateService(), &UpdateService::updateChanged, this,
          &LauncherWindow::tryCompaction);

  connect(m_ctx.services->config(), &config::Manager::configChanged, this,
          [this](const auto &, const auto &) {
            m_closeOnFocusLoss = m_ctx.services->config()->value().closeOnFocusLoss;
            applyWindowConfig();
            tryCompaction();
          });

  auto *fileChooser = m_ctx.services->fileChooserService();
  connect(fileChooser, &FileChooserService::dialogOpened, this, [this]() {
    if (!m_window || !m_window->isActive()) return;
    m_pendingLauncherFileChoice = true;
    emit filePickingChanged();
    setExclusiveFocus(false);
    if (isLayerShellActive()) { m_ctx.navigation->closeWindow({.popToRootType = PopToRootType::Suspended}); }
  });
  connect(fileChooser, &FileChooserService::dialogClosed, this, [this](bool resumeCaller) {
    if (m_pendingLauncherFileChoice) {
      m_pendingLauncherFileChoice = false;
      emit filePickingChanged();
      setExclusiveFocus(true);
      if (!resumeCaller) {
        m_ctx.navigation->closeWindow();
        m_ctx.navigation->releaseSuspendedClose();
      } else if (isLayerShellActive()) {
        m_ctx.navigation->showWindow();
      } else if (m_window) {
        m_window->requestActivate();
      }
    }
  });
  connect(nav, &NavigationController::viewPoped, this, [this, fileChooser](const BaseView *) {
    if (m_window && m_window->isActive() && fileChooser->isActive()) fileChooser->cancel();
  });

  connect(ctx.overlay.get(), &OverlayController::overlayChanged, this, [this]() {
    m_hasOverlay = m_ctx.overlay->hasOverlay();
    m_overlayHost = m_ctx.overlay->current();

    if (m_overlayHost) {
      auto url = m_overlayHost->property("qmlComponentUrl");
      m_overlayUrl = url.isValid() ? url.toUrl() : QUrl();
    } else {
      m_overlayUrl.clear();
    }

    emit overlayChanged();
  });
}

bool LauncherWindow::eventFilter(QObject *obj, QEvent *event) {
  if (obj != m_window) return QObject::eventFilter(obj, event);

  // makes sure we keep our state in sync if the compositor is the one raising/closing the window for some
  // reason. typically useful to handle close on focus loss on gnome with the gnome extension
  if (event->type() == QEvent::Show) {
    m_ctx.navigation->showWindow();
  } else if (event->type() == QEvent::Hide) {
    m_ctx.navigation->closeWindow();
  }

  else if (event->type() == QEvent::ShortcutOverride) {
    syncCommandHeld(static_cast<QKeyEvent *>(event)); // NOLINT
  }

  else if (event->type() == QEvent::KeyPress || event->type() == QEvent::KeyRelease) {
    auto *ke = static_cast<QKeyEvent *>(event); // NOLINT
    // KeypadModifier marks key origin, not user intent; strip it so numpad
    // arrows compare equal to main-keyboard arrows downstream.
    if (ke->modifiers().testFlag(Qt::KeypadModifier)) {
      ke->setModifiers(ke->modifiers() & ~Qt::KeypadModifier);
    }
    syncCommandHeld(ke);
    if (event->type() == QEvent::KeyRelease) { return QObject::eventFilter(obj, event); }
    // the current view host gets first pick at any key press, unless a component
    // that owns the keyboard (overlay, alert, action panel) is up.
    const bool viewOwnsInput =
        !m_hasOverlay && !m_alertModel->visible() && !m_actionPanel->isOpen() && !m_footerPanel->isOpen();
    if (viewOwnsInput && handleWidgetKey(ke)) return true;
    if (viewOwnsInput) {
      auto *host = dynamic_cast<ViewHostBase *>(m_commandViewHost);
      if (host && host->inputFilter(ke)) return true;
    }
    // unmodified keys (return included) belong to the focused component: forwarding
    // them globally would steal text input or returns meant for local widgets such as
    // text areas, overlays or the opened action panel.
    if (ke->modifiers() != Qt::NoModifier &&
        forwardKey(ke->key(), static_cast<int>(ke->modifiers()), static_cast<int>(ke->nativeScanCode()))) {
      return true;
    }
  }

  // only works on some compositors.
  // we could probably make it work everywhere layer shell is supported by adding a layer behind ours.
  else if (event->type() == QEvent::MouseMove && m_closeOnFocusLoss) {
    auto *me = static_cast<QMouseEvent *>(event); // NOLINT
    QRect const contentRect(0, 0, m_window->width(), m_window->height());
    if (me->buttons() == Qt::NoButton && !contentRect.contains(me->position().toPoint())) {
      m_ctx.navigation->closeWindow();
    }
  }

  return QObject::eventFilter(obj, event);
}

bool LauncherWindow::handleWidgetKey(QKeyEvent *event) {
  if (!m_widgets->shown()) return false;

  auto &widgets = *m_ctx.widgets;
  const auto key = event->key();
  const auto mods = event->modifiers();
  const bool plain = mods == Qt::NoModifier;
  const int selected = widgets.selectedIndex();
  const int count = m_widgets->rowCount();

  // ⌥⌘1 to ⌥⌘0 run the row's numbered items whatever is selected, as in Raycast; a number past the last one
  // does nothing, and nothing is typed
  if (mods == ROW_NUMBER_MODIFIERS) {
    for (const auto &candidate : Keyboard::KeyPress(*event).candidates()) {
      const auto digit = candidate.key();
      if (digit < Qt::Key_0 || digit > Qt::Key_9) continue;
      widgets.activateRowNumber(digit == Qt::Key_0 ? 10 : digit - Qt::Key_0);
      return true;
    }
  }

  if (selected < 0) {
    // in compact mode the first ↓ selects a card and the window stays compact
    if (m_compacted && plain && key == Qt::Key_Down) {
      widgets.select(0);
      return true;
    }
    return false;
  }

  if (mods == Qt::ControlModifier && key >= Qt::Key_1 && key <= Qt::Key_9) {
    widgets.activateItem(selected, key - Qt::Key_1);
    return true;
  }

  // the card's shortcuts come before the view's own bindings, such as ↑ cycling the search history
  if (!plain) {
    if (m_actionPanel->activateBoundAction(Keyboard::KeyPress(*event))) return true;
    // the configured up and down keys (Ctrl+P/N, Ctrl+K/J) leave the row as the arrows do
    const auto &keybinding = m_ctx.services->config()->value().keybinding;
    if (KeyBindingService::isDownKey(event, keybinding)) {
      widgets.clearSelection();
      expand();
      return true;
    }
    if (KeyBindingService::isUpKey(event, keybinding)) {
      widgets.clearSelection();
      tryCompaction();
      return true;
    }
    return false;
  }

  switch (key) {
  case Qt::Key_Left:
    if (selected > 0) widgets.select(selected - 1);
    return true;
  case Qt::Key_Right:
    if (selected < count - 1) widgets.select(selected + 1);
    return true;
  case Qt::Key_Down:
    widgets.clearSelection();
    expand();
    return true;
  case Qt::Key_Up:
    widgets.clearSelection();
    tryCompaction();
    return true;
  case Qt::Key_Return:
  case Qt::Key_Enter:
    return m_actionPanel->activateBoundAction(Keyboard::KeyPress(Qt::Key_Return, Qt::NoModifier, 0));
  case Qt::Key_PageUp:
  case Qt::Key_PageDown:
  case Qt::Key_Home:
  case Qt::Key_End:
    // the results move: the card is left, and the key goes on to them
    widgets.clearSelection();
    return false;
  default:
    return false;
  }
}

void LauncherWindow::handleVisibilityChanged(bool visible) {
  if (!m_window) return;

  if (visible) {
    applyWindowConfig();
    tryCompaction();
    // On macOS the QML window has already made itself visible, and show() would also reset the window
    // state: AppKit reports the fixed-size panel as zoomed, so Qt would animate an un-zoom that blocks
    // for ~40 ms and can move the window.
#ifndef Q_OS_MACOS
    m_window->show();
#endif
    m_window->raise();
    LauncherWindowPlatform::grantForeground();
    m_window->requestActivate();
#ifdef Q_OS_LINUX
    // layer-shell has its own focus mechanism, we don't need a token
    if (!isLayerShellActive()) { Wayland::XdgActivation::activateWindow(m_window); }
#endif
  } else {
    updateWidgetRow();
    setCommandHeld(false);
    setRowNumbersHeld(false);
    LauncherWindowPlatform::suppressHeldKeyReleases();
    if (m_dragOverlayVisible) endWindowDrag();
    m_window->hide();
    updateWindowTitle();
  }
}

void LauncherWindow::loadRoot() {
  m_engine.load(
#if defined(Q_OS_MACOS)
      qml::componentUrl(u"LauncherWindowMacOS")
#elif defined(Q_OS_WIN)
      qml::componentUrl(u"LauncherWindowWindows")
#else
      isLayerShellActive() ? qml::componentUrl(u"LauncherWindowLayerShell")
                           : qml::componentUrl(u"LauncherWindow")
#endif
  );

  auto rootObjects = m_engine.rootObjects();
  if (!rootObjects.isEmpty()) {
    m_window = qobject_cast<QQuickWindow *>(rootObjects.first());
    if (m_window) { m_defaultWindowTitle = m_window->title(); }
  }
  if (!m_window) { qWarning() << "launcher window did not load synchronously: no root window"; }

  if (m_window && isLayerShellActive()) {
#ifdef WAYLAND_LAYER_SHELL
    m_placement = std::make_unique<LauncherZonePlacement>(m_window);
#endif
  } else if (m_window && canPositionWindow()) {
    m_placement = std::make_unique<WindowPlacement>(m_window);
  }

  applyWindowConfig();

  if (m_hudBridge) {
    m_engine.load(
#if defined(Q_OS_MACOS)
        qml::componentUrl(u"HudWindowMacOS")
#elif defined(Q_OS_WIN)
        qml::componentUrl(u"HudWindowWindows")
#else
        qml::componentUrl(u"HudWindowLayerShell")
#endif
    );
  }

  // Track window activation so toggleWindow() and closeOnFocusLoss work correctly
  if (m_window) {
    m_ctx.navigation->setWindow(m_window);
    connect(m_window, &QQuickWindow::activeChanged, this, [this]() {
      // unloadRoot() nulls m_window before deleting the underlying window, whose
      // teardown synchronously resigns key and re-enters here.
      if (!m_window) return;
      if (!m_window->isActive()) {
        setCommandHeld(false);
        setRowNumbersHeld(false);
      }
      // losing focus to our own file dialog or to a selection capture is not user focus loss
      if (m_pendingLauncherFileChoice || LauncherWindowPlatform::foregroundLent()) return;
      m_ctx.navigation->setWindowActivated(m_window->isActive());
    });
    connect(m_window, &QWindow::visibleChanged, this, [this](bool visible) {
      if (visible && std::exchange(m_cloakedWhileHidden, false)) {
        LauncherWindowPlatform::uncloakAfterNextFrame(m_window);
      }
    });
    m_window->installEventFilter(this);
  }
}

bool LauncherWindow::foregroundLent() { return LauncherWindowPlatform::foregroundLent(); }

void LauncherWindow::unloadRoot() {
  if (m_dragOverlayVisible) endWindowDrag();
  m_ctx.navigation->setWindow(nullptr);
  m_placement.reset();
  m_window = nullptr;
  m_dragOverlayWindow = nullptr;
  const auto roots = m_engine.rootObjects();
  for (auto *root : roots)
    delete root;
}

void LauncherWindow::reloadRoot() {
  const bool wasVisible = m_ctx.navigation->isWindowOpened();
  unloadRoot();
  loadRoot();
  replayViewStack();
  if (wasVisible) emit m_ctx.navigation->windowVisiblityChanged(true);
}

void LauncherWindow::replayViewStack() {
  auto *nav = m_ctx.navigation.get();
  for (const auto &state : nav->viewStack()) {
    auto *bridge = dynamic_cast<ViewHostBase *>(state->sender);
    if (!bridge) continue;
    emit commandViewPushed(bridge->qmlComponentUrl(), bridge->qmlProperties());
  }
  emit searchTextUpdated(nav->searchText());
  if (m_hasOverlay) emit overlayChanged();
  tryCompaction();
}

void LauncherWindow::handleViewPoped(const BaseView *view) {
  m_actionPanel->close();
  emit commandViewPopped();
  m_viewWasPopped = true;
}

void LauncherWindow::handleCurrentViewChanged() {
  auto *nav = m_ctx.navigation.get();
  bool const wasPopped = m_viewWasPopped;
  bool const wasReplaced = m_viewWasReplaced;
  m_viewWasPopped = false;
  m_viewWasReplaced = false;

  auto *state = nav->topState();
  if (!state || !state->sender) return;

  auto *bridge = dynamic_cast<ViewHostBase *>(state->sender);
  if (!bridge) return;

  updateWindowTitle();

  bool const isRoot = nav->viewStackSize() == 1;

  if (m_atRoot != isRoot) {
    m_atRoot = isRoot;
    emit atRootChanged();
  }

  if (m_overrideWidth != 0 || m_overrideHeight != 0) {
    m_overrideWidth = 0;
    m_overrideHeight = 0;
    emit windowSizeOverrideChanged();
  }

  disconnect(m_searchAccessoryConnection);
  m_searchAccessoryConnection =
      connect(bridge, &ViewHostBase::searchAccessoryUrlChanged, this, [this, bridge]() {
        auto url = bridge->qmlSearchAccessoryUrl();
        if (m_searchAccessoryUrl != url) {
          m_searchAccessoryUrl = url;
          emit searchAccessoryChanged();
        }
      });

  auto newAccessoryUrl = bridge->qmlSearchAccessoryUrl();
  if (m_searchAccessoryUrl != newAccessoryUrl) {
    m_searchAccessoryUrl = newAccessoryUrl;
    emit searchAccessoryChanged();
  }
  if (m_commandViewHost != bridge) {
    m_commandViewHost = bridge;
    emit commandViewHostChanged();
  }

  if (!wasPopped) {
    if (wasReplaced) {
      emit commandViewReplaced(bridge->qmlComponentUrl(), bridge->qmlProperties());
    } else {
      emit commandViewPushed(bridge->qmlComponentUrl(), bridge->qmlProperties());
    }
    bridge->loadInitialData();
  } else {
    bridge->onReactivated();
  }
  tryCompaction();
}

void LauncherWindow::updateWindowTitle() {
  if (!m_window) return;

  QString title = m_defaultWindowTitle;
  auto *nav = m_ctx.navigation.get();

  if (!nav->isRootSearch()) {
    if (const auto *cmd = nav->activeCommand()) {
      title = QStringLiteral("%1 [%2]").arg(m_defaultWindowTitle, QString::fromStdString(cmd->uniqueId()));
    }
  }

  m_pendingWindowTitle.clear();
  if (m_window->title() == title) return;

  // The dynamic title is generally used in order to exclude the Vicinae window from
  // screen recordings when a sensitive command is active (e.g clipboard history). We need
  // to make sure we don't unexpectedly show the last few frames of the sensitive view before
  // the title is actually changed. To that end, we wait a few frames before applying the title
  // change.
  if (m_window->isVisible() && m_window->title() != m_defaultWindowTitle) {
    m_pendingWindowTitle = title;
    applyPendingWindowTitle(2);
    return;
  }

  m_window->setTitle(title);
}

void LauncherWindow::applyPendingWindowTitle(int framesRemaining) {
  connect(
      m_window, &QQuickWindow::frameSwapped, this,
      [this, framesRemaining] {
        if (m_pendingWindowTitle.isEmpty()) return;
        if (framesRemaining > 1) {
          applyPendingWindowTitle(framesRemaining - 1);
          return;
        }
        m_window->setTitle(m_pendingWindowTitle);
        m_pendingWindowTitle.clear();
      },
      static_cast<Qt::ConnectionType>(Qt::QueuedConnection | Qt::SingleShotConnection));
}

void LauncherWindow::forwardSearchText(const QString &text) {
  m_ctx.navigation->broadcastSearchText(text);
  tryCompaction();
}

void LauncherWindow::handleTab() {
  if (!m_canAskAI || !m_ctx.navigation->isRootSearch()) return;

  m_ctx.navigation->activateEntrypoint(
      EntrypointId{std::string(QuickAI::REPOSITORY_ID), std::string(QuickAI::COMMAND_ID)},
      {.props = {.fallbackText = m_ctx.navigation->searchText()}});
}

QVariantList LauncherWindow::askAITokens() const { return Keyboard::Shortcut(Qt::Key_Tab).toDisplayTokens(); }

void LauncherWindow::refreshQuickAIAvailability() {
  auto *services = m_ctx.services;
  const EntrypointId id{std::string(QuickAI::REPOSITORY_ID), std::string(QuickAI::COMMAND_ID)};
  const auto &providers = services->config()->value().providers;
  const auto provider = providers.find(id.provider);
  auto *root = services->rootItemManager();

  const bool enabled = (provider == providers.end() || provider->second.enabled.value_or(true)) &&
                       root->itemMetadata(id).enabled;
  const auto model = AI::defaultModel(*services->config());

  m_quickAIAvailable = enabled && model && services->ai()->isAvailable(*model, AI::Capability::Completion);
  updateCanAskAI();
}

void LauncherWindow::updateCanAskAI() {
  const bool value = m_quickAIAvailable && m_atRoot && !m_hasCompleter;
  if (value == m_canAskAI) return;
  m_canAskAI = value;
  emit canAskAIChanged();
}

bool LauncherWindow::forwardKey(int rawKey, int modifiers, int scanCode) {
  if (m_actionPanel->capturesAllKeys()) return false;

  const Keyboard::KeyPress press(static_cast<Qt::Key>(rawKey), static_cast<Qt::KeyboardModifiers>(modifiers),
                                 static_cast<quint32>(scanCode));
  const auto mods = press.mods();
  const int key = press.key();
  const bool isReturn = key == Qt::Key_Return;
  const bool isActionArrow = !m_searchInteractive && (key == Qt::Key_Left || key == Qt::Key_Right);
  const bool unmodified = (mods & ~Qt::KeypadModifier) == Qt::NoModifier;

  // unmodified keys are regular text input, except return which the action panel
  // knows how to handle, and left/right which actions may bind when the search is read-only
  if (unmodified && !isReturn && !isActionArrow) return false;

  if (unmodified && m_compacted) {
    expand();
    return true;
  }

  switch (key) {
  case Qt::Key_Shift:
  case Qt::Key_Control:
  case Qt::Key_Alt:
  case Qt::Key_Meta:
    return false;
  default:
    break;
  }

  // shortcuts that actions cannot override
  if (mods == Qt::ControlModifier) {
    switch (key) {
    case Qt::Key_A:
    case Qt::Key_C:
    case Qt::Key_V:
    case Qt::Key_Z:
      return false;
    default:
      break;
    }
  }

  if (const Keyboard::Shortcut capture(Keybind::CaptureFrame); capture.isValid() && press.matches(capture)) {
    captureFrame();
    return true;
  }

  if (m_actionPanel->activateBoundAction(press)) return true;

  if (press.matches(Keyboard::Shortcut(Keybind::OpenSettings))) {
    m_ctx.navigation->closeWindow();
    m_ctx.settings->openWindow();
    return true;
  }

  return false;
}

void LauncherWindow::captureFrame() {
  if (!m_window) return;

  m_capturing = true;
  emit capturingChanged();
  const QImage frame = m_window->grabWindow();
  m_capturing = false;
  emit capturingChanged();

  const qreal dpr = m_window->effectiveDevicePixelRatio();
  const QRectF rect = m_window->property("launcherRect").toRectF();
  const QRect pixels =
      QRectF(rect.topLeft() * dpr, rect.size() * dpr).toAlignedRect().intersected(frame.rect());
  const QDir dir(QStandardPaths::writableLocation(QStandardPaths::PicturesLocation));
  const QString path = dir.filePath(
      QStringLiteral("vicinae-%1.png").arg(QDateTime::currentDateTime().toString("yyyyMMdd-HHmmss-zzz")));
  auto *toast = m_ctx.services->toastService();

  if (pixels.isEmpty() || !dir.mkpath(".") || !frame.copy(pixels).save(path)) {
    qWarning() << "Failed to capture launcher frame to" << path;
    toast->failure(tr("Failed to capture frame"));
    return;
  }

  qInfo() << "Captured launcher frame to" << path;
  toast->success(tr("Frame captured"), path);
}

void LauncherWindow::setCommandHeld(bool held) {
  if (!held) m_commandHoldTimer.stop();
  if (m_commandHeld == held) return;
  m_commandHeld = held;
  emit commandHeldChanged();
}

void LauncherWindow::setRowNumbersHeld(bool held) {
  if (!held) m_rowNumbersHoldTimer.stop();
  if (m_rowNumbersHeld == held) return;
  m_rowNumbersHeld = held;
  emit rowNumbersHeldChanged();
}

void LauncherWindow::syncCommandHeld(const QKeyEvent *event) {
  // a held key's repeats say nothing new about which modifiers are down
  if (event->isAutoRepeat()) return;
  const bool pressed = event->type() == QEvent::KeyPress;
  const auto modifier = Keyboard::modifierForKey(static_cast<Qt::Key>(event->key()));

  auto modifiers = event->modifiers() & ~Qt::KeypadModifier;
  if (modifier) modifiers.setFlag(*modifier, pressed);

  if (modifiers != ROW_NUMBER_MODIFIERS || (pressed && !modifier)) {
    setRowNumbersHeld(false);
  } else if (pressed && !m_rowNumbersHeld && !m_rowNumbersHoldTimer.isActive()) {
    m_rowNumbersHoldTimer.start();
  }

  if (modifiers != Qt::ControlModifier || (pressed && !modifier)) {
    setCommandHeld(false);
    return;
  }

  if (pressed && !m_commandHeld && !m_commandHoldTimer.isActive()) m_commandHoldTimer.start();
}

void LauncherWindow::goBack() {
  m_ctx.navigation->goBack();
  emit viewNavigatedBack();
}

void LauncherWindow::handleEscape() {
  // a card being dragged goes back to its place, and the window stays
  if (m_widgets->dragging()) {
    m_widgets->cancelDrag();
    return;
  }

  if (m_ctx.widgets->selectedIndex() >= 0) {
    m_ctx.widgets->clearSelection();
    return;
  }

  if (m_ctx.services->config()->value().escapeKeyBehavior == "close_window") {
    m_ctx.navigation->closeWindow();
    return;
  }

  goBack();
}

void LauncherWindow::popToRoot() {
  m_ctx.navigation->popToRoot();
  emit viewNavigatedBack();
}

bool LauncherWindow::popOnBackspace() { return m_ctx.services->config()->value().popOnBackspace; }

void LauncherWindow::setCompleterValue(int index, const QString &value) {
  auto *nav = m_ctx.navigation.get();
  auto values = nav->completionValues();
  if (index < 0 || std::cmp_greater_equal(index, values.size())) return;
  values[index].second = value;
  nav->setCompletionValues(values);
}

QRect LauncherWindow::cursorScreenGeometry() const {
  auto *screen = QGuiApplication::screenAt(QCursor::pos());
  if (!screen) screen = QGuiApplication::primaryScreen();
  return screen ? screen->geometry() : QRect();
}

bool LauncherWindow::canPositionWindow() const {
  return Environment::supportsArbitraryWindowPlacement() || isLayerShellActive();
}

void LauncherWindow::positionOnCursorScreen() {
  if (!m_placement) return;
  auto *screen = m_placement->pointerScreen();
  if (!screen) screen = QGuiApplication::primaryScreen();
  if (!screen) return;

  const int refHeight =
      m_overrideHeight ? m_overrideHeight : m_ctx.services->config()->value().launcherWindow.size.height;
  m_placement->setPosition(m_placement->defaultPosition(screen, refHeight));
}

bool LauncherWindow::restoreWindowPosition() {
  if (!m_placement) return false;

  SavedWindowPosition saved;
  std::string buf;
  if (glz::read_file_json(saved, windowPositionPath().string(), buf)) return false;

  const auto screens = QGuiApplication::screens();
  auto it = std::ranges::find(screens, QString::fromStdString(saved.screen), &QScreen::name);
  if (it == screens.end()) return false;

  // exact restore, deliberately unclamped: partial-offscreen placements are legitimate
  const QPoint pos = m_placement->screenRect(*it).topLeft() + QPoint(saved.x, saved.y);
  const QRect winRect(pos, m_placement->size());
  const QRect visible = winRect & m_placement->reachableRect(*it);
  if (visible.width() < MIN_VISIBLE_ON_RESTORE || visible.height() < MIN_VISIBLE_ON_RESTORE) return false;

  m_placement->setPosition(pos);
  return true;
}

void LauncherWindow::applyShowPlacement() {
  if (!restoreWindowPosition()) positionOnCursorScreen();
}

void LauncherWindow::prepareShow() {
  if (m_window) applyShowPlacement();
}

void LauncherWindow::beginWindowDrag() {
  if (!m_placement || m_dragOverlayVisible) return;

  m_dragOffset = m_placement->pointer() - m_placement->position();
  auto *screen = m_placement->pointerScreen();
  if (!screen) screen = m_window->screen();
  computeDragAnchors(screen);
  updateActiveDragAnchor(m_placement->position());
  m_dragOverlayVisible = true;
  emit dragOverlayChanged();
  LauncherWindowPlatform::prepareOverlayWindow(m_dragOverlayWindow);
}

void LauncherWindow::registerDragOverlay(QQuickWindow *window) { m_dragOverlayWindow = window; }

void LauncherWindow::updateWindowDrag() {
  if (!m_placement || !m_dragOverlayVisible) return;

  const QPoint pos = m_placement->pointer() - m_dragOffset;
  auto *screen = m_placement->pointerScreen();
  if (screen && screen != m_dragScreen) computeDragAnchors(screen);
  updateActiveDragAnchor(m_placement->setPosition(pos));
}

void LauncherWindow::endWindowDrag() {
  if (!m_dragOverlayVisible) return;

  if (m_dragActiveAnchor >= 0 && m_placement)
    m_placement->setPosition(m_dragAnchorTargets[m_dragActiveAnchor]);
  saveWindowPosition();
  m_dragOverlayVisible = false;
  emit dragOverlayChanged();
  if (m_dragActiveAnchor != -1) {
    m_dragActiveAnchor = -1;
    emit dragActiveAnchorChanged();
  }
}

void LauncherWindow::computeDragAnchors(QScreen *screen) {
  m_dragScreen = screen;
  m_dragAnchorTargets.clear();
  m_dragAnchors.clear();
  m_dragGuideXs.clear();
  m_dragGuideYs.clear();
  if (!screen || !m_placement) return;

  const QRect avail = m_placement->availableRect(screen);
  const QRect bounds = m_placement->screenRect(screen);
  const int w = m_placement->size().width();
  const int h = m_placement->size().height();
  const int xs[] = {avail.left(), avail.left() + (avail.width() - w) / 2, avail.left() + avail.width() - w};
  const int ys[] = {avail.top(), avail.top() + (avail.height() - h) / 2, avail.top() + avail.height() - h};

  for (int y : ys) {
    for (int x : xs) {
      m_dragAnchorTargets.push_back(QPoint(x, y));
      const QPoint center = QPoint(x, y) - bounds.topLeft() + QPoint(w / 2, h / 2);
      m_dragAnchors.push_back(
          QVariantMap{{QStringLiteral("x"), center.x()}, {QStringLiteral("y"), center.y()}});
      if (!m_dragGuideXs.contains(center.x())) m_dragGuideXs.push_back(center.x());
      if (!m_dragGuideYs.contains(center.y())) m_dragGuideYs.push_back(center.y());
    }
  }

  m_dragOverlayGeometry = bounds;
  emit dragOverlayChanged();
}

void LauncherWindow::updateActiveDragAnchor(QPoint windowPos) {
  int best = -1;
  int bestDist = DRAG_SNAP_DISTANCE * DRAG_SNAP_DISTANCE;
  for (int i = 0; i < m_dragAnchorTargets.size(); ++i) {
    const QPoint d = windowPos - m_dragAnchorTargets[i];
    const int dist = d.x() * d.x() + d.y() * d.y();
    if (dist < bestDist) {
      bestDist = dist;
      best = i;
    }
  }
  if (m_dragActiveAnchor != best) {
    m_dragActiveAnchor = best;
    emit dragActiveAnchorChanged();
  }
}

void LauncherWindow::saveWindowPosition() {
  if (!m_placement) return;
  QScreen *screen = m_window->screen();
  if (!screen) return;

  const QPoint rel = m_placement->position() - m_placement->screenRect(screen).topLeft();
  const SavedWindowPosition saved{.screen = screen->name().toStdString(), .x = rel.x(), .y = rel.y()};
  std::string buf;
  if (auto const error = glz::write_file_json(saved, windowPositionPath().string(), buf)) {
    qWarning() << "Failed to write launcher window position" << windowPositionPath().string();
  }
}

void LauncherWindow::openFooterMenu() { m_footerPanel->toggle(true); }

void LauncherWindow::buildFooterMenu() {
  auto state = std::make_unique<ActionPanelState>();
  state->setAutoSelectPrimary(false);
  state->setTitle(QStringLiteral("Vicinae"));
  state->setId(QStringLiteral("footer-menu"));

  auto *appSection = state->createSection();
  appSection->addAction(
      new StaticAction(tr("Open Settings"), ImageURL::builtin(BuiltinIcon::Cog), [](ApplicationContext *ctx) {
        ctx->navigation->closeWindow();
        ctx->settings->openWindow();
      }));
  appSection->addAction(new StaticAction(tr("Keyboard Shortcuts"), ImageURL::builtin(BuiltinIcon::Keyboard),
                                         [](ApplicationContext *ctx) {
                                           ctx->navigation->closeWindow();
                                           ctx->settings->openTab(QStringLiteral("shortcuts"));
                                         }));
  appSection->addAction(new StaticAction(tr("Extension Store"), ImageURL::builtin(BuiltinIcon::Cart),
                                         [](ApplicationContext *ctx) {
                                           ctx->navigation->popToRoot();
                                           ctx->navigation->clearSearchText();
                                           ctx->navigation->pushView(new VicinaeStoreViewHost);
                                         }));

  auto *helpSection = state->createSection();
  helpSection->addAction(new StaticAction(tr("Documentation"), ImageURL::builtin(BuiltinIcon::Book),
                                          [](ApplicationContext *ctx) {
                                            ctx->services->appDb()->openTarget(Omnicast::DOC_URL);
                                            ctx->navigation->showHud(tr("Opened in browser"));
                                          }));
  helpSection->addAction(
      new StaticAction(tr("Report a Bug"), ImageURL::builtin(BuiltinIcon::Bug), [](ApplicationContext *ctx) {
        ctx->services->appDb()->openTarget(makeVicinaeBugReportUrl());
        ctx->navigation->showHud(tr("Opened in browser"));
      }));
  helpSection->addAction(new StaticAction(tr("About Vicinae"), ImageURL::builtin(BuiltinIcon::Info01),
                                          [](ApplicationContext *ctx) {
                                            ctx->navigation->closeWindow();
                                            ctx->settings->openTab(QStringLiteral("about"));
                                          }));

  m_footerPanel->setActions(std::move(state));
}

void LauncherWindow::expand() { setCompacted(false); }

void LauncherWindow::setCompacted(bool value) {
  if (m_compacted == value) return;
  m_compacted = value;
  emit compactedChanged();
}

void LauncherWindow::updateWidgetRow() {
  const bool shown = m_atRoot && !m_hasOverlay && m_ctx.navigation->isWindowOpened() &&
                     m_ctx.navigation->searchText().isEmpty() && m_widgets->rowCount() > 0;
  m_widgets->setShown(shown);
  if (!shown) m_ctx.widgets->clearSelection();
}

void LauncherWindow::tryCompaction() {
  updateWidgetRow();
  auto &value = m_ctx.services->config()->value();
  auto &cfg = value.launcherWindow.compactMode;
  bool const showsUpdate = value.updates.showNotice && m_ctx.services->updateService()->available();

  setCompacted(!m_ctx.services->newsService()->hasUnreadNews() && !showsUpdate && cfg.enabled &&
               !m_actionPanel->isOpen() && m_ctx.navigation->searchText().isEmpty() &&
               m_ctx.navigation->viewStackSize() == 1 && !m_toastActive);
}

bool LauncherWindow::isLayerShellActive() const {
#ifdef WAYLAND_LAYER_SHELL
  return Environment::isLayerShellSupported() &&
         m_ctx.services->config()->value().launcherWindow.layerShell.enabled;
#else
  return false;
#endif
}

void LauncherWindow::setExclusiveFocus(bool exclusive) {
  if (!isLayerShellActive()) return;

  const auto &lc = m_ctx.services->config()->value().launcherWindow.layerShell;
  int ki = (exclusive && lc.keyboardInteractivity == "exclusive") ? 1 : 2; // Exclusive : OnDemand
  if (m_lsKeyboardInteractivity != ki) {
    m_lsKeyboardInteractivity = ki;
    emit lsChanged();
  }
}

void LauncherWindow::applyWindowConfig() {
  if (!m_window) return;
  updateLayerShellProps();
}

void LauncherWindow::updateLayerShellProps() {
  if (!isLayerShellActive()) return;

  auto &cfg = m_ctx.services->config()->value();
  const auto &lc = cfg.launcherWindow.layerShell;

  int layer = (lc.layer == "overlay") ? 3 : 2;                                  // LayerOverlay : LayerTop
  int ki = 2;                                                                   // OnDemand
  if (lc.keyboardInteractivity == "exclusive" && !cfg.closeOnFocusLoss) ki = 1; // Exclusive

  bool changed = false;
  if (m_lsLayer != layer) {
    m_lsLayer = layer;
    changed = true;
  }
  if (m_lsKeyboardInteractivity != ki) {
    m_lsKeyboardInteractivity = ki;
    changed = true;
  }
  if (changed) emit lsChanged();
}

NavigationController *LauncherWindow::nav() const { return m_ctx.navigation.get(); }
