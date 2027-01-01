#include "cosmic.hpp"
#include "environment.hpp"

#include <QGuiApplication>
#include <algorithm>
#include <cstring>
#include <qguiapplication.h>
#include <ranges>
#include <span>
#include <wayland-client.h>

#include "cosmic-toplevel-info-unstable-v1-client-protocol.h"
#include "cosmic-toplevel-management-unstable-v1-client-protocol.h"
#include "ext-foreign-toplevel-list-v1-client-protocol.h"

namespace {

// the cosmic toplevel info protocol only exposes get_cosmic_toplevel since version 2
constexpr std::uint32_t EXT_FOREIGN_TOPLEVEL_LIST_VERSION = 1;
constexpr std::uint32_t COSMIC_TOPLEVEL_INFO_VERSION = 2;
constexpr std::uint32_t COSMIC_TOPLEVEL_MANAGER_VERSION = 1;

// values of zcosmic_toplelevel_management_capabilities_v1
constexpr std::uint32_t CAPABILITY_CLOSE = 1;
constexpr std::uint32_t CAPABILITY_ACTIVATE = 2;

void registryGlobal(void *data, wl_registry *registry, std::uint32_t name, const char *interface,
                    std::uint32_t version) {
  static_cast<Cosmic::WindowManager *>(data)->handleGlobal(registry, name, interface, version);
}

void registryGlobalRemove(void *, wl_registry *, std::uint32_t) {}

constexpr wl_registry_listener REGISTRY_LISTENER = {.global = registryGlobal,
                                                    .global_remove = registryGlobalRemove};

void extListToplevel(void *data, ext_foreign_toplevel_list_v1 *, ext_foreign_toplevel_handle_v1 *toplevel) {
  static_cast<Cosmic::WindowManager *>(data)->handleToplevel(toplevel);
}

void extListFinished(void *, ext_foreign_toplevel_list_v1 *) {}

constexpr ext_foreign_toplevel_list_v1_listener EXT_LIST_LISTENER = {.toplevel = extListToplevel,
                                                                     .finished = extListFinished};

void extToplevelClosed(void *data, ext_foreign_toplevel_handle_v1 *) {
  static_cast<Cosmic::Window *>(data)->handleClosed();
}

void extToplevelDone(void *data, ext_foreign_toplevel_handle_v1 *) {
  static_cast<Cosmic::Window *>(data)->handleDone();
}

void extToplevelTitle(void *data, ext_foreign_toplevel_handle_v1 *, const char *title) {
  static_cast<Cosmic::Window *>(data)->setTitle(title);
}

void extToplevelAppId(void *data, ext_foreign_toplevel_handle_v1 *, const char *appId) {
  static_cast<Cosmic::Window *>(data)->setAppId(appId);
}

void extToplevelIdentifier(void *data, ext_foreign_toplevel_handle_v1 *, const char *identifier) {
  static_cast<Cosmic::Window *>(data)->setIdentifier(identifier);
}

constexpr ext_foreign_toplevel_handle_v1_listener EXT_TOPLEVEL_LISTENER = {
    .closed = extToplevelClosed,
    .done = extToplevelDone,
    .title = extToplevelTitle,
    .app_id = extToplevelAppId,
    .identifier = extToplevelIdentifier,
};

// the deprecated events are not sent to clients binding version 2, title and app_id come from
// the ext toplevel handle instead
void cosmicToplevelClosed(void *, zcosmic_toplevel_handle_v1 *) {}
void cosmicToplevelDone(void *, zcosmic_toplevel_handle_v1 *) {}
void cosmicToplevelTitle(void *, zcosmic_toplevel_handle_v1 *, const char *) {}
void cosmicToplevelAppId(void *, zcosmic_toplevel_handle_v1 *, const char *) {}
void cosmicToplevelOutputEnter(void *, zcosmic_toplevel_handle_v1 *, wl_output *) {}
void cosmicToplevelOutputLeave(void *, zcosmic_toplevel_handle_v1 *, wl_output *) {}
void cosmicToplevelWorkspaceEnter(void *, zcosmic_toplevel_handle_v1 *, zcosmic_workspace_handle_v1 *) {}
void cosmicToplevelWorkspaceLeave(void *, zcosmic_toplevel_handle_v1 *, zcosmic_workspace_handle_v1 *) {}
void cosmicToplevelExtWorkspaceEnter(void *, zcosmic_toplevel_handle_v1 *, ext_workspace_handle_v1 *) {}
void cosmicToplevelExtWorkspaceLeave(void *, zcosmic_toplevel_handle_v1 *, ext_workspace_handle_v1 *) {}

void cosmicToplevelState(void *data, zcosmic_toplevel_handle_v1 *, wl_array *state) {
  static_cast<Cosmic::Window *>(data)->setState(state);
}

void cosmicToplevelGeometry(void *data, zcosmic_toplevel_handle_v1 *, wl_output *, std::int32_t x,
                            std::int32_t y, std::int32_t width, std::int32_t height) {
  static_cast<Cosmic::Window *>(data)->setGeometry(x, y, width, height);
}

constexpr zcosmic_toplevel_handle_v1_listener COSMIC_TOPLEVEL_LISTENER = {
    .closed = cosmicToplevelClosed,
    .done = cosmicToplevelDone,
    .title = cosmicToplevelTitle,
    .app_id = cosmicToplevelAppId,
    .output_enter = cosmicToplevelOutputEnter,
    .output_leave = cosmicToplevelOutputLeave,
    .workspace_enter = cosmicToplevelWorkspaceEnter,
    .workspace_leave = cosmicToplevelWorkspaceLeave,
    .state = cosmicToplevelState,
    .geometry = cosmicToplevelGeometry,
    .ext_workspace_enter = cosmicToplevelExtWorkspaceEnter,
    .ext_workspace_leave = cosmicToplevelExtWorkspaceLeave,
};

// only sent to clients binding version 1, which we never do
void cosmicInfoToplevel(void *, zcosmic_toplevel_info_v1 *, zcosmic_toplevel_handle_v1 *) {}
void cosmicInfoFinished(void *, zcosmic_toplevel_info_v1 *) {}

void cosmicInfoDone(void *data, zcosmic_toplevel_info_v1 *) {
  static_cast<Cosmic::WindowManager *>(data)->handleInfoDone();
}

constexpr zcosmic_toplevel_info_v1_listener COSMIC_INFO_LISTENER = {
    .toplevel = cosmicInfoToplevel,
    .finished = cosmicInfoFinished,
    .done = cosmicInfoDone,
};

void cosmicManagerCapabilities(void *data, zcosmic_toplevel_manager_v1 *, wl_array *capabilities) {
  static_cast<Cosmic::WindowManager *>(data)->handleCapabilities(capabilities);
}

constexpr zcosmic_toplevel_manager_v1_listener COSMIC_MANAGER_LISTENER = {
    .capabilities = cosmicManagerCapabilities,
};

QString toQString(const char *value) { return value ? QString::fromUtf8(value) : QString(); }

} // namespace

namespace Cosmic {

Window::Window(WindowManager *manager, ext_foreign_toplevel_handle_v1 *foreign,
               zcosmic_toplevel_handle_v1 *cosmic)
    : m_manager(manager), m_foreign(foreign), m_cosmic(cosmic),
      m_id(QString::number(reinterpret_cast<quintptr>(this))) {}

Window::~Window() {
  if (m_cosmic) { zcosmic_toplevel_handle_v1_destroy(m_cosmic); }
  if (m_foreign) { ext_foreign_toplevel_handle_v1_destroy(m_foreign); }
}

void Window::setIdentifier(const char *identifier) {
  if (!identifier || !*identifier) return;
  m_id = toQString(identifier);
}

void Window::setTitle(const char *title) { m_title = toQString(title); }

void Window::setAppId(const char *appId) { m_appId = toQString(appId); }

void Window::setState(wl_array *state) {
  if (!state) return;

  auto values =
      std::span(static_cast<const std::uint32_t *>(state->data), state->size / sizeof(std::uint32_t));
  m_pendingState = decodeToplevelState(values);
}

bool Window::applyPendingState() {
  if (m_pendingState == m_state) return false;
  m_state = m_pendingState;
  return true;
}

void Window::setGeometry(std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height) {
  m_bounds = AbstractWindowManager::WindowBounds{.x = x, .y = y, .width = width, .height = height};
}

void Window::handleDone() {
  // Foreign metadata can arrive independently. State changes wait for the cross-window info.done.
  if (m_pendingState == m_state) { emit m_manager->windowsChanged(); }
}

void Window::handleClosed() {
  if (m_closed) return;
  m_closed = true;
  m_manager->handleWindowClosed(this);
}

WindowManager::~WindowManager() {
  m_windows.clear();
  m_lastClosed.reset();

  if (m_manager) { zcosmic_toplevel_manager_v1_destroy(m_manager); }
  if (m_list) {
    ext_foreign_toplevel_list_v1_stop(m_list);
    ext_foreign_toplevel_list_v1_destroy(m_list);
  }
  // the information object has no destroy request, it is only stopped
  if (m_info) { zcosmic_toplevel_info_v1_stop(m_info); }
  if (m_registry) { wl_registry_destroy(m_registry); }
}

QString WindowManager::id() const { return "cosmic"; }
QString WindowManager::displayName() const { return "COSMIC"; }

AbstractWindowManager::WindowList WindowManager::listWindowsSync() const { return m_windows; }

AbstractWindowManager::WindowPtr WindowManager::getFocusedWindowSync() const {
  for (const auto &window : m_windows) {
    if (auto *cosmicWindow = dynamic_cast<const Window *>(window.get());
        cosmicWindow && cosmicWindow->isActivated()) {
      return window;
    }
  }
  return nullptr;
}

void WindowManager::focusWindowSync(const AbstractWindow &window) const {
  auto it = std::ranges::find_if(m_windows, [&window](const auto &w) { return w.get() == &window; });
  if (it == m_windows.end() || !m_manager || !m_canActivate) return;

  auto *cosmicWindow = dynamic_cast<Window *>(it->get());
  auto *wlSeat = seat();

  if (!cosmicWindow || !cosmicWindow->cosmicHandle() || !wlSeat) return;

  zcosmic_toplevel_manager_v1_activate(m_manager, cosmicWindow->cosmicHandle(), wlSeat);
}

bool WindowManager::closeWindow(const AbstractWindow &window) const {
  auto it = std::ranges::find_if(m_windows, [&window](const auto &w) { return w.get() == &window; });
  if (it == m_windows.end() || !m_manager) return false;

  auto *cosmicWindow = dynamic_cast<Window *>(it->get());

  if (!cosmicWindow || !cosmicWindow->cosmicHandle()) return false;

  zcosmic_toplevel_manager_v1_close(m_manager, cosmicWindow->cosmicHandle());
  return true;
}

bool WindowManager::isActivatable() const {
  return Environment::isWaylandSession() && Environment::isCosmicDesktop();
}

bool WindowManager::ping() const { return m_list && m_info && m_manager; }

void WindowManager::start() {
  auto *app = qApp->nativeInterface<QNativeInterface::QWaylandApplication>();

  if (!app) return;

  auto *display = app->display();

  m_seat = app->seat();
  m_registry = wl_display_get_registry(display);
  wl_registry_add_listener(m_registry, &REGISTRY_LISTENER, this);

  wl_display_roundtrip(display); // bind globals
  wl_display_roundtrip(display); // initial toplevels and their cosmic handles
}

wl_seat *WindowManager::seat() const {
  if (m_seat) return m_seat;
  auto *app = qApp->nativeInterface<QNativeInterface::QWaylandApplication>();
  return app ? app->seat() : nullptr;
}

void WindowManager::handleGlobal(wl_registry *registry, std::uint32_t name, const char *interface,
                                 std::uint32_t version) {
  if (std::strcmp(interface, ext_foreign_toplevel_list_v1_interface.name) == 0) {
    m_list = static_cast<ext_foreign_toplevel_list_v1 *>(
        wl_registry_bind(registry, name, &ext_foreign_toplevel_list_v1_interface,
                         std::min(EXT_FOREIGN_TOPLEVEL_LIST_VERSION, version)));
    ext_foreign_toplevel_list_v1_add_listener(m_list, &EXT_LIST_LISTENER, this);
  } else if (std::strcmp(interface, zcosmic_toplevel_info_v1_interface.name) == 0) {
    auto version2 = std::min(COSMIC_TOPLEVEL_INFO_VERSION, version);
    m_info = static_cast<zcosmic_toplevel_info_v1 *>(
        wl_registry_bind(registry, name, &zcosmic_toplevel_info_v1_interface, version2));
    m_infoSupportsToplevels = version2 >= COSMIC_TOPLEVEL_INFO_VERSION;
    zcosmic_toplevel_info_v1_add_listener(m_info, &COSMIC_INFO_LISTENER, this);
  } else if (std::strcmp(interface, zcosmic_toplevel_manager_v1_interface.name) == 0) {
    m_manager = static_cast<zcosmic_toplevel_manager_v1 *>(
        wl_registry_bind(registry, name, &zcosmic_toplevel_manager_v1_interface,
                         std::min(COSMIC_TOPLEVEL_MANAGER_VERSION, version)));
    zcosmic_toplevel_manager_v1_add_listener(m_manager, &COSMIC_MANAGER_LISTENER, this);
  }
}

void WindowManager::handleToplevel(ext_foreign_toplevel_handle_v1 *toplevel) {
  auto *cosmic = m_info && m_infoSupportsToplevels
                     ? zcosmic_toplevel_info_v1_get_cosmic_toplevel(m_info, toplevel)
                     : nullptr;

  auto window = std::make_shared<Window>(this, toplevel, cosmic);

  ext_foreign_toplevel_handle_v1_add_listener(toplevel, &EXT_TOPLEVEL_LISTENER, window.get());

  if (cosmic) { zcosmic_toplevel_handle_v1_add_listener(cosmic, &COSMIC_TOPLEVEL_LISTENER, window.get()); }

  m_windows.emplace_back(std::move(window));
}

void WindowManager::handleInfoDone() {
  bool activationChanged = false;
  bool statesChanged = false;

  for (const auto &window : m_windows) {
    auto *cosmicWindow = dynamic_cast<Window *>(window.get());
    if (!cosmicWindow) continue;

    bool const wasActive = cosmicWindow->isActivated();
    if (!cosmicWindow->applyPendingState()) continue;

    statesChanged = true;
    activationChanged |= wasActive != cosmicWindow->isActivated();
  }

  if (activationChanged) { emit focusChanged(); }
  if (statesChanged) { emit windowsChanged(); }
}

void WindowManager::handleCapabilities(wl_array *capabilities) {
  if (!capabilities) return;

  auto values = std::span(static_cast<const std::uint32_t *>(capabilities->data),
                          capabilities->size / sizeof(std::uint32_t));

  bool const canClose = std::ranges::contains(values, CAPABILITY_CLOSE);
  m_canActivate = std::ranges::contains(values, CAPABILITY_ACTIVATE);

  for (const auto &window : m_windows) {
    if (auto *cosmicWindow = dynamic_cast<Window *>(window.get())) { cosmicWindow->setCanClose(canClose); }
  }
}

void WindowManager::handleWindowClosed(Window *window) {
  auto it = std::ranges::find_if(m_windows, [window](const auto &w) { return w.get() == window; });

  if (it == m_windows.end()) return;

  // the window is being torn down from one of its own callbacks: keep it alive until the next
  // close so that we never destroy it while it is still on the stack
  m_lastClosed = std::move(*it);
  m_windows.erase(it);
  emit windowsChanged();
}

} // namespace Cosmic
