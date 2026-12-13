#import <AppKit/AppKit.h>

#include <QFocusEvent>
#include <QPlatformSurfaceEvent>
#include <QPointer>
#include <QQuickWindow>
#include <array>
#include "ui/quick/macos-chat-toolbar.hpp"

namespace {
NSString *const TOOLBAR_IDENTIFIER = @"vicinae-chat-toolbar";
NSString *const SIDEBAR_IDENTIFIER = @"vicinae-chat-sidebar";
NSString *const SEARCH_IDENTIFIER = @"vicinae-chat-search";
NSString *const CREATE_IDENTIFIER = @"vicinae-chat-create";
NSString *const FIND_IDENTIFIER = @"vicinae-chat-find";
NSString *const ACTIONS_IDENTIFIER = @"vicinae-chat-actions";
} // namespace

@interface ViciChatToolbarButton : NSButton {
@public
  QPointer<MacOSChatToolbar> owner;
}
@property int focusIndex;
@end

@implementation ViciChatToolbarButton
- (void)activate:(id)sender {
  if (!owner || !owner->window()) return;
  auto *content = (__bridge NSView *)reinterpret_cast<void *>(owner->window()->winId());
  [self.window makeFirstResponder:content];
  switch (self.focusIndex) {
  case 0:
    emit owner->toggleSidebarRequested();
    break;
  case 1:
    emit owner->searchRequested();
    break;
  case 2:
    emit owner->createRequested();
    break;
  case 3:
    emit owner->findRequested();
    break;
  case 4:
    emit owner->actionsRequested();
    break;
  default:
    break;
  }
}
- (void)keyDown:(NSEvent *)event {
  if (event.keyCode == 48 && owner) {
    owner->advanceFocus(self.focusIndex, (event.modifierFlags & NSEventModifierFlagShift) != 0);
  } else if (owner && owner->window() &&
             (event.modifierFlags & (NSEventModifierFlagCommand | NSEventModifierFlagControl))) {
    auto *content = (__bridge NSView *)reinterpret_cast<void *>(owner->window()->winId());
    [self.window makeFirstResponder:content];
    [content keyDown:event];
  } else {
    [super keyDown:event];
  }
}
@end

@interface ViciChatToolbarDelegate : NSObject <NSToolbarDelegate>
@property(copy) NSArray<NSToolbarItem *> *controls;
@end

@implementation ViciChatToolbarDelegate
- (NSArray<NSToolbarItemIdentifier> *)toolbarDefaultItemIdentifiers:(NSToolbar *)toolbar {
  return @[
    SIDEBAR_IDENTIFIER, SEARCH_IDENTIFIER, NSToolbarFlexibleSpaceItemIdentifier, CREATE_IDENTIFIER,
    FIND_IDENTIFIER, ACTIONS_IDENTIFIER
  ];
}
- (NSArray<NSToolbarItemIdentifier> *)toolbarAllowedItemIdentifiers:(NSToolbar *)toolbar {
  return [self toolbarDefaultItemIdentifiers:toolbar];
}
- (NSToolbarItem *)toolbar:(NSToolbar *)toolbar
        itemForItemIdentifier:(NSToolbarItemIdentifier)identifier
    willBeInsertedIntoToolbar:(BOOL)inserted {
  for (NSToolbarItem *item in self.controls) {
    if ([identifier isEqualToString:item.itemIdentifier]) return item;
  }
  return nil;
}
@end

struct MacOSChatToolbar::Native {
  ViciChatToolbarButton *sidebarButton = nil;
  ViciChatToolbarButton *searchButton = nil;
  ViciChatToolbarButton *createButton = nil;
  ViciChatToolbarButton *findButton = nil;
  ViciChatToolbarButton *actionsButton = nil;
  ViciChatToolbarDelegate *delegate = nil;
  NSToolbar *toolbar = nil;
  NSToolbar *previousToolbar = nil;
  NSAppearance *previousAppearance = nil;
  __weak NSWindow *nativeWindow = nil;
  QPointer<QQuickWindow> window;
  QMetaObject::Connection animationConnection;
};

namespace {
ViciChatToolbarButton *makeButton(MacOSChatToolbar *owner, NSString *symbol, const QString &label,
                                  int focusIndex) {
  auto *button = [[ViciChatToolbarButton alloc] initWithFrame:NSMakeRect(0, 0, 32, 32)];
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

NSToolbarItem *makeItem(NSString *identifier, NSButton *button) {
  auto *item = [[NSToolbarItem alloc] initWithItemIdentifier:identifier];
  item.label = button.toolTip;
  item.autovalidates = NO;
  item.bordered = YES;
  item.view = button;
  return item;
}
} // namespace

MacOSChatToolbar::MacOSChatToolbar(QQuickItem *parent)
    : QQuickItem(parent), m_native(std::make_unique<Native>()), m_searchAnchor(new QQuickItem(this)),
      m_actionsAnchor(new QQuickItem(this)) {
  setActiveFocusOnTab(true);
  connect(this, &QQuickItem::windowChanged, this, &MacOSChatToolbar::trackWindow);
  connect(this, &QQuickItem::visibleChanged, this, &MacOSChatToolbar::synchronize);
  connect(this, &QQuickItem::enabledChanged, this, &MacOSChatToolbar::synchronize);
  if (window()) trackWindow(window());
}

MacOSChatToolbar::~MacOSChatToolbar() { detach(); }

void MacOSChatToolbar::setDark(bool value) {
  if (m_dark == value) return;
  m_dark = value;
  emit darkChanged();
  synchronize();
}

void MacOSChatToolbar::setSidebarVisible(bool value) {
  if (m_sidebarVisible == value) return;
  m_sidebarVisible = value;
  emit sidebarVisibleChanged();
  synchronize();
}

void MacOSChatToolbar::setConversationEnabled(bool value) {
  if (m_conversationEnabled == value) return;
  m_conversationEnabled = value;
  emit conversationEnabledChanged();
  synchronize();
}

void MacOSChatToolbar::detach() {
  for (auto *button : {m_native->sidebarButton, m_native->searchButton, m_native->createButton,
                       m_native->findButton, m_native->actionsButton}) {
    if (button) button->owner = nullptr;
  }
  if (m_native->toolbar && m_native->nativeWindow.toolbar == m_native->toolbar) {
    m_native->nativeWindow.toolbar = m_native->previousToolbar;
    m_native->nativeWindow.appearance = m_native->previousAppearance;
  }
  m_native->toolbar.delegate = nil;
  m_native->sidebarButton = nil;
  m_native->searchButton = nil;
  m_native->createButton = nil;
  m_native->findButton = nil;
  m_native->actionsButton = nil;
  m_native->delegate = nil;
  m_native->toolbar = nil;
  m_native->previousToolbar = nil;
  m_native->previousAppearance = nil;
  m_native->nativeWindow = nil;
}

void MacOSChatToolbar::trackWindow(QQuickWindow *window) {
  disconnect(m_native->animationConnection);
  if (m_native->window) m_native->window->removeEventFilter(this);
  detach();
  m_native->window = window;
  if (!window) return;
  window->installEventFilter(this);
  m_native->animationConnection =
      connect(window, &QQuickWindow::afterAnimating, this, &MacOSChatToolbar::updateMetrics);
  polish();
}

void MacOSChatToolbar::synchronize() {
  if (!isComponentComplete() || !window() || !window()->handle()) return;
  auto *content = (__bridge NSView *)reinterpret_cast<void *>(window()->winId());
  if (!content.window) return;

  if (!m_native->toolbar) {
    m_native->sidebarButton = makeButton(this, @"sidebar.left", tr("Hide sidebar"), 0);
    m_native->searchButton = makeButton(this, @"magnifyingglass", tr("Search conversations"), 1);
    m_native->createButton = makeButton(this, @"square.and.pencil", tr("New chat"), 2);
    m_native->findButton = makeButton(this, @"doc.text.magnifyingglass", tr("Find in conversation"), 3);
    m_native->actionsButton = makeButton(this, @"ellipsis", tr("Conversation actions"), 4);

    auto *delegate = [[ViciChatToolbarDelegate alloc] init];
    delegate.controls = @[
      makeItem(SIDEBAR_IDENTIFIER, m_native->sidebarButton),
      makeItem(SEARCH_IDENTIFIER, m_native->searchButton),
      makeItem(CREATE_IDENTIFIER, m_native->createButton), makeItem(FIND_IDENTIFIER, m_native->findButton),
      makeItem(ACTIONS_IDENTIFIER, m_native->actionsButton)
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
  const auto sidebarLabel = m_sidebarVisible ? tr("Hide sidebar") : tr("Show sidebar");
  m_native->sidebarButton.toolTip = sidebarLabel.toNSString();
  m_native->sidebarButton.accessibilityLabel = sidebarLabel.toNSString();
  m_native->delegate.controls[0].label = sidebarLabel.toNSString();
  m_native->sidebarButton.enabled = isEnabled();
  m_native->searchButton.enabled = isEnabled();
  m_native->createButton.enabled = isEnabled();
  m_native->findButton.enabled = isEnabled() && m_conversationEnabled;
  m_native->actionsButton.enabled = isEnabled() && m_conversationEnabled;
  QMetaObject::invokeMethod(this, &MacOSChatToolbar::updateMetrics, Qt::QueuedConnection);
}

void MacOSChatToolbar::updateMetrics() {
  if (!m_native->sidebarButton.window || !m_native->actionsButton.window || !window() || !window()->handle())
    return;
  auto *content = (__bridge NSView *)reinterpret_cast<void *>(window()->winId());
  const auto frame = [content](NSView *control) {
    const NSRect rect = [control convertRect:control.bounds toView:content];
    const qreal top = content.flipped ? NSMinY(rect) : NSHeight(content.bounds) - NSMaxY(rect);
    return QRectF(NSMinX(rect), top, NSWidth(rect), NSHeight(rect));
  };
  const auto search = frame(m_native->searchButton);
  const auto more = frame(m_native->actionsButton);
  m_searchAnchor->setPosition(mapFromScene(search.topLeft()));
  m_searchAnchor->setSize(search.size());
  m_actionsAnchor->setPosition(mapFromScene(more.topLeft()));
  m_actionsAnchor->setSize(more.size());
  const auto navigation = frame(m_native->sidebarButton).united(search);
  const auto actions = frame(m_native->createButton).united(more);
  if (navigation == m_navigationRect && actions == m_actionsRect) return;
  m_navigationRect = navigation;
  m_actionsRect = actions;
  emit metricsChanged();
}

void MacOSChatToolbar::componentComplete() {
  QQuickItem::componentComplete();
  polish();
}

void MacOSChatToolbar::updatePolish() { synchronize(); }

void MacOSChatToolbar::focusInEvent(QFocusEvent *event) {
  QQuickItem::focusInEvent(event);
  synchronize();
  advanceFocus(event->reason() == Qt::BacktabFocusReason ? 5 : -1, event->reason() == Qt::BacktabFocusReason);
}

void MacOSChatToolbar::advanceFocus(int index, bool backwards) {
  if (!m_native->toolbar || !window() || !window()->handle()) return;
  const auto controls =
      std::to_array<NSControl *>({m_native->sidebarButton, m_native->searchButton, m_native->createButton,
                                  m_native->findButton, m_native->actionsButton});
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

bool MacOSChatToolbar::eventFilter(QObject *object, QEvent *event) {
  if (object == m_native->window && event->type() == QEvent::PlatformSurface) {
    auto *surface = dynamic_cast<QPlatformSurfaceEvent *>(event);
    if (surface && surface->surfaceEventType() == QPlatformSurfaceEvent::SurfaceAboutToBeDestroyed)
      detach();
    else
      polish();
  }
  return QQuickItem::eventFilter(object, event);
}
