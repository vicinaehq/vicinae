#include "linux-paste-service.hpp"
#include "services/input-server/linux-input-server.hpp"
#include "utils/environment.hpp"

LinuxPasteService::LinuxPasteService(LinuxInputServer &server) : m_server(server) {
  if (!Environment::isWaylandSession()) return;

  m_keymap.emplace();
  m_virtualKeyboard.emplace(*m_keymap);
  m_fakeInput.emplace(*m_keymap);
}

bool LinuxPasteService::supportsPaste() const {
  return (m_virtualKeyboard && m_virtualKeyboard->isSupported()) ||
         (m_fakeInput && m_fakeInput->isSupported()) ||
         (m_server.isRunning() && m_server.supportsKeyInjection());
}

bool LinuxPasteService::injectNative(bool shift) {
  if (m_virtualKeyboard && m_virtualKeyboard->isSupported() && m_virtualKeyboard->paste(shift)) {
    qDebug() << "Paste: sent through the virtual keyboard protocol";
    return true;
  }

  if (m_fakeInput && m_fakeInput->isSupported()) {
    m_fakeInput->paste(shift);
    qDebug() << "Paste: sent through KWin fake input";
    return true;
  }

  return false;
}

bool LinuxPasteService::pasteToApp(const AbstractWindowManager::AbstractWindow *window,
                                   const AbstractApplication *app, bool pastesAsText) {
  const bool isTerminal = app && (app->isTerminalEmulator() || app->isTerminalApp());

  // A terminal's own paste shortcut only pastes text: programs that take images or files read the clipboard
  // themselves when they receive Ctrl+V.
  const bool shift = isTerminal && pastesAsText;

  if (!injectNative(shift)) {
    qDebug() << "Paste: sent through the input server";
    m_server.injectPaste(shift);
  }

  return true;
}
