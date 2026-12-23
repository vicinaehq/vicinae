#pragma once
#include <QtGlobal>
#include <qguiapplication.h>
#ifndef Q_OS_WIN
#include "xdgpp/env/env.hpp"
#endif
#include <QString>
#include <QGuiApplication>
#include <QProcess>
#include <QProcessEnvironment>
#include <QStandardPaths>
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <qtenvironmentvariables.h>

#ifdef Q_OS_LINUX
#include "internal/wayland/layer-shell.hpp"
#endif
#ifdef Q_OS_WIN
#include "utils/win-chassis.hpp"
#endif

namespace Environment {

#ifdef Q_OS_WIN
inline std::vector<std::string> platformDesktopNames() { return {"explorer"}; }
inline std::vector<std::filesystem::path> platformDataDirs() { return {}; }
#else
inline auto platformDesktopNames() { return xdgpp::currentDesktop(); }
inline auto platformDataDirs() { return xdgpp::dataDirs(); }
#endif

inline bool isGnomeEnvironment() {
  const QString desktop = qgetenv("XDG_CURRENT_DESKTOP");
  const QString session = qgetenv("GDMSESSION");
  return desktop.contains("GNOME", Qt::CaseInsensitive) || session.contains("gnome", Qt::CaseInsensitive);
}

inline bool isWaylandSession() {
  const auto platform = QGuiApplication::platformName();
  return platform == "wayland" || platform == "wayland-egl";
}

inline bool isX11() { return QGuiApplication::platformName() == "xcb"; }

inline bool supportsArbitraryWindowPlacement() { return !isWaylandSession(); }

/**
 * Detects if running in wlroots-based compositor (Hyprland, Sway, etc.)
 */
inline bool isWlrootsCompositor() {
  const QString desktop = qgetenv("XDG_CURRENT_DESKTOP");
  return desktop.contains("Hyprland", Qt::CaseInsensitive) || desktop.contains("sway", Qt::CaseInsensitive) ||
         desktop.contains("river", Qt::CaseInsensitive);
}

static inline bool containsIgnoreCase(const std::vector<std::string> &desktops, std::string_view str) {
  return std::ranges::any_of(desktops, [&](auto &desktop) {
    return std::ranges::equal(desktop, str, [](auto &&a, auto &&b) {
      return std::tolower(static_cast<unsigned char>(a)) == std::tolower(static_cast<unsigned char>(b));
    });
  });
}

inline bool isCosmicDesktop() { return containsIgnoreCase(platformDesktopNames(), "cosmic"); }
inline bool isNiriCompositor() { return containsIgnoreCase(platformDesktopNames(), "niri"); }
inline bool isHyprlandCompositor() { return containsIgnoreCase(platformDesktopNames(), "Hyprland"); }
inline bool isPlasmaDesktop() { return containsIgnoreCase(platformDesktopNames(), "kde"); }
inline bool isWaylandPlasmaDesktop() { return isWaylandSession() && isPlasmaDesktop(); }
inline bool isGnomeDesktop() { return containsIgnoreCase(platformDesktopNames(), "gnome"); }
inline bool isCinnamonDesktop() {
  // "X-Cinnamon" is the pre-spec value (used by Linux Mint); "Cinnamon" is the registered one.
  return containsIgnoreCase(platformDesktopNames(), "x-cinnamon") ||
         containsIgnoreCase(platformDesktopNames(), "cinnamon");
}
inline bool isMateDesktop() { return containsIgnoreCase(platformDesktopNames(), "mate"); }
inline bool isXfceDesktop() { return containsIgnoreCase(platformDesktopNames(), "xfce"); }

// used mostly to exclude cosmic which's implementation is currently broken
inline bool isLayerShellSupported() {
#ifndef WAYLAND_LAYER_SHELL
  return false;
#elifdef Q_OS_LINUX
  return Wayland::hasLayerShell() && !isCosmicDesktop();
#else
  return false;
#endif
}

// Qt keeps the wl_surface of a hidden window and requests a new layer surface for it when the window
// is shown again. Muffin never lets a wl_surface become a layer surface twice and answers with a fatal
// protocol error, so there a window has to come back with a new wl_surface.
inline bool layerShellAllowsSurfaceReuse() { return !isCinnamonDesktop(); }

inline bool isHudSupported() {
#if defined(Q_OS_MACOS) || defined(Q_OS_WIN)
  return true;
#else
  // if layer shell is not supported, there doesn't seem to be an easy way for us to create
  // a window that doesn't steal focus.
  return isLayerShellSupported();
#endif
}

inline bool isHudDisabled() { return std::getenv("VICINAE_DISABLE_HUD") || !isHudSupported(); }

/**
 * Optional override of the `node` executable to use to spawn the
 * extension manager.
 */
inline std::optional<std::filesystem::path> nodeBinaryOverride() {
  if (auto bin = getenv("VICINAE_NODE_BIN")) return bin;
  return std::nullopt;
}

inline QStringList fallbackIconSearchPaths() {
  QStringList list;
#ifndef Q_OS_WIN
  // Includes XDG_DATA_HOME so unthemed icons like $XDG_DATA_HOME/icons/foo.png resolve.
  auto dirs = xdgpp::commonDataDirs();

  list.reserve(dirs.size() * 2);

  for (const auto &dir : dirs) {
    list << QString::fromStdString((dir / "pixmaps").string());
  }

  for (const auto &dir : dirs) {
    list << QString::fromStdString((dir / "icons").string());
  }
#endif
  return list;
}

/**
 * Adds every XDG icons dir, even missing ones: Qt drops the dirs that don't exist yet, which would
 * hide those created later, such as the flatpak exports after a first install.
 */
inline QStringList withXdgIconDirs(QStringList paths) {
#ifndef Q_OS_WIN
  for (const auto &dir : xdgpp::commonDataDirs()) {
    QString path = QString::fromStdString((dir / "icons").lexically_normal().string());
    if (!paths.contains(path)) paths << std::move(path);
  }
#endif
  return paths;
}

inline QString vicinaeApiBaseUrl() {
  if (const char *url = getenv("VICINAE_API_URL")) { return url; }
  return "https://api.vicinae.com/v1";
}

inline QString updateFeedUrl() {
  if (const char *url = getenv("VICINAE_UPDATE_FEED_URL")) { return url; }
  return "https://api.github.com/repos/vicinaehq/vicinae/releases/latest";
}

inline std::optional<std::string> updateVersionOverride() {
  if (const char *version = getenv("VICINAE_UPDATE_FORCE_VERSION")) { return version; }
  return std::nullopt;
}

/**
 * Disables automatic exchange rate refreshes (on backend start and periodic).
 * Rates can still be refreshed manually from the calculator extension.
 */
inline bool isAutoRateRefreshDisabled() { return getenv("VICINAE_DISABLE_AUTO_RATE_REFRESH"); }

/**
 * Gets human-readable environment description
 */
inline QString getEnvironmentDescription() {
#if defined(Q_OS_MACOS)
  return QStringLiteral("Aqua");
#elif defined(Q_OS_WIN)
  return QStringLiteral("Explorer");
#else
  QString desc;
  const QString desktop = qgetenv("XDG_CURRENT_DESKTOP");

  if (!desktop.isEmpty()) {
    desc = desktop;
  } else if (isGnomeEnvironment()) {
    desc = "GNOME";
  } else if (isWlrootsCompositor()) {
    desc = "wlroots";
  }

  if (isWaylandSession()) {
    desc += "/Wayland";
  } else {
    desc += "/X11";
  }

  return desc;
#endif
}

inline std::string chassisType() {
#ifdef Q_OS_WIN
  return vicinae::win::chassisType();
#else
  std::ifstream file("/sys/class/dmi/id/chassis_type");
  if (!file.is_open()) return "unknown";

  int type = 0;
  file >> type;

  switch (type) {
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
    return "desktop";
  case 8:
  case 9:
  case 10:
  case 14:
  case 11:
  case 12:
  case 13:
  case 30:
  case 31:
  case 32:
    return "laptop";
  default:
    return "other";
  }
#endif
}

inline std::optional<QString> detectAppLauncher() {
#ifdef Q_OS_LINUX
  static const std::optional<QString> detected = []() -> std::optional<QString> {
    QProcess proc;
    proc.start("uwsm", {"check", "is-active"});
    if (!proc.waitForFinished(1000) || proc.exitCode() != 0) return std::nullopt;
    if (!QStandardPaths::findExecutable("uwsm-app").isEmpty()) return "uwsm-app --";
    return "uwsm app --";
  }();
  return detected;
#else
  return std::nullopt;
#endif
}

} // namespace Environment
