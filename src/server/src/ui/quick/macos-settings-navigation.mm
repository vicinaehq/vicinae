#import <AppKit/AppKit.h>

#include <QFocusEvent>
#include <QPlatformSurfaceEvent>
#include <QPointer>
#include <QQuickWindow>
#include <algorithm>
#include <cmath>
#include "ui/quick/macos-settings-navigation.hpp"

namespace {
NSString *const TOOLBAR_IDENTIFIER = @"vicinae-settings-toolbar";
NSString *const SPACER_IDENTIFIER = @"vicinae-settings-sidebar-space";
NSString *const NAVIGATION_IDENTIFIER = @"vicinae-settings-navigation";
} // namespace

@interface ViciSettingsNavigationControl : NSSegmentedControl {
@public
  QPointer<MacOSSettingsNavigation> owner;
}
@end

@implementation ViciSettingsNavigationControl
- (void)navigate:(id)sender {
  if (!owner) return;
  if (self.selectedSegment == 0 && owner->canGoBack())
    emit owner->backRequested();
  else if (self.selectedSegment == 1 && owner->canGoForward())
    emit owner->forwardRequested();
}
- (void)keyDown:(NSEvent *)event {
  if (event.keyCode == 48 && owner) {
    owner->advanceFocus((event.modifierFlags & NSEventModifierFlagShift) != 0);
  } else {
    [super keyDown:event];
  }
}
@end

@interface ViciSettingsToolbarDelegate : NSObject <NSToolbarDelegate>
@property(strong) NSToolbarItem *spacer;
@property(strong) NSToolbarItemGroup *navigation;
@end

@implementation ViciSettingsToolbarDelegate
- (NSArray<NSToolbarItemIdentifier> *)toolbarDefaultItemIdentifiers:(NSToolbar *)toolbar {
  return @[ SPACER_IDENTIFIER, NAVIGATION_IDENTIFIER, NSToolbarFlexibleSpaceItemIdentifier ];
}
- (NSArray<NSToolbarItemIdentifier> *)toolbarAllowedItemIdentifiers:(NSToolbar *)toolbar {
  return [self toolbarDefaultItemIdentifiers:toolbar];
}
- (NSToolbarItem *)toolbar:(NSToolbar *)toolbar
        itemForItemIdentifier:(NSToolbarItemIdentifier)identifier
    willBeInsertedIntoToolbar:(BOOL)inserted {
  if ([identifier isEqualToString:SPACER_IDENTIFIER]) return self.spacer;
  if ([identifier isEqualToString:NAVIGATION_IDENTIFIER]) return self.navigation;
  return nil;
}
@end

struct MacOSSettingsNavigation::Native {
  ViciSettingsNavigationControl *control = nil;
  ViciSettingsToolbarDelegate *delegate = nil;
  NSToolbar *toolbar = nil;
  NSToolbar *previousToolbar = nil;
  NSAppearance *previousAppearance = nil;
  NSLayoutConstraint *spacerWidth = nil;
  __weak NSWindow *nativeWindow = nil;
  QPointer<QQuickWindow> window;
  QMetaObject::Connection animationConnection;
};

MacOSSettingsNavigation::MacOSSettingsNavigation(QQuickItem *parent)
    : QQuickItem(parent), m_native(std::make_unique<Native>()) {
  setImplicitSize(72, 32);
  connect(this, &QQuickItem::windowChanged, this, &MacOSSettingsNavigation::trackWindow);
  connect(this, &QQuickItem::enabledChanged, this, &MacOSSettingsNavigation::synchronize);
  connect(this, &QQuickItem::visibleChanged, this, &MacOSSettingsNavigation::synchronize);
  if (window()) trackWindow(window());
}

MacOSSettingsNavigation::~MacOSSettingsNavigation() { detach(); }

void MacOSSettingsNavigation::setCanGoBack(bool value) {
  if (m_canGoBack == value) return;
  m_canGoBack = value;
  emit canGoBackChanged();
  synchronize();
}

void MacOSSettingsNavigation::setCanGoForward(bool value) {
  if (m_canGoForward == value) return;
  m_canGoForward = value;
  emit canGoForwardChanged();
  synchronize();
}

void MacOSSettingsNavigation::setDark(bool value) {
  if (m_dark == value) return;
  m_dark = value;
  emit darkChanged();
  synchronize();
}

void MacOSSettingsNavigation::detach() {
  if (m_native->control) m_native->control->owner = nullptr;
  if (m_native->toolbar && m_native->nativeWindow.toolbar == m_native->toolbar) {
    m_native->nativeWindow.toolbar = m_native->previousToolbar;
    m_native->nativeWindow.appearance = m_native->previousAppearance;
  }
  m_native->toolbar.delegate = nil;
  m_native->control = nil;
  m_native->delegate = nil;
  m_native->toolbar = nil;
  m_native->previousToolbar = nil;
  m_native->previousAppearance = nil;
  m_native->spacerWidth = nil;
  m_native->nativeWindow = nil;
}

void MacOSSettingsNavigation::trackWindow(QQuickWindow *window) {
  disconnect(m_native->animationConnection);
  if (m_native->window) m_native->window->removeEventFilter(this);
  detach();
  m_native->window = window;
  if (!window) return;
  window->installEventFilter(this);
  m_native->animationConnection =
      connect(window, &QQuickWindow::afterAnimating, this, &MacOSSettingsNavigation::alignWithContent);
  polish();
}

void MacOSSettingsNavigation::synchronize() {
  if (!isComponentComplete() || !window() || !window()->handle()) return;
  auto *content = (__bridge NSView *)reinterpret_cast<void *>(window()->winId());
  if (!content.window) return;

  if (!m_native->toolbar) {
    auto *control = [[ViciSettingsNavigationControl alloc] initWithFrame:NSZeroRect];
    control->owner = this;
    control.segmentCount = 2;
    control.segmentStyle = NSSegmentStyleAutomatic;
    control.trackingMode = NSSegmentSwitchTrackingMomentary;
    control.controlSize = NSControlSizeLarge;
    control.target = control;
    control.action = @selector(navigate:);
    [control setImage:[NSImage imageWithSystemSymbolName:@"chevron.left"
                                accessibilityDescription:tr("Back").toNSString()]
           forSegment:0];
    [control setImage:[NSImage imageWithSystemSymbolName:@"chevron.right"
                                accessibilityDescription:tr("Forward").toNSString()]
           forSegment:1];
    [control setToolTip:tr("Back").toNSString() forSegment:0];
    [control setToolTip:tr("Forward").toNSString() forSegment:1];
    [control setWidth:32 forSegment:0];
    [control setWidth:32 forSegment:1];
    [control sizeToFit];
    setImplicitSize(NSWidth(control.frame), NSHeight(control.frame));

    auto *delegate = [[ViciSettingsToolbarDelegate alloc] init];
    delegate.navigation = [[NSToolbarItemGroup alloc] initWithItemIdentifier:NAVIGATION_IDENTIFIER];
    delegate.navigation.label = tr("Navigation").toNSString();
    delegate.navigation.autovalidates = NO;
    delegate.navigation.bordered = YES;
    delegate.navigation.view = control;

    auto *spacer = [[NSView alloc] initWithFrame:NSZeroRect];
    spacer.translatesAutoresizingMaskIntoConstraints = NO;
    m_native->spacerWidth = [spacer.widthAnchor constraintEqualToConstant:120];
    [NSLayoutConstraint
        activateConstraints:@[ m_native->spacerWidth, [spacer.heightAnchor constraintEqualToConstant:1] ]];
    delegate.spacer = [[NSToolbarItem alloc] initWithItemIdentifier:SPACER_IDENTIFIER];
    delegate.spacer.bordered = NO;
    delegate.spacer.view = spacer;

    auto *toolbar = [[NSToolbar alloc] initWithIdentifier:TOOLBAR_IDENTIFIER];
    toolbar.delegate = delegate;
    toolbar.displayMode = NSToolbarDisplayModeIconOnly;
    toolbar.allowsUserCustomization = NO;
    toolbar.autosavesConfiguration = NO;

    m_native->control = control;
    m_native->delegate = delegate;
    m_native->toolbar = toolbar;
    m_native->nativeWindow = content.window;
    m_native->previousToolbar = content.window.toolbar;
    m_native->previousAppearance = content.window.appearance;
    content.window.toolbar = toolbar;
  }

  const bool backEnabled = isEnabled() && m_canGoBack;
  const bool forwardEnabled = isEnabled() && m_canGoForward;
  m_native->control.enabled = backEnabled || forwardEnabled;
  [m_native->control setEnabled:backEnabled forSegment:0];
  [m_native->control setEnabled:forwardEnabled forSegment:1];
  m_native->toolbar.visible = isVisible();
  m_native->nativeWindow.appearance =
      [NSAppearance appearanceNamed:m_dark ? NSAppearanceNameDarkAqua : NSAppearanceNameAqua];
  setActiveFocusOnTab(backEnabled || forwardEnabled);
}

void MacOSSettingsNavigation::alignWithContent() {
  auto *control = m_native->control;
  if (!control.window || !window() || !window()->handle()) return;
  auto *content = (__bridge NSView *)reinterpret_cast<void *>(window()->winId());
  const NSRect frame = [control convertRect:control.bounds toView:content];
  setImplicitSize(NSWidth(frame), NSHeight(frame));
  const qreal delta = mapToScene(QPointF()).x() - NSMinX(frame);
  const qreal width = std::max(0.0, m_native->spacerWidth.constant + delta);
  if (std::abs(width - m_native->spacerWidth.constant) < 0.5) return;
  // The QML header reserves the item's width; the native spacer tracks its position.
  m_native->spacerWidth.constant = width;
  window()->update();
}

void MacOSSettingsNavigation::componentComplete() {
  QQuickItem::componentComplete();
  polish();
}

void MacOSSettingsNavigation::updatePolish() { synchronize(); }

void MacOSSettingsNavigation::focusInEvent(QFocusEvent *event) {
  QQuickItem::focusInEvent(event);
  synchronize();
  if (m_native->control.enabled) [m_native->control.window makeFirstResponder:m_native->control];
}

void MacOSSettingsNavigation::advanceFocus(bool backwards) {
  if (!window() || !window()->handle()) return;
  auto *content = (__bridge NSView *)reinterpret_cast<void *>(window()->winId());
  [content.window makeFirstResponder:content];
  if (auto *next = nextItemInFocusChain(!backwards); next && next != this)
    next->forceActiveFocus(backwards ? Qt::BacktabFocusReason : Qt::TabFocusReason);
}

bool MacOSSettingsNavigation::eventFilter(QObject *object, QEvent *event) {
  if (object == m_native->window && event->type() == QEvent::PlatformSurface) {
    auto *surface = dynamic_cast<QPlatformSurfaceEvent *>(event);
    if (surface && surface->surfaceEventType() == QPlatformSurfaceEvent::SurfaceAboutToBeDestroyed)
      detach();
    else
      polish();
  }
  return QQuickItem::eventFilter(object, event);
}
