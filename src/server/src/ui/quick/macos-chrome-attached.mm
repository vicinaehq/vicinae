#include "ui/quick/macos-chrome-attached.hpp"
#include "ui/windows/launcher-window-platform.hpp"

#include <qevent.h>
#include <qlogging.h>
#include <QPointer>
#include <QQuickItem>
#include <QQuickWindow>
#include <algorithm>

#import <AppKit/AppKit.h>
#import <QuartzCore/QuartzCore.h>
#import <objc/message.h>

namespace {

NSString *const EFFECT_VIEW_IDENTIFIER = @"vicinae-effect";
NSString *const EMPTY_TOOLBAR_IDENTIFIER = @"vicinae-empty-toolbar";

NSView *nsViewFromWinId(WId winId) { return (__bridge NSView *)reinterpret_cast<void *>(winId); }

Class liquidGlassClass() { return NSClassFromString(@"NSGlassEffectView"); }

NSVisualEffectMaterial materialFromString(const QString &name) {
  if (name == "popover") return NSVisualEffectMaterialPopover;
  if (name == "menu") return NSVisualEffectMaterialMenu;
  if (name == "sheet") return NSVisualEffectMaterialSheet;
  if (name == "sidebar") return NSVisualEffectMaterialSidebar;
  if (name == "windowBackground") return NSVisualEffectMaterialWindowBackground;
  if (name == "underWindowBackground") return NSVisualEffectMaterialUnderWindowBackground;
  if (name == "contentBackground") return NSVisualEffectMaterialContentBackground;
  return NSVisualEffectMaterialHUDWindow;
}

NSAppearance *appearanceFromString(const QString &name) {
  if (name == QStringLiteral("dark")) return [NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];
  if (name == QStringLiteral("light")) return [NSAppearance appearanceNamed:NSAppearanceNameAqua];
  return nil;
}

NSView *findEffectView(NSView *root) {
  Class glassCls = liquidGlassClass();
  for (NSView *sub in root.subviews) {
    if (![sub.identifier isEqualToString:EFFECT_VIEW_IDENTIFIER]) continue;
    if ([sub isKindOfClass:[NSVisualEffectView class]]) return sub;
    if (glassCls && [sub isKindOfClass:glassCls]) return sub;
  }
  return nil;
}

CGColorRef cgColorFromQColor(const QColor &c) {
  CGFloat comps[4] = {c.redF(), c.greenF(), c.blueF(), c.alphaF()};
  CGColorSpaceRef space = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
  CGColorRef cg = CGColorCreate(space, comps);
  CGColorSpaceRelease(space);
  return cg;
}

void installEffectView(NSWindow *nswin, bool enabled, bool wantLiquidGlass,
                       NSVisualEffectMaterial fallbackMaterial, const QString &appearance, int cornerRadius,
                       const QColor &borderColor, int borderWidth, bool followsActiveState) {
  NSView *contentView = nswin.contentView;
  if (!contentView) return;

  // The blur must be a sibling of Qt's view, not a child: CALayer paints
  // parent then descendants, so a child blur would hide Qt's rendering.
  NSView *parent = contentView.superview;
  if (!parent) return;

  NSView *existing = findEffectView(parent);

  if (!enabled) {
    [existing removeFromSuperview];
    parent.layer.cornerRadius = 0;
    parent.layer.masksToBounds = NO;
    return;
  }

  Class glassCls = liquidGlassClass();
  bool useGlass = wantLiquidGlass && glassCls != nil;
  if (wantLiquidGlass && !glassCls) {
    static bool warned = false;
    if (!warned) {
      warned = true;
      qWarning() << "macos-chrome: liquidGlass requested but NSGlassEffectView is unavailable "
                    "(requires macOS 26 Tahoe); falling back to NSVisualEffectView";
    }
  }

  bool existingIsGlass = existing && glassCls && [existing isKindOfClass:glassCls];
  if (existing && existingIsGlass != useGlass) {
    [existing removeFromSuperview];
    existing = nil;
  }

  if (!existing) {
    if (useGlass) {
      existing = [[glassCls alloc] initWithFrame:parent.bounds];
    } else {
      NSVisualEffectView *v = [[NSVisualEffectView alloc] initWithFrame:parent.bounds];
      v.blendingMode = NSVisualEffectBlendingModeBehindWindow;
      existing = v;
    }
    existing.identifier = EFFECT_VIEW_IDENTIFIER;
    existing.autoresizingMask = NSViewWidthSizable | NSViewHeightSizable;
    existing.wantsLayer = YES;
    [parent addSubview:existing positioned:NSWindowBelow relativeTo:contentView];
  }

  // The material renders per NSAppearance, which follows the system by default;
  // pin it to the active theme's variant so a light theme never sits on dark glass.
  existing.appearance = appearanceFromString(appearance);

  // Round the parent (NSThemeFrame) so the OS clips content to the rounded
  // corners server-side, for both the glass and visual-effect paths.
  parent.wantsLayer = YES;
  parent.layer.cornerRadius = cornerRadius;
  parent.layer.masksToBounds = cornerRadius > 0;

  if (useGlass) {
    SEL setCR = sel_registerName("setCornerRadius:");
    if ([existing respondsToSelector:setCR]) {
      ((void (*)(id, SEL, double))objc_msgSend)(existing, setCR, (double)cornerRadius);
    }
  } else {
    NSVisualEffectView *v = (NSVisualEffectView *)existing;
    v.material = fallbackMaterial;
    v.state = followsActiveState ? NSVisualEffectStateFollowsWindowActiveState : NSVisualEffectStateActive;
    existing.layer.cornerRadius = cornerRadius;
    existing.layer.masksToBounds = YES;
    existing.layer.borderWidth = borderWidth;
    CGColorRef cg = cgColorFromQColor(borderColor);
    existing.layer.borderColor = cg;
    CGColorRelease(cg);
  }
}

// Radius the OS gives titled windows (larger on Tahoe); read off NSThemeFrame's SPI
// so the effect view's clip matches the native frame shape.
CGFloat nativeTitledCornerRadius(NSWindow *nswin) {
  NSView *frame = nswin.contentView.superview;
  SEL sel = sel_registerName("_cornerRadius");
  if (frame && [frame respondsToSelector:sel]) {
    CGFloat r = ((CGFloat (*)(id, SEL))objc_msgSend)(frame, sel);
    if (r > 0) return r;
  }
  return 10.0;
}

NSScreen *cursorScreen() {
  NSPoint mouse = [NSEvent mouseLocation];
  for (NSScreen *candidate in [NSScreen screens]) {
    if (NSPointInRect(mouse, candidate.frame)) return candidate;
  }
  return [NSScreen mainScreen];
}

} // namespace

MacOSWindowAttached::MacOSWindowAttached(QObject *parent) : QObject(parent) {
  m_window = qobject_cast<QWindow *>(parent);
  if (m_window) {
    trackWindow(m_window);
    return;
  }
  m_item = qobject_cast<QQuickItem *>(parent);
  if (m_item) {
    connect(m_item, &QQuickItem::windowChanged, this, &MacOSWindowAttached::onWindowChanged);
    if (m_item->window()) onWindowChanged(m_item->window());
  }
}

MacOSWindowAttached::~MacOSWindowAttached() { removeTitlebarMonitor(); }

QQmlListProperty<QQuickItem> MacOSWindowAttached::titlebarControls() {
  return {this,
          this,
          [](QQmlListProperty<QQuickItem> *list, QQuickItem *item) {
            auto *self = static_cast<MacOSWindowAttached *>(list->data);
            self->m_titlebarControls.reserve(self->m_titlebarControls.size() + 1);
            self->m_titlebarControls.emplace_back(item);
            self->apply();
          },
          [](QQmlListProperty<QQuickItem> *list) -> qsizetype {
            return static_cast<MacOSWindowAttached *>(list->data)->m_titlebarControls.size();
          },
          [](QQmlListProperty<QQuickItem> *list, qsizetype index) -> QQuickItem * {
            return static_cast<MacOSWindowAttached *>(list->data)->m_titlebarControls[index];
          },
          [](QQmlListProperty<QQuickItem> *list) {
            static_cast<MacOSWindowAttached *>(list->data)->m_titlebarControls.clear();
          }};
}

void MacOSWindowAttached::removeTitlebarMonitor() {
  if (!m_titlebarMonitor) return;
  [NSEvent removeMonitor:CFBridgingRelease(m_titlebarMonitor)];
  m_titlebarMonitor = nullptr;
}

void MacOSWindowAttached::setEnabled(bool value) {
  if (m_enabled == value) return;
  m_enabled = value;
  emit enabledChanged();
  if (m_enabled) {
    apply();
  } else {
    revert();
  }
}

void MacOSWindowAttached::setCornerRadius(int value) {
  if (m_cornerRadius == value) return;
  m_cornerRadius = value;
  emit cornerRadiusChanged();
  apply();
}

void MacOSWindowAttached::setBlurEnabled(bool value) {
  if (m_blurEnabled == value) return;
  m_blurEnabled = value;
  emit blurEnabledChanged();
  apply();
}

void MacOSWindowAttached::setMaterial(const QString &value) {
  if (m_material == value) return;
  m_material = value;
  emit materialChanged();
  apply();
}

void MacOSWindowAttached::setAppearance(const QString &value) {
  if (m_appearance == value) return;
  m_appearance = value;
  emit appearanceChanged();
  apply();
}

void MacOSWindowAttached::setBorderColor(const QColor &value) {
  if (m_borderColor == value) return;
  m_borderColor = value;
  emit borderColorChanged();
  apply();
}

void MacOSWindowAttached::setBorderWidth(int value) {
  if (m_borderWidth == value) return;
  m_borderWidth = value;
  emit borderWidthChanged();
  apply();
}

void MacOSWindowAttached::setTransparentTitlebar(bool value) {
  if (m_transparentTitlebar == value) return;
  m_transparentTitlebar = value;
  emit transparentTitlebarChanged();
  apply();
}

void MacOSWindowAttached::setCompactToolbar(bool value) {
  if (m_compactToolbar == value) return;
  m_compactToolbar = value;
  emit compactToolbarChanged();
  apply();
}

void MacOSWindowAttached::setFollowsWindowActiveState(bool value) {
  if (m_followsWindowActiveState == value) return;
  m_followsWindowActiveState = value;
  emit followsWindowActiveStateChanged();
  apply();
}

void MacOSWindowAttached::trackWindow(QWindow *window) {
  m_window = window;
  if (!m_window) return;
  m_surfaceReady = m_window->handle() != nullptr;
  m_window->installEventFilter(this);
}

void MacOSWindowAttached::onWindowChanged(QQuickWindow *window) {
  if (m_window) {
    m_window->removeEventFilter(this);
    m_window = nullptr;
    m_surfaceReady = false;
    m_snapshot = {};
  }
  if (window) {
    trackWindow(window);
    apply();
  }
}

void MacOSWindowAttached::apply() {
  if (!m_window || !m_enabled) return;
  if (!m_surfaceReady) {
    if (!m_window->handle()) return;
    m_surfaceReady = true;
  }

  NSView *nsview = nsViewFromWinId(m_window->winId());
  if (!nsview) return;
  NSWindow *nswin = nsview.window;
  if (!nswin) return;

  if (!m_snapshot.valid) {
    m_snapshot.valid = true;
    m_snapshot.opaque = nswin.opaque;
    m_snapshot.backgroundColor = (void *)CFBridgingRetain(nswin.backgroundColor);
    m_snapshot.hasShadow = nswin.hasShadow;
    m_snapshot.animationBehavior = (long)nswin.animationBehavior;
    m_snapshot.styleMask = (unsigned long)nswin.styleMask;
    m_snapshot.titleVisibility = (long)nswin.titleVisibility;
    m_snapshot.titlebarAppearsTransparent = nswin.titlebarAppearsTransparent;
    m_snapshot.movable = nswin.movable;
  }

  nswin.opaque = NO;
  nswin.backgroundColor = NSColor.clearColor;
  nswin.hasShadow = YES;
  nswin.animationBehavior = NSWindowAnimationBehaviorNone;

  int cornerRadius = m_cornerRadius;
  if (m_transparentTitlebar) {
    nswin.styleMask |= NSWindowStyleMaskFullSizeContentView;
    nswin.titlebarAppearsTransparent = YES;
    nswin.titleVisibility = NSWindowTitleHidden;
    // Let AppKit position the traffic lights using the selected native toolbar metrics.
    if (!nswin.toolbar) { nswin.toolbar = [[NSToolbar alloc] initWithIdentifier:EMPTY_TOOLBAR_IDENTIFIER]; }
    nswin.toolbarStyle = m_compactToolbar ? NSWindowToolbarStyleUnifiedCompact : NSWindowToolbarStyleUnified;
    nswin.titlebarSeparatorStyle = NSTitlebarSeparatorStyleNone;
    // Qt's WindowMaximizeButtonHint doesn't reach the zoom button, which Cocoa
    // wires to fullscreen; enforce the declared flags here.
    if (!(m_window->flags() & Qt::WindowMaximizeButtonHint)) {
      [nswin standardWindowButton:NSWindowZoomButton].enabled = NO;
      nswin.collectionBehavior |= NSWindowCollectionBehaviorFullScreenNone;
    }
    if (cornerRadius <= 0) cornerRadius = (int)nativeTitledCornerRadius(nswin);

    if (!m_titlebarMonitor && !m_titlebarControls.empty()) {
      QPointer<MacOSWindowAttached> self(this);
      auto handler = ^NSEvent *(NSEvent *event) {
        if (!self || !self->m_window || !self->m_window->handle()) return event;
        NSView *view = nsViewFromWinId(self->m_window->winId());
        if (event.window != view.window) return event;
        const NSPoint point = [view convertPoint:event.locationInWindow fromView:nil];
        const bool overControl = std::ranges::any_of(self->m_titlebarControls, [&](const auto &item) {
          return item && item->isVisible() && item->window() == self->m_window &&
                 item->contains(item->mapFromScene(QPointF(point.x, point.y)));
        });
        // The titlebar swallows context clicks, so QML controls under it never get a context menu.
        const bool contextClick =
            event.type == NSEventTypeRightMouseDown ||
            (event.type == NSEventTypeLeftMouseDown && (event.modifierFlags & NSEventModifierFlagControl));
        if (overControl && contextClick) {
          if (event.type == NSEventTypeRightMouseDown)
            [view rightMouseDown:event];
          else
            [view mouseDown:event];
          return nil;
        }
        // AppKit otherwise treats QML controls under the titlebar as draggable background.
        view.window.movable = self->m_snapshot.movable && !overControl;
        return event;
      };
      m_titlebarMonitor = (void *)CFBridgingRetain([NSEvent
          addLocalMonitorForEventsMatchingMask:NSEventMaskLeftMouseDown | NSEventMaskRightMouseDown |
                                               NSEventMaskMouseMoved
                                       handler:handler]);
    }
  }

  installEffectView(nswin, m_blurEnabled, m_material == QStringLiteral("liquidGlass"),
                    materialFromString(m_material), m_appearance, cornerRadius, m_borderColor, m_borderWidth,
                    m_followsWindowActiveState);
  QMetaObject::invokeMethod(this, &MacOSWindowAttached::updateTitlebarMetrics, Qt::QueuedConnection);
}

void MacOSWindowAttached::updateTitlebarMetrics() {
  if (!m_window || !m_surfaceReady || !m_transparentTitlebar) return;
  NSView *view = nsViewFromWinId(m_window->winId());
  if (!view || !view.window) return;
  QRectF bounds;
  for (auto kind : {NSWindowCloseButton, NSWindowMiniaturizeButton, NSWindowZoomButton}) {
    NSButton *button = [view.window standardWindowButton:kind];
    if (!button || button.hidden) continue;
    const NSRect frame = [button convertRect:button.bounds toView:view];
    const auto top = view.flipped ? NSMinY(frame) : NSHeight(view.bounds) - NSMaxY(frame);
    bounds = bounds.united(QRectF(NSMinX(frame), top, NSWidth(frame), NSHeight(frame)));
  }
  if (bounds == m_titlebarButtonsRect) return;
  m_titlebarButtonsRect = bounds;
  emit titlebarButtonsRectChanged();
}

void MacOSWindowAttached::revert() {
  removeTitlebarMonitor();
  if (!m_window) return;
  NSView *nsview = nsViewFromWinId(m_window->winId());
  if (!nsview) return;
  NSWindow *nswin = nsview.window;
  if (!nswin) return;

  installEffectView(nswin, /*enabled=*/false, /*wantLiquidGlass=*/false, NSVisualEffectMaterialHUDWindow,
                    QString(), 0, QColor(), 0, false);

  if (m_snapshot.valid) {
    nswin.opaque = m_snapshot.opaque;
    nswin.hasShadow = m_snapshot.hasShadow;
    nswin.animationBehavior = (NSWindowAnimationBehavior)m_snapshot.animationBehavior;
    // Only the bit this attached type owns; MacOSPanel manages the rest of the mask.
    nswin.styleMask = (nswin.styleMask & ~NSWindowStyleMaskFullSizeContentView) |
                      (m_snapshot.styleMask & NSWindowStyleMaskFullSizeContentView);
    nswin.titleVisibility = (NSWindowTitleVisibility)m_snapshot.titleVisibility;
    nswin.titlebarAppearsTransparent = m_snapshot.titlebarAppearsTransparent;
    nswin.movable = m_snapshot.movable;
    if ([nswin.toolbar.identifier isEqualToString:EMPTY_TOOLBAR_IDENTIFIER]) nswin.toolbar = nil;
    if (m_snapshot.backgroundColor) {
      NSColor *bg = (NSColor *)CFBridgingRelease(m_snapshot.backgroundColor);
      m_snapshot.backgroundColor = nullptr;
      nswin.backgroundColor = bg;
    }
    m_snapshot = {};
  }
}

bool MacOSWindowAttached::eventFilter(QObject *obj, QEvent *event) {
  if (obj == m_window && (event->type() == QEvent::Show || event->type() == QEvent::Resize ||
                          event->type() == QEvent::WindowStateChange))
    QMetaObject::invokeMethod(this, &MacOSWindowAttached::updateTitlebarMetrics, Qt::QueuedConnection);
  if (obj == m_window && event->type() == QEvent::PlatformSurface) {
    auto *se = static_cast<QPlatformSurfaceEvent *>(event); // NOLINT
    if (se->surfaceEventType() == QPlatformSurfaceEvent::SurfaceCreated) {
      m_surfaceReady = true;
      apply();
      if (m_pendingAnimateIn) {
        m_pendingAnimateIn = false;
        runAnimate(true, m_pendingAnchorX, m_pendingAnchorY);
      }
    } else if (se->surfaceEventType() == QPlatformSurfaceEvent::SurfaceAboutToBeDestroyed) {
      m_surfaceReady = false;
      removeTitlebarMonitor();
    }
  }
  return QObject::eventFilter(obj, event);
}

void MacOSWindowAttached::animateIn(qreal anchorX, qreal anchorY) {
  if (m_surfaceReady && m_window && m_window->handle()) {
    runAnimate(true, anchorX, anchorY);
  } else {
    m_pendingAnimateIn = true;
    m_pendingAnchorX = anchorX;
    m_pendingAnchorY = anchorY;
  }
}

void MacOSWindowAttached::animateOut(qreal anchorX, qreal anchorY) {
  if (m_surfaceReady && m_window && m_window->handle()) runAnimate(false, anchorX, anchorY);
}

void MacOSWindowAttached::runAnimate(bool appearing, qreal anchorX, qreal anchorY) {
  if (!m_window) return;
  NSView *nsview = nsViewFromWinId(m_window->winId());
  if (!nsview) return;
  NSWindow *nswin = nsview.window;
  NSView *content = nswin.contentView;
  NSView *parent = content.superview;
  if (!parent || !parent.layer) return;
  CALayer *layer = parent.layer;

  const CGFloat w = layer.bounds.size.width;
  const CGFloat h = layer.bounds.size.height;
  const CGFloat px = anchorX * w;
  const CGFloat py = anchorY * h;
  auto scaleAboutAnchor = [&](CGFloat s) {
    CATransform3D t = CATransform3DMakeTranslation(px, py, 0);
    t = CATransform3DScale(t, s, s, 1);
    return CATransform3DTranslate(t, -px, -py, 0);
  };

  constexpr CGFloat START_SCALE = 0.95;
  const CGFloat from = appearing ? START_SCALE : 1.0;
  const CGFloat to = appearing ? 1.0 : START_SCALE;
  const CFTimeInterval duration = appearing ? 0.15 : 0.10;

  if (appearing) {
    [CATransaction begin];
    [CATransaction setDisableActions:YES];
    layer.transform = scaleAboutAnchor(START_SCALE);
    [CATransaction commit];
    nswin.alphaValue = 0.0;
  }

  CABasicAnimation *anim = [CABasicAnimation animationWithKeyPath:@"transform"];
  anim.fromValue = [NSValue valueWithCATransform3D:scaleAboutAnchor(from)];
  anim.toValue = [NSValue valueWithCATransform3D:scaleAboutAnchor(to)];
  anim.duration = duration;
  anim.timingFunction = [CAMediaTimingFunction
      functionWithName:appearing ? kCAMediaTimingFunctionEaseOut : kCAMediaTimingFunctionEaseIn];
  layer.transform = scaleAboutAnchor(to);
  [layer addAnimation:anim forKey:@"vicinae-window-transition"];

  [NSAnimationContext runAnimationGroup:^(NSAnimationContext *ctx) {
    ctx.duration = duration;
    nswin.animator.alphaValue = appearing ? 1.0 : 0.0;
  }];
}

MacOSPanelAttached::MacOSPanelAttached(QObject *parent) : QObject(parent) {
  m_window = qobject_cast<QWindow *>(parent);
  if (m_window) {
    trackWindow(m_window);
    return;
  }
  m_item = qobject_cast<QQuickItem *>(parent);
  if (m_item) {
    connect(m_item, &QQuickItem::windowChanged, this, &MacOSPanelAttached::onWindowChanged);
    if (m_item->window()) onWindowChanged(m_item->window());
  }
}

MacOSPanelAttached::~MacOSPanelAttached() { removeResignKeyObserver(); }

void MacOSPanelAttached::setEnabled(bool value) {
  if (m_enabled == value) return;
  m_enabled = value;
  emit enabledChanged();
  if (m_enabled) {
    apply();
  } else {
    revert();
    removeResignKeyObserver();
  }
}

void MacOSPanelAttached::setWindowLevel(int value) {
  if (m_windowLevel == value) return;
  m_windowLevel = value;
  emit windowLevelChanged();
  if (m_enabled) apply();
}

void MacOSPanelAttached::setAttachedToParent(bool value) {
  if (m_attachedToParent == value) return;
  m_attachedToParent = value;
  emit attachedToParentChanged();
  if (m_enabled) apply();
}

void MacOSPanelAttached::trackWindow(QWindow *window) {
  m_window = window;
  if (!m_window) return;
  m_window->installEventFilter(this);
  connect(m_window, &QWindow::transientParentChanged, this, [this] {
    if (m_enabled) apply();
  });
}

void MacOSPanelAttached::onWindowChanged(QQuickWindow *window) {
  if (m_window) {
    revert();
    disconnect(m_window, nullptr, this, nullptr);
    m_window->removeEventFilter(this);
    m_window = nullptr;
    m_surfaceReady = false;
    m_snapshot = {};
    removeResignKeyObserver();
  }
  if (window) {
    trackWindow(window);
    apply();
  }
}

void MacOSPanelAttached::installResignKeyObserver(void *nswinPtr) {
  NSWindow *nswin = (__bridge NSWindow *)nswinPtr;
  if (m_observedNSWindow == nswinPtr && m_resignKeyObserver) return;

  removeResignKeyObserver();

  QPointer<MacOSPanelAttached> weak(this);
  id token = [[NSNotificationCenter defaultCenter] addObserverForName:NSWindowDidResignKeyNotification
                                                               object:nswin
                                                                queue:[NSOperationQueue mainQueue]
                                                           usingBlock:^(NSNotification *) {
                                                             if (weak) emit weak->resignKey();
                                                           }];

  m_resignKeyObserver = (void *)CFBridgingRetain(token);
  m_observedNSWindow = nswinPtr;
}

void MacOSPanelAttached::removeResignKeyObserver() {
  if (!m_resignKeyObserver) return;
  id token = CFBridgingRelease(m_resignKeyObserver);
  [[NSNotificationCenter defaultCenter] removeObserver:token];
  m_resignKeyObserver = nullptr;
  m_observedNSWindow = nullptr;
}

void MacOSPanelAttached::apply() {
  if (!m_window || !m_enabled) return;
  if (!m_surfaceReady) {
    if (!m_window->handle()) return;
    m_surfaceReady = true;
  }

  NSView *nsview = nsViewFromWinId(m_window->winId());
  if (!nsview) return;
  NSWindow *nswin = nsview.window;
  if (!nswin) return;

  const bool acceptsFocus = !(m_window->flags() & Qt::WindowDoesNotAcceptFocus);

  if (!m_snapshot.valid) {
    m_snapshot.valid = true;
    m_snapshot.styleMask = (unsigned long)nswin.styleMask;
    m_snapshot.level = (int)nswin.level;
    m_snapshot.collectionBehavior = (unsigned long)nswin.collectionBehavior;
    m_snapshot.hidesOnDeactivate = nswin.hidesOnDeactivate;
    m_snapshot.movableByWindowBackground = nswin.movableByWindowBackground;
    m_snapshot.isPanel = [nswin isKindOfClass:[NSPanel class]];
    if (m_snapshot.isPanel) {
      NSPanel *panel = (NSPanel *)nswin;
      m_snapshot.floatingPanel = panel.floatingPanel;
      m_snapshot.becomesKeyOnlyIfNeeded = panel.becomesKeyOnlyIfNeeded;
      m_snapshot.worksWhenModal = panel.worksWhenModal;
    }
  }

  NSWindowStyleMask mask = nswin.styleMask;
  if (!(mask & NSWindowStyleMaskNonactivatingPanel)) {
    mask |= NSWindowStyleMaskNonactivatingPanel;
    [nswin setStyleMask:mask];
  }

  // AppKit caches the WindowServer "prevents activation" tag at -[NSWindow init];
  // setStyleMask alone doesn't refresh it. Force-sync via the private SPI.
  SEL preventsSel = NSSelectorFromString(@"_setPreventsActivation:");
  if ([nswin respondsToSelector:preventsSel]) {
    ((void (*)(id, SEL, BOOL))objc_msgSend)(nswin, preventsSel, YES);
  } else {
    qWarning() << "macos-chrome: -[NSWindow _setPreventsActivation:] is unavailable; panel "
                  "will steal focus";
  }

  nswin.collectionBehavior = NSWindowCollectionBehaviorCanJoinAllSpaces |
                             NSWindowCollectionBehaviorFullScreenAuxiliary |
                             NSWindowCollectionBehaviorTransient | NSWindowCollectionBehaviorIgnoresCycle;
  nswin.hidesOnDeactivate = NO;
  nswin.movableByWindowBackground = NO;

  if ([nswin isKindOfClass:[NSPanel class]]) {
    NSPanel *panel = (NSPanel *)nswin;
    panel.floatingPanel = YES;
    panel.becomesKeyOnlyIfNeeded = acceptsFocus ? NO : YES;
    panel.worksWhenModal = YES;
  }

  // Set after floatingPanel, whose setter resets the level to NSFloatingWindowLevel.
  nswin.level = m_windowLevel;

  // Native child panels stay above their owner through raises and window moves,
  // without the input grab of a Qt.Popup window.
  // Adding a native child orders it on screen, even when its QWindow is hidden.
  if (m_attachedToParent && m_window->isVisible() && m_window->transientParent() &&
      m_window->transientParent()->handle()) {
    NSWindow *parent = nsViewFromWinId(m_window->transientParent()->winId()).window;
    if (parent && nswin.parentWindow != parent) {
      [nswin.parentWindow removeChildWindow:nswin];
      [parent addChildWindow:nswin ordered:NSWindowAbove];
      m_ownsParentAttachment = true;
    }
  } else if (m_ownsParentAttachment) {
    [nswin.parentWindow removeChildWindow:nswin];
    m_ownsParentAttachment = false;
  }

  installResignKeyObserver((__bridge void *)nswin);
}

void MacOSPanelAttached::revert() {
  if (!m_window || !m_snapshot.valid) return;
  NSView *nsview = nsViewFromWinId(m_window->winId());
  if (!nsview) return;
  NSWindow *nswin = nsview.window;
  if (!nswin) return;

  if (m_ownsParentAttachment) {
    [nswin.parentWindow removeChildWindow:nswin];
    m_ownsParentAttachment = false;
  }

  [nswin setStyleMask:(NSWindowStyleMask)m_snapshot.styleMask];

  SEL preventsSel = NSSelectorFromString(@"_setPreventsActivation:");
  if ([nswin respondsToSelector:preventsSel]) {
    BOOL prevents = (m_snapshot.styleMask & NSWindowStyleMaskNonactivatingPanel) ? YES : NO;
    ((void (*)(id, SEL, BOOL))objc_msgSend)(nswin, preventsSel, prevents);
  }

  nswin.level = m_snapshot.level;
  nswin.collectionBehavior = (NSWindowCollectionBehavior)m_snapshot.collectionBehavior;
  nswin.hidesOnDeactivate = m_snapshot.hidesOnDeactivate;
  nswin.movableByWindowBackground = m_snapshot.movableByWindowBackground;

  if (m_snapshot.isPanel && [nswin isKindOfClass:[NSPanel class]]) {
    NSPanel *panel = (NSPanel *)nswin;
    panel.floatingPanel = m_snapshot.floatingPanel;
    panel.becomesKeyOnlyIfNeeded = m_snapshot.becomesKeyOnlyIfNeeded;
    panel.worksWhenModal = m_snapshot.worksWhenModal;
  }

  m_snapshot = {};
}

bool MacOSPanelAttached::eventFilter(QObject *obj, QEvent *event) {
  if (obj == m_window && event->type() == QEvent::Show && m_attachedToParent) {
    // Qt reorders native tool windows while showing them, clearing their child attachment.
    QMetaObject::invokeMethod(
        this,
        [this] {
          if (m_window && m_window->isVisible()) apply();
        },
        Qt::QueuedConnection);
  }
  if (obj == m_window && event->type() == QEvent::PlatformSurface) {
    auto *se = static_cast<QPlatformSurfaceEvent *>(event); // NOLINT
    if (se->surfaceEventType() == QPlatformSurfaceEvent::SurfaceCreated) {
      m_surfaceReady = true;
      apply();
    } else if (se->surfaceEventType() == QPlatformSurfaceEvent::SurfaceAboutToBeDestroyed) {
      m_surfaceReady = false;
      removeResignKeyObserver();
    }
  }
  return QObject::eventFilter(obj, event);
}

bool macosLiquidGlassAvailable() { return liquidGlassClass() != nil; }

void macosActivateApp() { [NSApp activateIgnoringOtherApps:YES]; }

bool LauncherWindowPlatform::isPointerPressOn(QQuickItem *item) {
  NSEvent *event = NSApp.currentEvent;
  if (event.type != NSEventTypeLeftMouseDown || !item->window()) return false;
  NSView *view = nsViewFromWinId(item->window()->winId());
  if (!view || event.window != view.window) return false;
  const NSPoint point = [view convertPoint:event.locationInWindow fromView:nil];
  return item->contains(item->mapFromScene(QPointF(point.x, point.y)));
}

void LauncherWindowPlatform::prepareOverlayWindow(QWindow *window) {
  if (!window || !window->handle()) return;
  NSView *view = nsViewFromWinId(window->winId());
  if (!view) return;
  NSWindow *nswin = view.window;
  if (!nswin) return;

  nswin.level = NSStatusWindowLevel;
  nswin.collectionBehavior |=
      NSWindowCollectionBehaviorCanJoinAllSpaces | NSWindowCollectionBehaviorFullScreenAuxiliary;
  nswin.ignoresMouseEvents = YES;
}

void MacOSPanelAttached::placeBottomCenter(qreal bottomMargin) {
  if (!m_window) return;
  NSView *view = nsViewFromWinId(m_window->winId());
  if (!view) return;
  NSWindow *nswin = view.window;
  if (!nswin) return;

  NSScreen *screen = cursorScreen();
  if (!screen) return;

  NSRect const vf = screen.visibleFrame;
  NSSize const size = nswin.frame.size;
  CGFloat const x = vf.origin.x + (vf.size.width - size.width) / 2.0;
  CGFloat const y = vf.origin.y + bottomMargin;
  [nswin setFrameOrigin:NSMakePoint(x, y)];
}
