#import <AppKit/AppKit.h>

#include <QFocusEvent>
#include <QPlatformSurfaceEvent>
#include <QPointer>
#include <QQuickWindow>
#include <array>
#include "common/enumerate.hpp"
#include "ui/quick/macos-notes-toolbar.hpp"

namespace {
NSString *const TOOLBAR_IDENTIFIER = @"vicinae-notes-toolbar";
NSString *const MODES_IDENTIFIER = @"vicinae-notes-view-modes";
NSString *const FIND_IDENTIFIER = @"vicinae-notes-find";
NSString *const CREATE_IDENTIFIER = @"vicinae-notes-create";
NSString *const ACTIONS_IDENTIFIER = @"vicinae-notes-actions";
} // namespace

@interface ViciNotesToolbarModes : NSSegmentedControl {
@public
  QPointer<MacOSNotesToolbar> owner;
}
@end

@implementation ViciNotesToolbarModes
- (void)changeMode:(id)sender {
  if (owner) emit owner->viewModeRequested(static_cast<int>(self.selectedSegment));
}
- (void)keyDown:(NSEvent *)event {
  if (event.keyCode == 48 && owner) {
    owner->advanceFocus(0, (event.modifierFlags & NSEventModifierFlagShift) != 0);
  } else {
    [super keyDown:event];
  }
}
@end

@interface ViciNotesToolbarButton : NSButton {
@public
  QPointer<MacOSNotesToolbar> owner;
}
@property int focusIndex;
@end

@implementation ViciNotesToolbarButton
- (void)activate:(id)sender {
  if (!owner || !owner->window()) return;
  auto *content = (__bridge NSView *)reinterpret_cast<void *>(owner->window()->winId());
  [self.window makeFirstResponder:content];
  switch (self.focusIndex) {
  case 1:
    emit owner->findRequested();
    break;
  case 2:
    emit owner->createRequested();
    break;
  case 3:
    emit owner->actionsRequested();
    break;
  default:
    break;
  }
}
- (void)keyDown:(NSEvent *)event {
  if (event.keyCode == 48 && owner) {
    owner->advanceFocus(self.focusIndex, (event.modifierFlags & NSEventModifierFlagShift) != 0);
  } else {
    [super keyDown:event];
  }
}
@end

@interface ViciNotesToolbarDelegate : NSObject <NSToolbarDelegate>
@property(strong) NSToolbarItemGroup *modes;
@property(copy) NSArray<NSToolbarItem *> *actions;
@end

@implementation ViciNotesToolbarDelegate
- (NSArray<NSToolbarItemIdentifier> *)toolbarDefaultItemIdentifiers:(NSToolbar *)toolbar {
  return @[
    NSToolbarFlexibleSpaceItemIdentifier, MODES_IDENTIFIER, NSToolbarSpaceItemIdentifier, FIND_IDENTIFIER,
    CREATE_IDENTIFIER, ACTIONS_IDENTIFIER
  ];
}
- (NSArray<NSToolbarItemIdentifier> *)toolbarAllowedItemIdentifiers:(NSToolbar *)toolbar {
  return [self toolbarDefaultItemIdentifiers:toolbar];
}
- (NSToolbarItem *)toolbar:(NSToolbar *)toolbar
        itemForItemIdentifier:(NSToolbarItemIdentifier)identifier
    willBeInsertedIntoToolbar:(BOOL)inserted {
  if ([identifier isEqualToString:MODES_IDENTIFIER]) return self.modes;
  for (NSToolbarItem *item in self.actions) {
    if ([identifier isEqualToString:item.itemIdentifier]) return item;
  }
  return nil;
}
@end

struct MacOSNotesToolbar::Native {
  ViciNotesToolbarModes *modes = nil;
  ViciNotesToolbarButton *findButton = nil;
  ViciNotesToolbarButton *createButton = nil;
  ViciNotesToolbarButton *actionsButton = nil;
  ViciNotesToolbarDelegate *delegate = nil;
  NSToolbar *toolbar = nil;
  NSToolbar *previousToolbar = nil;
  NSAppearance *previousAppearance = nil;
  __weak NSWindow *nativeWindow = nil;
  QPointer<QQuickWindow> window;
  QMetaObject::Connection animationConnection;
};

namespace {
ViciNotesToolbarModes *makeModes(MacOSNotesToolbar *owner, const std::array<QString, 3> &labels) {
  auto *control = [[ViciNotesToolbarModes alloc] initWithFrame:NSZeroRect];
  control->owner = owner;
  const auto symbols = std::to_array<NSString *>({@"pencil", @"rectangle.split.2x1", @"eye"});
  control.segmentCount = symbols.size();
  control.segmentStyle = NSSegmentStyleAutomatic;
  control.trackingMode = NSSegmentSwitchTrackingSelectOne;
  control.controlSize = NSControlSizeLarge;
  control.target = control;
  control.action = @selector(changeMode:);
  for (auto [index, symbol] : vicinae::enumerate(symbols)) {
    const auto segment = static_cast<NSInteger>(index);
    [control setImage:[NSImage imageWithSystemSymbolName:symbol
                                accessibilityDescription:labels[index].toNSString()]
           forSegment:segment];
    [control setToolTip:labels[index].toNSString() forSegment:segment];
    [control setWidth:32 forSegment:segment];
  }
  [control sizeToFit];
  return control;
}

ViciNotesToolbarButton *makeButton(MacOSNotesToolbar *owner, NSString *symbol, const QString &label,
                                   int focusIndex) {
  auto *button = [[ViciNotesToolbarButton alloc] initWithFrame:NSMakeRect(0, 0, 32, 32)];
  button->owner = owner;
  button.focusIndex = focusIndex;
  button.title = @"";
  button.image = [NSImage imageWithSystemSymbolName:symbol accessibilityDescription:label.toNSString()];
  button.imagePosition = NSImageOnly;
  button.toolTip = label.toNSString();
  button.accessibilityLabel = label.toNSString();
  button.bezelStyle = NSBezelStyleToolbar;
  button.controlSize = NSControlSizeLarge;
  button.target = button;
  button.action = @selector(activate:);
  return button;
}

NSToolbarItem *makeActionItem(NSString *identifier, NSButton *button) {
  auto *item = [[NSToolbarItem alloc] initWithItemIdentifier:identifier];
  item.label = button.toolTip;
  item.autovalidates = NO;
  item.bordered = YES;
  item.view = button;
  return item;
}

NSToolbarItemGroup *makeGroup(NSString *identifier, const QString &label, NSView *view) {
  auto *group = [[NSToolbarItemGroup alloc] initWithItemIdentifier:identifier];
  group.label = label.toNSString();
  group.autovalidates = NO;
  group.bordered = YES;
  group.view = view;
  return group;
}
} // namespace

MacOSNotesToolbar::MacOSNotesToolbar(QQuickItem *parent)
    : QQuickItem(parent), m_native(std::make_unique<Native>()) {
  setImplicitSize(248, 32);
  setActiveFocusOnTab(true);
  connect(this, &QQuickItem::windowChanged, this, &MacOSNotesToolbar::trackWindow);
  connect(this, &QQuickItem::visibleChanged, this, &MacOSNotesToolbar::synchronize);
  connect(this, &QQuickItem::enabledChanged, this, &MacOSNotesToolbar::synchronize);
  if (window()) trackWindow(window());
}

MacOSNotesToolbar::~MacOSNotesToolbar() { detach(); }

void MacOSNotesToolbar::setDark(bool value) {
  if (m_dark == value) return;
  m_dark = value;
  emit darkChanged();
  synchronize();
}

void MacOSNotesToolbar::setViewMode(int value) {
  if (m_viewMode == value) return;
  m_viewMode = value;
  emit viewModeChanged();
  synchronize();
}

void MacOSNotesToolbar::setActionsEnabled(bool value) {
  if (m_actionsEnabled == value) return;
  m_actionsEnabled = value;
  emit actionsEnabledChanged();
  synchronize();
}

void MacOSNotesToolbar::detach() {
  if (m_native->modes) m_native->modes->owner = nullptr;
  for (auto *button : {m_native->findButton, m_native->createButton, m_native->actionsButton}) {
    if (button) button->owner = nullptr;
  }
  if (m_native->toolbar && m_native->nativeWindow.toolbar == m_native->toolbar) {
    m_native->nativeWindow.toolbar = m_native->previousToolbar;
    m_native->nativeWindow.appearance = m_native->previousAppearance;
  }
  m_native->toolbar.delegate = nil;
  m_native->modes = nil;
  m_native->findButton = nil;
  m_native->createButton = nil;
  m_native->actionsButton = nil;
  m_native->delegate = nil;
  m_native->toolbar = nil;
  m_native->previousToolbar = nil;
  m_native->previousAppearance = nil;
  m_native->nativeWindow = nil;
}

void MacOSNotesToolbar::trackWindow(QQuickWindow *window) {
  disconnect(m_native->animationConnection);
  if (m_native->window) m_native->window->removeEventFilter(this);
  detach();
  m_native->window = window;
  if (!window) return;
  window->installEventFilter(this);
  m_native->animationConnection =
      connect(window, &QQuickWindow::afterAnimating, this, &MacOSNotesToolbar::updateMetrics);
  polish();
}

void MacOSNotesToolbar::synchronize() {
  if (!isComponentComplete() || !window() || !window()->handle()) return;
  auto *content = (__bridge NSView *)reinterpret_cast<void *>(window()->winId());
  if (!content.window) return;

  if (!m_native->toolbar) {
    m_native->modes = makeModes(this, {tr("Edit note"), tr("Side by side"), tr("Preview note")});
    m_native->findButton = makeButton(this, @"magnifyingglass", tr("Find in Note"), 1);
    m_native->createButton = makeButton(this, @"plus", tr("Create Note"), 2);
    m_native->actionsButton = makeButton(this, @"ellipsis", tr("Note Actions"), 3);
    auto *delegate = [[ViciNotesToolbarDelegate alloc] init];
    delegate.modes = makeGroup(MODES_IDENTIFIER, tr("View Mode"), m_native->modes);
    delegate.actions = @[
      makeActionItem(FIND_IDENTIFIER, m_native->findButton),
      makeActionItem(CREATE_IDENTIFIER, m_native->createButton),
      makeActionItem(ACTIONS_IDENTIFIER, m_native->actionsButton)
    ];
    auto *toolbar = [[NSToolbar alloc] initWithIdentifier:TOOLBAR_IDENTIFIER];
    toolbar.delegate = delegate;
    toolbar.displayMode = NSToolbarDisplayModeIconOnly;
    toolbar.allowsUserCustomization = NO;
    toolbar.autosavesConfiguration = NO;
    m_native->delegate = delegate;
    m_native->toolbar = toolbar;
    m_native->nativeWindow = content.window;
    m_native->previousToolbar = content.window.toolbar;
    m_native->previousAppearance = content.window.appearance;
    content.window.toolbar = toolbar;
  }

  m_native->toolbar.visible = isVisible();
  m_native->nativeWindow.appearance =
      [NSAppearance appearanceNamed:m_dark ? NSAppearanceNameDarkAqua : NSAppearanceNameAqua];
  m_native->modes.enabled = isEnabled() && m_actionsEnabled;
  m_native->modes.selectedSegment = m_viewMode;
  m_native->findButton.enabled = isEnabled();
  m_native->createButton.enabled = isEnabled();
  m_native->actionsButton.enabled = isEnabled() && m_actionsEnabled;
}

void MacOSNotesToolbar::updateMetrics() {
  if (!m_native->modes.window || !m_native->actionsButton.window || !window() || !window()->handle()) return;
  auto *content = (__bridge NSView *)reinterpret_cast<void *>(window()->winId());
  const NSRect modes = [m_native->modes convertRect:m_native->modes.bounds toView:content];
  const NSRect actions = [m_native->actionsButton convertRect:m_native->actionsButton.bounds toView:content];
  const NSRect bounds = NSUnionRect(modes, actions);
  // Reserve the laid-out native controls, including room for the title beside them.
  setImplicitSize(NSWidth(bounds) + 8, NSHeight(bounds));
}

void MacOSNotesToolbar::componentComplete() {
  QQuickItem::componentComplete();
  polish();
}

void MacOSNotesToolbar::updatePolish() { synchronize(); }

void MacOSNotesToolbar::focusInEvent(QFocusEvent *event) {
  QQuickItem::focusInEvent(event);
  synchronize();
  advanceFocus(event->reason() == Qt::BacktabFocusReason ? 4 : -1, event->reason() == Qt::BacktabFocusReason);
}

void MacOSNotesToolbar::advanceFocus(int index, bool backwards) {
  if (!m_native->toolbar || !window() || !window()->handle()) return;
  const auto controls = std::to_array<NSControl *>(
      {m_native->modes, m_native->findButton, m_native->createButton, m_native->actionsButton});
  const int step = backwards ? -1 : 1;
  for (int next = index + step; next >= 0 && next < static_cast<int>(controls.size()); next += step) {
    if (controls[next].enabled) {
      [m_native->nativeWindow makeFirstResponder:controls[next]];
      return;
    }
  }
  auto *content = (__bridge NSView *)reinterpret_cast<void *>(window()->winId());
  [m_native->nativeWindow makeFirstResponder:content];
  if (auto *next = nextItemInFocusChain(!backwards); next && next != this)
    next->forceActiveFocus(backwards ? Qt::BacktabFocusReason : Qt::TabFocusReason);
}

bool MacOSNotesToolbar::eventFilter(QObject *object, QEvent *event) {
  if (object == m_native->window && event->type() == QEvent::PlatformSurface) {
    auto *surface = dynamic_cast<QPlatformSurfaceEvent *>(event);
    if (surface && surface->surfaceEventType() == QPlatformSurfaceEvent::SurfaceAboutToBeDestroyed)
      detach();
    else
      polish();
  }
  return QQuickItem::eventFilter(object, event);
}
