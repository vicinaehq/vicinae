#pragma once
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <QObject>
#include "layout-resolver.hpp"

struct xkb_context;
struct xkb_keymap;
struct xkb_state;

namespace Keyboard {

class XkbLayoutResolver : public QObject, public LayoutResolver {
  Q_OBJECT

signals:
  void keymapChanged() const;

public:
  XkbLayoutResolver();
  ~XkbLayoutResolver() override;

  KeyLevels levels(Qt::Key key, quint32 scanCode) override;

  // The session keymap serialized as XKB_KEYMAP_FORMAT_TEXT_V1, nullopt until one is known.
  const std::optional<std::string> &keymapText() const { return m_keymapText; }

  /**
   * evdev keycode typing `ch` with no modifier under the active layout group, nullopt when no key
   * does. Shortcuts must be injected through this rather than a KEY_* constant, which is a physical
   * position: KEY_V types a 'k' on Dvorak.
   */
  std::optional<std::uint32_t> unmodifiedKeyFor(char32_t ch) const;

protected:
  void setKeymap(xkb_keymap *keymap, xkb_state *state);

  xkb_context *m_context = nullptr;
  xkb_keymap *m_keymap = nullptr;
  xkb_state *m_state = nullptr;

private:
  std::optional<std::string> m_keymapText;
};

#ifdef Q_OS_LINUX
std::unique_ptr<XkbLayoutResolver> createXkbLayoutResolver();
#endif

} // namespace Keyboard
