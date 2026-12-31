#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <QtWaylandClient/QWaylandClientExtension>
#include "qwayland-fake-input.h"
#include "qwayland-virtual-keyboard-unstable-v1.h"

struct wl_keyboard;
struct xkb_context;
struct xkb_keymap;

// The user's keymap and layout state as the compositor sends them to us, and the keys a paste chord presses
// in them.
class WaylandKeymap {
public:
  struct Modifiers {
    std::uint32_t depressed = 0;
    std::uint32_t latched = 0;
    std::uint32_t locked = 0;
    std::uint32_t group = 0;
  };

  // evdev codes, and the layout group the paste key is typed in
  struct Chord {
    std::uint32_t control;
    std::uint32_t shift;
    std::uint32_t key;
    std::uint32_t group;
    std::uint32_t controlMask;
    std::uint32_t shiftMask;
  };

  WaylandKeymap();
  ~WaylandKeymap();

  const std::string &text() const { return m_text; }
  const Modifiers &modifiers() const { return m_modifiers; }
  Chord pasteChord() const;

  void handleKeymap(std::uint32_t format, int fd, std::uint32_t size);
  void handleModifiers(const Modifiers &modifiers) { m_modifiers = modifiers; }

private:
  wl_keyboard *m_keyboard = nullptr;
  xkb_context *m_context = nullptr;
  xkb_keymap *m_keymap = nullptr;
  std::string m_text;
  Modifiers m_modifiers;
};

class VirtualKeyboardPaster : public QWaylandClientExtensionTemplate<VirtualKeyboardPaster>,
                              public QtWayland::zwp_virtual_keyboard_manager_v1 {
public:
  explicit VirtualKeyboardPaster(const WaylandKeymap &keymap);

  bool isSupported() const { return isActive() && !m_keymap.text().empty(); }
  bool paste(bool shift);

private:
  struct Keyboard : QtWayland::zwp_virtual_keyboard_v1 {
    using zwp_virtual_keyboard_v1::zwp_virtual_keyboard_v1;
    ~Keyboard() override {
      if (isInitialized()) destroy();
    }
  };

  bool uploadKeymap();

  const WaylandKeymap &m_keymap;
  std::unique_ptr<Keyboard> m_keyboard;
  std::string m_uploaded;
};

class FakeInputPaster : public QWaylandClientExtensionTemplate<FakeInputPaster>,
                        public QtWayland::org_kde_kwin_fake_input {
public:
  explicit FakeInputPaster(const WaylandKeymap &keymap);

  bool isSupported() const;
  void paste(bool shift);

private:
  static constexpr std::uint32_t KEYBOARD_KEY_VERSION = 4;

  const WaylandKeymap &m_keymap;
};
