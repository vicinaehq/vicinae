#include "window-manager.hpp"
#include <algorithm>
#include <QCoreApplication>
#include <QGuiApplication>
#include <qnamespace.h>
#include <ranges>
#include "dummy-window-manager.hpp"
#include "services/app-service/app-service.hpp"
#include "services/window-manager/abstract-window-manager.hpp"
#include "vicinae.hpp"
#ifdef Q_OS_LINUX
#include "hyprland/hyprland.hpp"
#include "gnome/gnome-window-manager.hpp"
#include "services/window-manager/kde/kde-window-manager.hpp"
#include "niri/niri.hpp"
#include "mango/mango.hpp"
#include "x11/x11-window-manager.hpp"
#include "cosmic/cosmic.hpp"
#include "wayland/wayland.hpp"
#endif
#ifdef Q_OS_MACOS
#include "macos/macos-window-manager.hpp"
#endif
#ifdef Q_OS_WIN
#include "windows/windows-window-manager.hpp"
#endif

std::vector<std::unique_ptr<AbstractWindowManager>> WindowManager::createCandidates() {
  // XXX - For all new window managers, it is needed to add it to this vector
  std::vector<std::unique_ptr<AbstractWindowManager>> candidates;

#ifdef Q_OS_LINUX
  candidates.emplace_back(std::make_unique<HyprlandWindowManager>());
  candidates.emplace_back(std::make_unique<GnomeWindowManager>());
  candidates.emplace_back(std::make_unique<KDE::WindowManager>());
  candidates.emplace_back(std::make_unique<X11WindowManager>());
  candidates.emplace_back(std::make_unique<Niri::WindowManager>());
  candidates.emplace_back(std::make_unique<Mango::WindowManager>());
  candidates.emplace_back(std::make_unique<Cosmic::WindowManager>());

  // this implementation is good enough for most standalone wayland compositors
  candidates.emplace_back(std::make_unique<WaylandWindowManager>());
#endif

#ifdef Q_OS_MACOS
  candidates.emplace_back(std::make_unique<MacosWindowManager>());
#endif

#ifdef Q_OS_WIN
  candidates.emplace_back(std::make_unique<Win::WindowManager>());
#endif

  return candidates;
}

std::unique_ptr<AbstractWindowManager> WindowManager::createProvider() {
  for (auto &candidate : createCandidates()) {
    if (candidate->isActivatable()) {
      candidate->start();
      return std::move(candidate);
    }
  }

  return std::make_unique<DummyWindowManager>();
}

AbstractWindowManager *WindowManager::provider() const { return m_provider.get(); }

AbstractWindowManager::WindowList WindowManager::listWindowsSync() { return m_provider->listWindowsSync(); }

namespace {

bool isOwnWindow(const AbstractWindowManager::AbstractWindow &win) {
  if (auto pid = win.pid()) return *pid == QCoreApplication::applicationPid();
  return win.wmClass().compare(Omnicast::APP_ID, Qt::CaseInsensitive) == 0;
}

} // namespace

AbstractWindowManager::WindowPtr WindowManager::getFocusedWindow() {
  if (m_provider->supportsFrontmostWindow()) return m_provider->getFrontmostWindowSync();

  auto win = m_provider->getFocusedWindowSync();
  if (win) return isOwnWindow(*win) ? rememberedWindow() : win;
  return QGuiApplication::focusWindow() ? rememberedWindow() : nullptr;
}

AbstractWindowManager::WindowPtr WindowManager::focusedForeignWindow() const {
  auto win = m_provider->getFocusedWindowSync();
  if (win && isOwnWindow(*win)) return nullptr;
  return win;
}

AbstractWindowManager::WindowPtr WindowManager::rememberedWindow() {
  if (m_lastFocusedWindow && !isOnActiveWorkspace(*m_lastFocusedWindow)) m_lastFocusedWindow.reset();
  return m_lastFocusedWindow;
}

void WindowManager::updateFocusMemory() {
  if (m_provider->supportsFrontmostWindow()) return;

  auto win = m_provider->getFocusedWindowSync();
  if (win) {
    if (!isOwnWindow(*win)) m_lastFocusedWindow = win;
    return;
  }
  if (!QGuiApplication::focusWindow()) m_lastFocusedWindow.reset();
}

const AbstractWindowManager::AbstractWindow *WindowManager::findWindowById(const QString &id) {
  auto pred = [&](auto &&win) { return win->id() == id; };
  if (auto it = std::ranges::find_if(m_windows, pred); it != m_windows.end()) { return it->get(); }
  return nullptr;
}

const AbstractWindowManager::WindowList &WindowManager::listWindows() const { return m_windows; }

AbstractWindowManager::WorkspacePtr WindowManager::findWorkspaceById(const QString &id) {
  if (!m_workspaces) {
    m_workspaces =
        m_provider->hasWorkspaces() ? m_provider->listWorkspaces() : AbstractWindowManager::WorkspaceList{};
  }

  auto pred = [&](auto &&ws) { return ws->id() == id; };
  if (auto it = std::ranges::find_if(*m_workspaces, pred); it != m_workspaces->end()) { return *it; }
  return nullptr;
}

bool WindowManager::isOnActiveWorkspace(const AbstractWindowManager::AbstractWindow &window) const {
  if (!m_provider->hasWorkspaces()) { return true; }

  auto workspaceId = window.workspace();
  if (!workspaceId.has_value() || workspaceId->isEmpty()) { return true; }

  auto active = m_provider->getActiveWorkspace();
  if (!active) { return true; }

  return active->id() == *workspaceId;
}

AbstractWindowManager::WindowList WindowManager::findAppWindows(const AbstractApplication &app) const {
  return m_windows | std::views::filter([&](auto &&win) {
           if (app.matchesWindowClass(win->wmClass())) return true;
           // title fallback for windows whose class doesn't identify any known app
           return app.displayName().compare(win->title(), Qt::CaseInsensitive) == 0 &&
                  !m_appService.findByClass(win->wmClass());
         }) |
         std::ranges::to<std::vector>();
}

void WindowManager::recordPreviousBounds(const QString &windowId,
                                         const AbstractWindowManager::WindowBounds &bounds) {
  m_previousBounds.insert_or_assign(windowId, bounds);
}

std::optional<AbstractWindowManager::WindowBounds>
WindowManager::previousBounds(const QString &windowId) const {
  auto it = m_previousBounds.find(windowId);
  if (it == m_previousBounds.end()) return std::nullopt;
  return it->second;
}

void WindowManager::clearPreviousBounds(const QString &windowId) { m_previousBounds.erase(windowId); }

void WindowManager::updateWindowCache() {
  m_windows = m_provider->listWindowsSync();
  m_workspaces.reset();
  std::erase_if(m_previousBounds,
                [this](const auto &entry) { return findWindowById(entry.first) == nullptr; });
}

bool WindowManager::isCapable() const { return m_provider->id() != "dummy"; }

WindowManager::WindowManager(const AppService &appService) : m_appService(appService) {
  m_provider = createProvider();
  updateWindowCache();
  updateFocusMemory();

  connect(m_provider.get(), &AbstractWindowManager::windowsChanged, this, [this]() {
    updateWindowCache();
    if (m_lastFocusedWindow && !findWindowById(m_lastFocusedWindow->id())) m_lastFocusedWindow.reset();
    emit windowsChanged();
  });

  connect(m_provider.get(), &AbstractWindowManager::focusChanged, this, [this]() {
    updateFocusMemory();
    emit focusChanged();
  });
}
