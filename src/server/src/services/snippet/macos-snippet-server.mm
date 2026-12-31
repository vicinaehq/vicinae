#include "macos-snippet-server.hpp"
#include <ApplicationServices/ApplicationServices.h>
#include <pthread/qos.h>
#include <unistd.h>
#include <QScopeGuard>
#include <QString>
#include <QTimer>
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <ranges>

namespace {

constexpr std::size_t MAX_BUFFER_SIZE = 64;
constexpr int INITIAL_SETTLE_DELAY_US = 10'000;
constexpr int POST_PASTE_CURSOR_DELAY_US = 50'000;
constexpr int MODIFIER_RELEASE_TIMEOUT_MS = 1500;

// Virtual keycodes (Carbon HIToolbox).
constexpr CGKeyCode VK_ANSI_V = 0x09;
constexpr CGKeyCode VK_RETURN = 0x24;
constexpr CGKeyCode VK_TAB = 0x30;
constexpr CGKeyCode VK_DELETE = 0x33;
constexpr CGKeyCode VK_ESCAPE = 0x35;
constexpr CGKeyCode VK_ENTER = 0x4C;
constexpr CGKeyCode VK_HOME = 0x73;
constexpr CGKeyCode VK_PAGE_UP = 0x74;
constexpr CGKeyCode VK_FORWARD_DELETE = 0x75;
constexpr CGKeyCode VK_END = 0x77;
constexpr CGKeyCode VK_PAGE_DOWN = 0x79;
constexpr CGKeyCode VK_LEFT_ARROW = 0x7B;
constexpr CGKeyCode VK_RIGHT_ARROW = 0x7C;
constexpr CGKeyCode VK_DOWN_ARROW = 0x7D;
constexpr CGKeyCode VK_UP_ARROW = 0x7E;

// Tag stamped on synthetic events so the tap can skip its own injection.
constexpr std::int64_t VICINAE_EVENT_TAG = 0x7669636e; // 'vicn'

// Command and Control are shortcuts; Option composes characters (@, \, [, ]) on non-US layouts.
constexpr CGEventFlags BLOCKING_MODS = kCGEventFlagMaskCommand | kCGEventFlagMaskControl;
constexpr CGEventFlags DELETE_WORD_MODS = BLOCKING_MODS | kCGEventFlagMaskAlternate;
constexpr CGEventFlags ACTIVE_MODS =
    kCGEventFlagMaskShift | kCGEventFlagMaskControl | kCGEventFlagMaskAlternate | kCGEventFlagMaskCommand;

bool isCaretMove(int keycode) {
  switch (keycode) {
  case VK_LEFT_ARROW:
  case VK_RIGHT_ARROW:
  case VK_UP_ARROW:
  case VK_DOWN_ARROW:
  case VK_HOME:
  case VK_END:
  case VK_PAGE_UP:
  case VK_PAGE_DOWN:
  case VK_ESCAPE:
  case VK_RETURN:
  case VK_ENTER:
  case VK_TAB:
  case VK_FORWARD_DELETE:
    return true;
  default:
    return false;
  }
}

bool isPrintableUnit(char16_t unit) {
  if (unit < 0x20 || unit == 0x7F) { return false; }
  // Apple reserves 0xF700..0xF8FF for arrow/function key events.
  if (unit >= 0xF700 && unit <= 0xF8FF) { return false; }
  return true;
}

bool isWordSeparator(std::string_view utf8) {
  if (utf8.size() != 1) { return false; }
  const auto ch = static_cast<unsigned char>(utf8.front());
  return ch == ' ' || std::ispunct(ch) != 0;
}

void popUtf8Char(std::string &text) {
  while (!text.empty() && (static_cast<unsigned char>(text.back()) & 0xC0) == 0x80) {
    text.pop_back();
  }
  if (!text.empty()) { text.pop_back(); }
}

void trimUtf8Prefix(std::string &text, std::size_t maxBytes) {
  if (text.size() <= maxBytes) { return; }
  std::size_t cut = text.size() - maxBytes;
  while (cut < text.size() && (static_cast<unsigned char>(text[cut]) & 0xC0) == 0x80) {
    ++cut;
  }
  text.erase(0, cut);
}

void postKey(CGEventSourceRef source, CGKeyCode key, bool down, CGEventFlags flags, int delayUs) {
  CGEventRef event = CGEventCreateKeyboardEvent(source, key, down);
  if (!event) { return; }
  CGEventSetFlags(event, flags);
  CGEventSetIntegerValueField(event, kCGEventSourceUserData, VICINAE_EVENT_TAG);
  CGEventPost(kCGHIDEventTap, event);
  CFRelease(event);
  if (delayUs > 0) { usleep(delayUs); }
}

void injectText(CGEventSourceRef source, std::string_view text, int delayUs) {
  const QString qtext = QString::fromUtf8(text.data(), static_cast<int>(text.size()));
  const auto *units = reinterpret_cast<const UniChar *>(qtext.utf16());
  const int total = static_cast<int>(qtext.size());
  const int downHoldUs = std::min(delayUs, 1000);

  for (int off = 0; off < total;) {
    const int count = (off + 1 < total && QChar::isHighSurrogate(units[off])) ? 2 : 1;

    if (CGEventRef down = CGEventCreateKeyboardEvent(source, 0, true)) {
      CGEventSetFlags(down, 0);
      CGEventKeyboardSetUnicodeString(down, static_cast<UniCharCount>(count), units + off);
      CGEventSetIntegerValueField(down, kCGEventSourceUserData, VICINAE_EVENT_TAG);
      CGEventPost(kCGHIDEventTap, down);
      CFRelease(down);
    }
    if (downHoldUs > 0) { usleep(downHoldUs); }

    if (CGEventRef up = CGEventCreateKeyboardEvent(source, 0, false)) {
      CGEventSetFlags(up, 0);
      CGEventSetIntegerValueField(up, kCGEventSourceUserData, VICINAE_EVENT_TAG);
      CGEventPost(kCGHIDEventTap, up);
      CFRelease(up);
    }
    if (delayUs > 0) { usleep(delayUs); }
    off += count;
  }
}

CGEventRef tapCallback(CGEventTapProxy, CGEventType type, CGEventRef event, void *refcon) {
  auto *self = static_cast<MacosSnippetServer *>(refcon);

  if (type == kCGEventTapDisabledByTimeout || type == kCGEventTapDisabledByUserInput) {
    self->reenableTap();
    return event;
  }

  // skip events we injected ourselves to avoid feedback loops
  if (CGEventGetIntegerValueField(event, kCGEventSourceUserData) == VICINAE_EVENT_TAG) { return event; }

  if (type == kCGEventLeftMouseDown) {
    self->resetContext();
    return event;
  }

  const auto flags = static_cast<std::uint64_t>(CGEventGetFlags(event));

  if (type == kCGEventFlagsChanged) {
    self->onFlagsChanged(flags);
    return event;
  }

  const auto keycode = static_cast<int>(CGEventGetIntegerValueField(event, kCGKeyboardEventKeycode));

  UniChar chars[8];
  UniCharCount len = 0;
  CGEventKeyboardGetUnicodeString(event, std::size(chars), &len, chars);

  QString text;
  text.reserve(static_cast<qsizetype>(len));
  for (UniCharCount i = 0; i < len; ++i) {
    const auto unit = static_cast<char16_t>(chars[i]);
    if (isPrintableUnit(unit)) { text.append(QChar(unit)); }
  }

  self->onKey(keycode, text.toStdString(), flags);
  return event;
}

} // namespace

MacosSnippetServer::MacosSnippetServer() {
  startTapThread();

  if (!AXIsProcessTrusted()) {
    m_permissionRetryTimer.setInterval(2000);
    connect(&m_permissionRetryTimer, &QTimer::timeout, this, [this]() {
      if (!AXIsProcessTrusted()) return;
      m_permissionRetryTimer.stop();
      ensureTapRunning();
    });
    m_permissionRetryTimer.start();
  }

  QTimer::singleShot(0, this, [this]() { emit ready(); });
}

// we run a separate event loop for the tap instead of using the QT event loop directly
// because macOS can disable the tap if our main thread times out, which would force us to
// handle retrying and all that annoying stuff.
void MacosSnippetServer::startTapThread() {
  m_tapThreadDone = false;
  m_thread = std::thread([this]() {
    runTap();
    m_tapThreadDone = true;
  });
}

void MacosSnippetServer::ensureTapRunning() {
  if (!m_tapThreadDone) return;
  if (m_thread.joinable()) m_thread.join();
  startTapThread();
}

MacosSnippetServer::~MacosSnippetServer() {
  {
    std::lock_guard lock(m_tapMutex);
    m_stopping = true;
    if (auto *loop = static_cast<CFRunLoopRef>(m_runLoop)) {
      CFRunLoopPerformBlock(loop, kCFRunLoopCommonModes, ^{ CFRunLoopStop(loop); });
      CFRunLoopWakeUp(loop);
    }
  }
  if (m_thread.joinable()) { m_thread.join(); }
}

void MacosSnippetServer::runTap() {
  pthread_set_qos_class_self_np(QOS_CLASS_USER_INTERACTIVE, 0);

  const CGEventMask mask = CGEventMaskBit(kCGEventKeyDown) | CGEventMaskBit(kCGEventFlagsChanged) |
                           CGEventMaskBit(kCGEventLeftMouseDown);

  CFMachPortRef tap = CGEventTapCreate(kCGSessionEventTap, kCGHeadInsertEventTap, kCGEventTapOptionListenOnly,
                                       mask, tapCallback, this);

  if (!tap) {
    qWarning() << "MacosSnippetServer: failed to create event tap (accessibility permission missing?)";
    return;
  }

  CFRunLoopSourceRef source = CFMachPortCreateRunLoopSource(kCFAllocatorDefault, tap, 0);
  CFRunLoopRef loop = CFRunLoopGetCurrent();
  CFRunLoopAddSource(loop, source, kCFRunLoopCommonModes);
  CGEventTapEnable(tap, true);

  m_tap = tap;
  m_source = source;
  m_running = true;

  bool shouldRun = true;
  {
    std::lock_guard lock(m_tapMutex);
    if (m_stopping) {
      shouldRun = false;
    } else {
      m_runLoop = loop;
    }
  }

  if (shouldRun) { CFRunLoopRun(); }

  {
    std::lock_guard lock(m_tapMutex);
    m_runLoop = nullptr;
  }
  m_running = false;
  CFRunLoopRemoveSource(loop, source, kCFRunLoopCommonModes);
  CFRelease(source);
  CFRelease(tap);
  m_tap = nullptr;
  m_source = nullptr;
}

void MacosSnippetServer::registerSnippet(snippet_gen::CreateSnippetRequest payload) {
  std::lock_guard lock(m_mutex);
  std::erase_if(m_snippets, [&](auto &&s) { return s.trigger == payload.trigger; });
  m_snippets.emplace_back(Snippet{.trigger = payload.trigger, .mode = payload.mode});
  std::ranges::sort(m_snippets, [](auto &&a, auto &&b) { return a.trigger.size() > b.trigger.size(); });
}

void MacosSnippetServer::unregisterSnippet(std::string_view keyword) {
  std::lock_guard lock(m_mutex);
  std::erase_if(m_snippets, [&](auto &&s) { return s.trigger == keyword; });
}

void MacosSnippetServer::setKeymap(snippet_gen::LayoutInfo) {}

void MacosSnippetServer::resetContext() {
  std::lock_guard lock(m_mutex);
  m_text.clear();
  m_undoTrigger.reset();
  m_pendingTrigger.reset();
  ++m_pendingGeneration;
}

void MacosSnippetServer::injectExpand(const std::string &text, unsigned charsToDelete,
                                      unsigned prePasteDelayUs, bool, unsigned cursorLeftMoves,
                                      bool viaClipboard) {
  const int delay = m_keyDelayUs.load();
  const int downHoldUs = std::min(delay, 1000);

  CGEventSourceRef source = CGEventSourceCreate(kCGEventSourceStatePrivate);
  const auto releaseSource = qScopeGuard([source]() {
    if (source) { CFRelease(source); }
  });

  // Let the triggering keystroke finish reaching the target app before backspacing it.
  usleep(INITIAL_SETTLE_DELAY_US);

  for (unsigned i = 0; i < charsToDelete; ++i) {
    postKey(source, VK_DELETE, true, 0, downHoldUs);
    postKey(source, VK_DELETE, false, 0, delay);
  }

  if (viaClipboard) {
    if (prePasteDelayUs > 0) { usleep(prePasteDelayUs); }
    postKey(source, VK_ANSI_V, true, kCGEventFlagMaskCommand, std::max(downHoldUs, 2000));
    postKey(source, VK_ANSI_V, false, kCGEventFlagMaskCommand, delay);
  } else {
    injectText(source, text, delay);
  }

  if (cursorLeftMoves > 0) {
    if (viaClipboard) { usleep(POST_PASTE_CURSOR_DELAY_US); }
    for (unsigned i = 0; i < cursorLeftMoves; ++i) {
      postKey(source, VK_LEFT_ARROW, true, 0, downHoldUs);
      postKey(source, VK_LEFT_ARROW, false, 0, delay);
    }
  }
}

void MacosSnippetServer::injectUndo(unsigned backspaceCount, const std::string &trigger) {
  const int delay = m_keyDelayUs.load();
  const int downHoldUs = std::min(delay, 1000);

  CGEventSourceRef source = CGEventSourceCreate(kCGEventSourceStatePrivate);
  const auto releaseSource = qScopeGuard([source]() {
    if (source) { CFRelease(source); }
  });

  usleep(INITIAL_SETTLE_DELAY_US);

  for (unsigned i = 0; i < backspaceCount; ++i) {
    postKey(source, VK_DELETE, true, 0, downHoldUs);
    postKey(source, VK_DELETE, false, 0, delay);
  }

  injectText(source, trigger, delay);
}

void MacosSnippetServer::setKeyDelay(int us) { m_keyDelayUs = us; }

bool MacosSnippetServer::supportsKeyInjection() const { return AXIsProcessTrusted(); }

bool MacosSnippetServer::isRunning() const { return m_running.load(); }

void MacosSnippetServer::reenableTap() {
  if (m_tap) { CGEventTapEnable(static_cast<CFMachPortRef>(m_tap), true); }
}

void MacosSnippetServer::onKey(int keycode, const std::string &utf8, std::uint64_t flags) {
  std::lock_guard lock(m_mutex);

  if (m_pendingTrigger) {
    // Another key arrived before modifiers were released, so the trigger is no longer at the caret.
    m_pendingTrigger.reset();
    ++m_pendingGeneration;
  }

  if (m_undoTrigger) {
    if (keycode == VK_DELETE && (flags & DELETE_WORD_MODS) == 0) {
      const std::string trigger = *m_undoTrigger;
      m_undoTrigger.reset();
      QMetaObject::invokeMethod(
          this, [this, trigger]() { emit undoTriggered(trigger); }, Qt::QueuedConnection);
      return;
    }
    m_undoTrigger.reset();
  }

  if (isCaretMove(keycode)) {
    m_text.clear();
    return;
  }

  if (keycode == VK_DELETE) {
    if ((flags & DELETE_WORD_MODS) != 0) {
      m_text.clear();
    } else {
      popUtf8Char(m_text);
    }
    return;
  }

  if ((flags & BLOCKING_MODS) != 0 || utf8.empty()) { return; }

  m_text.append(utf8);
  trimUtf8Prefix(m_text, MAX_BUFFER_SIZE);

  const bool wordSep = isWordSeparator(utf8);

  for (const auto &snippet : m_snippets) {
    if (snippet.mode == snippet_gen::ExpansionMode::Keydown) {
      if (snippet.trigger.size() > m_text.size()) { continue; }
      if (m_text.ends_with(snippet.trigger)) {
        emitExpansionLocked(snippet, flags);
        break;
      }
    } else if (wordSep) {
      if (snippet.trigger.size() + utf8.size() > m_text.size()) { continue; }
      if (std::string_view(m_text).substr(0, m_text.size() - utf8.size()).ends_with(snippet.trigger)) {
        emitExpansionLocked(snippet, flags);
        break;
      }
    }
  }
}

void MacosSnippetServer::onFlagsChanged(std::uint64_t flags) {
  std::lock_guard lock(m_mutex);
  if (!m_pendingTrigger || (flags & ACTIVE_MODS) != 0) { return; }

  const std::string trigger = std::move(*m_pendingTrigger);
  m_pendingTrigger.reset();
  ++m_pendingGeneration;
  dispatchTriggerLocked(trigger);
}

void MacosSnippetServer::emitExpansionLocked(const Snippet &snippet, std::uint64_t flags) {
  m_text.clear();

  // Defer until held modifiers (e.g. Shift/Option used to type the trigger) are released so they
  // cannot turn synthetic backspaces into Option+Backspace or Cmd+V into Cmd+Shift+V.
  if ((flags & ACTIVE_MODS) != 0) {
    m_pendingTrigger = snippet.trigger;
    const std::uint64_t generation = ++m_pendingGeneration;
    QMetaObject::invokeMethod(
        this,
        [this, generation]() {
          QTimer::singleShot(MODIFIER_RELEASE_TIMEOUT_MS, this,
                             [this, generation]() { flushPendingIfMatching(generation); });
        },
        Qt::QueuedConnection);
    return;
  }

  dispatchTriggerLocked(snippet.trigger);
}

void MacosSnippetServer::dispatchTriggerLocked(const std::string &trigger) {
  QMetaObject::invokeMethod(
      this, [this, trigger]() { emit keywordTriggered(trigger); }, Qt::QueuedConnection);
  m_undoTrigger = trigger;
}

void MacosSnippetServer::flushPendingIfMatching(std::uint64_t generation) {
  std::lock_guard lock(m_mutex);
  if (!m_pendingTrigger || m_pendingGeneration != generation) { return; }

  const std::string trigger = std::move(*m_pendingTrigger);
  m_pendingTrigger.reset();
  ++m_pendingGeneration;
  dispatchTriggerLocked(trigger);
}
