#pragma once
#include <cstdint>
#include <memory>
#include <optional>
#include <vector>
#include "cosmic-toplevel-state.hpp"
#include "services/window-manager/abstract-wayland-window-manager.hpp"

struct wl_array;
struct wl_display;
struct wl_registry;
struct wl_seat;
struct ext_foreign_toplevel_handle_v1;
struct ext_foreign_toplevel_list_v1;
struct zcosmic_toplevel_handle_v1;
struct zcosmic_toplevel_info_v1;
struct zcosmic_toplevel_manager_v1;

namespace Cosmic {

class WindowManager;

class Window : public AbstractWindowManager::AbstractWindow {
public:
  Window(WindowManager *manager, struct ext_foreign_toplevel_handle_v1 *foreign,
         struct zcosmic_toplevel_handle_v1 *cosmic);
  ~Window() override;

  QString id() const override { return m_id; }
  QString title() const override { return m_title; }
  QString wmClass() const override { return m_appId; }
  std::optional<AbstractWindowManager::WindowBounds> bounds() const override { return m_bounds; }
  bool fullScreen() const override { return m_state.fullscreen; }
  bool sticky() const override { return m_state.sticky; }
  bool canClose() const override { return m_canClose; }

  bool isActivated() const { return m_state.activated; }
  struct zcosmic_toplevel_handle_v1 *cosmicHandle() const { return m_cosmic; }

  void setIdentifier(const char *identifier);
  void setTitle(const char *title);
  void setAppId(const char *appId);
  void setState(struct wl_array *state);
  bool applyPendingState();
  void setGeometry(std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height);
  void setCanClose(bool canClose) { m_canClose = canClose; }
  void handleDone();
  void handleClosed();

private:
  WindowManager *m_manager;
  struct ext_foreign_toplevel_handle_v1 *m_foreign;
  struct zcosmic_toplevel_handle_v1 *m_cosmic;
  QString m_id;
  QString m_title;
  QString m_appId;
  ToplevelState m_state;
  ToplevelState m_pendingState;
  std::optional<AbstractWindowManager::WindowBounds> m_bounds;
  bool m_canClose = true;
  bool m_closed = false;
};

class WindowManager : public AbstractWaylandWindowManager {
public:
  WindowManager() = default;
  ~WindowManager() override;

  QString id() const override;
  QString displayName() const override;

  WindowList listWindowsSync() const override;
  WindowPtr getFocusedWindowSync() const override;
  bool supportsFocusTracking() const override { return m_list && m_infoSupportsToplevels; }
  bool supportsFocusHandoffDetection() const override { return supportsFocusTracking(); }
  void focusWindowSync(const AbstractWindow &window) const override;
  bool closeWindow(const AbstractWindow &window) const override;

  bool isActivatable() const override;
  bool ping() const override;
  void start() override;

  // wayland protocol event entry points
  void handleGlobal(struct wl_registry *registry, std::uint32_t name, const char *interface,
                    std::uint32_t version);
  void handleToplevel(struct ext_foreign_toplevel_handle_v1 *toplevel);
  void handleInfoDone();
  void handleCapabilities(struct wl_array *capabilities);
  void handleWindowClosed(Window *window);

private:
  struct wl_seat *seat() const;

  WindowList m_windows;
  // keeps the most recently closed window alive until the next close, as it is destroyed
  // from within its own protocol callback
  WindowPtr m_lastClosed;
  struct wl_registry *m_registry = nullptr;
  struct wl_seat *m_seat = nullptr;
  struct ext_foreign_toplevel_list_v1 *m_list = nullptr;
  struct zcosmic_toplevel_info_v1 *m_info = nullptr;
  struct zcosmic_toplevel_manager_v1 *m_manager = nullptr;
  bool m_infoSupportsToplevels = false;
  bool m_canActivate = true;
};

} // namespace Cosmic
