#pragma once
#include <optional>
#include "services/paste/abstract-paste-service.hpp"
#include "services/paste/wayland-paste.hpp"

class LinuxInputServer;

class LinuxPasteService : public AbstractPasteService {
public:
  explicit LinuxPasteService(LinuxInputServer &server);

  bool supportsPaste() const override;
  bool pasteToApp(const AbstractWindowManager::AbstractWindow *window, const AbstractApplication *app,
                  bool pastesAsText) override;

private:
  bool injectNative(bool shift);

  LinuxInputServer &m_server;
  std::optional<WaylandKeymap> m_keymap;
  std::optional<VirtualKeyboardPaster> m_virtualKeyboard;
  std::optional<FakeInputPaster> m_fakeInput;
};
