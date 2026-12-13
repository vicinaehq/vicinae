#include <algorithm>
#include <chrono>
#include <cstring>
#include <optional>
#include <ranges>
#include <linux/input-event-codes.h>
#include <sys/mman.h>
#include <unistd.h>
#include <wayland-client-core.h>
#include <wayland-client-protocol.h>
#include <xkbcommon/xkbcommon.h>
#include <QCoreApplication>
#include <QGuiApplication>
#include "wayland-paste.hpp"

namespace {

constexpr std::uint32_t EVDEV_OFFSET = 8;
constexpr std::uint32_t DEFAULT_SHIFT_MASK = 1;
constexpr std::uint32_t DEFAULT_CONTROL_MASK = 1U << 2U;

void onKeymap(void *data, wl_keyboard *, std::uint32_t format, std::int32_t fd, std::uint32_t size) {
  static_cast<WaylandKeymap *>(data)->handleKeymap(format, fd, size);
}

void onEnter(void *, wl_keyboard *, std::uint32_t, wl_surface *, wl_array *) {}
void onLeave(void *, wl_keyboard *, std::uint32_t, wl_surface *) {}
void onKey(void *, wl_keyboard *, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {}

void onModifiers(void *data, wl_keyboard *, std::uint32_t, std::uint32_t depressed, std::uint32_t latched,
                 std::uint32_t locked, std::uint32_t group) {
  static_cast<WaylandKeymap *>(data)->handleModifiers(
      {.depressed = depressed, .latched = latched, .locked = locked, .group = group});
}

void onRepeatInfo(void *, wl_keyboard *, std::int32_t, std::int32_t) {}

const wl_keyboard_listener LISTENER{
    .keymap = onKeymap,
    .enter = onEnter,
    .leave = onLeave,
    .key = onKey,
    .modifiers = onModifiers,
    .repeat_info = onRepeatInfo,
};

std::optional<xkb_keycode_t> keyTyping(xkb_keymap *keymap, xkb_keysym_t sym, xkb_layout_index_t group) {
  const auto keys = std::views::iota(xkb_keymap_min_keycode(keymap), xkb_keymap_max_keycode(keymap) + 1);
  const auto it = std::ranges::find_if(keys, [&](xkb_keycode_t key) {
    const xkb_keysym_t *syms = nullptr;
    return xkb_keymap_key_get_syms_by_level(keymap, key, group, 0, &syms) == 1 && syms[0] == sym;
  });
  if (it == keys.end()) return std::nullopt;
  return *it;
}

std::uint32_t modMask(xkb_keymap *keymap, const char *name, std::uint32_t fallback) {
  const auto index = xkb_keymap_mod_get_index(keymap, name);
  return index == XKB_MOD_INVALID ? fallback : 1U << index;
}

std::uint32_t timestamp() {
  using namespace std::chrono;
  return static_cast<std::uint32_t>(
      duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count());
}

QNativeInterface::QWaylandApplication *waylandApp() {
  return qApp->nativeInterface<QNativeInterface::QWaylandApplication>();
}

} // namespace

WaylandKeymap::WaylandKeymap() : m_context(xkb_context_new(XKB_CONTEXT_NO_FLAGS)) {
  const auto *app = waylandApp();
  if (!app || !app->seat()) return;

  m_keyboard = wl_seat_get_keyboard(app->seat());
  wl_keyboard_add_listener(m_keyboard, &LISTENER, this);
}

WaylandKeymap::~WaylandKeymap() {
  if (m_keyboard) {
    if (wl_keyboard_get_version(m_keyboard) >= WL_KEYBOARD_RELEASE_SINCE_VERSION) {
      wl_keyboard_release(m_keyboard);
    } else {
      wl_keyboard_destroy(m_keyboard);
    }
  }
  if (m_keymap) xkb_keymap_unref(m_keymap);
  if (m_context) xkb_context_unref(m_context);
}

void WaylandKeymap::handleKeymap(std::uint32_t format, int fd, std::uint32_t size) {
  if (format != WL_KEYBOARD_KEYMAP_FORMAT_XKB_V1) {
    close(fd);
    return;
  }

  void *map = mmap(nullptr, size, PROT_READ, MAP_PRIVATE, fd, 0);
  close(fd);
  if (map == MAP_FAILED) return;

  const auto *data = static_cast<const char *>(map);
  std::string text(data, strnlen(data, size));
  munmap(map, size);

  auto *keymap = xkb_keymap_new_from_string(m_context, text.c_str(), XKB_KEYMAP_FORMAT_TEXT_V1,
                                            XKB_KEYMAP_COMPILE_NO_FLAGS);
  if (!keymap) return;

  if (m_keymap) xkb_keymap_unref(m_keymap);
  m_keymap = keymap;
  m_text = std::move(text);
}

WaylandKeymap::Chord WaylandKeymap::pasteChord() const {
  Chord chord{
      .control = KEY_LEFTCTRL,
      .shift = KEY_LEFTSHIFT,
      .key = KEY_V,
      .group = m_modifiers.group,
      .controlMask = DEFAULT_CONTROL_MASK,
      .shiftMask = DEFAULT_SHIFT_MASK,
  };

  if (!m_keymap) return chord;

  if (const auto key = keyTyping(m_keymap, XKB_KEY_Control_L, m_modifiers.group)) {
    chord.control = *key - EVDEV_OFFSET;
  }
  if (const auto key = keyTyping(m_keymap, XKB_KEY_Shift_L, m_modifiers.group)) {
    chord.shift = *key - EVDEV_OFFSET;
  }
  chord.controlMask = modMask(m_keymap, XKB_MOD_NAME_CTRL, DEFAULT_CONTROL_MASK);
  chord.shiftMask = modMask(m_keymap, XKB_MOD_NAME_SHIFT, DEFAULT_SHIFT_MASK);

  if (const auto key = keyTyping(m_keymap, XKB_KEY_v, m_modifiers.group)) {
    chord.key = *key - EVDEV_OFFSET;
    return chord;
  }

  for (const auto group : std::views::iota(xkb_layout_index_t{0}, xkb_keymap_num_layouts(m_keymap))) {
    if (const auto key = keyTyping(m_keymap, XKB_KEY_v, group)) {
      chord.key = *key - EVDEV_OFFSET;
      chord.group = group;
      break;
    }
  }

  return chord;
}

VirtualKeyboardPaster::VirtualKeyboardPaster(const WaylandKeymap &keymap)
    : QWaylandClientExtensionTemplate(1), m_keymap(keymap) {
  initialize();
}

bool VirtualKeyboardPaster::uploadKeymap() {
  const auto &text = m_keymap.text();
  const int fd = memfd_create("vicinae-keymap", MFD_CLOEXEC);
  if (fd < 0) return false;

  const auto size = text.size() + 1;
  const bool written = write(fd, text.c_str(), size) == static_cast<ssize_t>(size);
  if (written) {
    m_keyboard->keymap(WL_KEYBOARD_KEYMAP_FORMAT_XKB_V1, fd, size);
    m_uploaded = text;
  }
  close(fd);

  return written;
}

bool VirtualKeyboardPaster::paste(bool shift) {
  const auto *app = waylandApp();
  if (!app || !app->seat()) return false;

  if (!m_keyboard) { m_keyboard = std::make_unique<Keyboard>(create_virtual_keyboard(app->seat())); }
  if (m_uploaded != m_keymap.text() && !uploadKeymap()) {
    qWarning() << "Paste: could not upload the keymap to the virtual keyboard";
    return false;
  }

  const auto chord = m_keymap.pasteChord();
  const auto &mods = m_keymap.modifiers();
  const auto time = timestamp();
  const auto chordMods = chord.controlMask | (shift ? chord.shiftMask : 0);

  m_keyboard->key(time, chord.control, WL_KEYBOARD_KEY_STATE_PRESSED);
  if (shift) m_keyboard->key(time, chord.shift, WL_KEYBOARD_KEY_STATE_PRESSED);
  m_keyboard->modifiers(chordMods, 0, mods.locked, chord.group);
  m_keyboard->key(time, chord.key, WL_KEYBOARD_KEY_STATE_PRESSED);
  m_keyboard->key(time, chord.key, WL_KEYBOARD_KEY_STATE_RELEASED);
  if (shift) m_keyboard->key(time, chord.shift, WL_KEYBOARD_KEY_STATE_RELEASED);
  m_keyboard->key(time, chord.control, WL_KEYBOARD_KEY_STATE_RELEASED);
  m_keyboard->modifiers(0, 0, mods.locked, mods.group);
  wl_display_flush(app->display());

  return true;
}

FakeInputPaster::FakeInputPaster(const WaylandKeymap &keymap)
    : QWaylandClientExtensionTemplate(KEYBOARD_KEY_VERSION), m_keymap(keymap) {
  connect(this, &QWaylandClientExtension::activeChanged, this, [this] {
    if (isActive()) {
      authenticate(QStringLiteral("Vicinae"),
                   QCoreApplication::translate("FakeInputPaster", "Paste into the active window"));
    }
  });
  initialize();
}

bool FakeInputPaster::isSupported() const {
  return isActive() && org_kde_kwin_fake_input::version() >= KEYBOARD_KEY_VERSION;
}

void FakeInputPaster::paste(bool shift) {
  const auto chord = m_keymap.pasteChord();

  keyboard_key(chord.control, WL_KEYBOARD_KEY_STATE_PRESSED);
  if (shift) keyboard_key(chord.shift, WL_KEYBOARD_KEY_STATE_PRESSED);
  keyboard_key(chord.key, WL_KEYBOARD_KEY_STATE_PRESSED);
  keyboard_key(chord.key, WL_KEYBOARD_KEY_STATE_RELEASED);
  if (shift) keyboard_key(chord.shift, WL_KEYBOARD_KEY_STATE_RELEASED);
  keyboard_key(chord.control, WL_KEYBOARD_KEY_STATE_RELEASED);

  if (const auto *app = waylandApp()) wl_display_flush(app->display());
}
