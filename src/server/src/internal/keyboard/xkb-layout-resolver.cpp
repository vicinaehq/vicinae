#include "xkb-layout-resolver.hpp"
#include <cstdint>
#include <cstdlib>
#include <QChar>
#include <xkbcommon/xkbcommon.h>

namespace Keyboard {

namespace {
// xkb keycodes are evdev codes shifted by 8, a historical X11 offset
constexpr std::uint32_t EVDEV_OFFSET = 8;
} // namespace

XkbLayoutResolver::XkbLayoutResolver() : m_context(xkb_context_new(XKB_CONTEXT_NO_FLAGS)) {}

XkbLayoutResolver::~XkbLayoutResolver() {
  if (m_state) xkb_state_unref(m_state);
  if (m_keymap) xkb_keymap_unref(m_keymap);
  if (m_context) xkb_context_unref(m_context);
}

void XkbLayoutResolver::setKeymap(xkb_keymap *keymap, xkb_state *state) {
  if (m_state) xkb_state_unref(m_state);
  if (m_keymap) xkb_keymap_unref(m_keymap);
  m_keymap = keymap;
  m_state = state;

  // compositors may resend an identical keymap, on every focus change for some of them
  std::optional<std::string> text;
  const std::unique_ptr<char, decltype(&std::free)> raw(
      xkb_keymap_get_as_string(keymap, XKB_KEYMAP_FORMAT_TEXT_V1), &std::free);
  if (raw) text = raw.get();

  if (text == m_keymapText) return;

  m_keymapText = std::move(text);
  emit keymapChanged();
}

KeyLevels XkbLayoutResolver::levels(Qt::Key, quint32 scanCode) {
  if (!m_keymap || !m_state || !scanCode) return {};

  const xkb_layout_index_t layout = xkb_state_key_get_layout(m_state, scanCode);
  if (layout == XKB_LAYOUT_INVALID) return {};

  auto keyAtLevel = [&](xkb_level_index_t level) -> std::optional<Qt::Key> {
    const xkb_keysym_t *syms = nullptr;
    if (xkb_keymap_key_get_syms_by_level(m_keymap, scanCode, layout, level, &syms) != 1) return std::nullopt;

    const std::uint32_t codepoint = xkb_keysym_to_utf32(syms[0]);
    if (codepoint == 0 || codepoint >= 0x10000) return std::nullopt;

    const QChar ch(static_cast<char16_t>(codepoint));
    if (!ch.isPrint() || ch.isSpace()) return std::nullopt;

    return static_cast<Qt::Key>(ch.toUpper().unicode());
  };

  return {.base = keyAtLevel(0), .shifted = keyAtLevel(1)};
}

std::optional<std::uint32_t> XkbLayoutResolver::unmodifiedKeyFor(char32_t ch) const {
  if (!m_keymap || !m_state) return std::nullopt;

  const xkb_keycode_t max = xkb_keymap_max_keycode(m_keymap);

  for (xkb_keycode_t key = xkb_keymap_min_keycode(m_keymap); key <= max; ++key) {
    if (key < EVDEV_OFFSET) continue;

    const xkb_layout_index_t layout = xkb_state_key_get_layout(m_state, key);
    if (layout == XKB_LAYOUT_INVALID) continue;

    const xkb_keysym_t *syms = nullptr;
    if (xkb_keymap_key_get_syms_by_level(m_keymap, key, layout, 0, &syms) != 1) continue;

    if (xkb_keysym_to_utf32(syms[0]) == ch) { return key - EVDEV_OFFSET; }
  }

  return std::nullopt;
}

} // namespace Keyboard
