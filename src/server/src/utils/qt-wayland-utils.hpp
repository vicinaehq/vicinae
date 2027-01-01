#pragma once
#include <QGuiApplication>
#include "environment.hpp"
#include <qwindow.h>
#include <QRegion>
#include <cmath>
#include <wayland-client-protocol.h>
#include <qpa/qplatformnativeinterface.h>

namespace QtWaylandUtils {
struct ScopedRegion {
  explicit ScopedRegion(wl_region *region) : m_region(region) {}
  ~ScopedRegion() {
    if (m_region) wl_region_destroy(m_region);
  }

  operator wl_region *() const { return m_region; }

  wl_region *m_region;
};

inline wl_surface *getWindowSurface(QWindow *win) {
  if (!Environment::isWaylandSession()) return nullptr;
  auto iface = qApp->platformNativeInterface();
  return static_cast<wl_surface *>(iface->nativeResourceForWindow("surface", win));
}

// Pushes pending requests (e.g. a surface unmap) to the compositor right away instead of letting
// them sit in the client buffer until the next event loop iteration.
inline void flushDisplay() {
  if (!Environment::isWaylandSession()) return;
  if (auto *wayland = qApp->nativeInterface<QNativeInterface::QWaylandApplication>()) {
    wl_display_flush(wayland->display());
  }
}

inline QRegion roundedRegion(QRect rect, int radius) {
  QRegion region(rect);
  const int x0 = rect.x();
  const int y0 = rect.y();
  const int w = rect.width();
  const int h = rect.height();
  const int r = radius;

  for (int i = 0; i < r; i++) {
    int cut = r - static_cast<int>(std::sqrt(static_cast<double>((r * r) - ((r - i) * (r - i)))));

    if (cut <= 0) continue;

    region -= QRect(x0, y0 + i, cut, 1);
    region -= QRect(x0 + w - cut, y0 + i, cut, 1);
    region -= QRect(x0, y0 + h - 1 - i, cut, 1);
    region -= QRect(x0 + w - cut, y0 + h - 1 - i, cut, 1);
  }

  return region;
}

inline ScopedRegion createRegion(const QRegion &region) {
  auto wayland = qApp->nativeInterface<QNativeInterface::QWaylandApplication>();
  const auto wlregion = wl_compositor_create_region(wayland->compositor());
  for (const QRect &rect : region)
    wl_region_add(wlregion, rect.x(), rect.y(), rect.width(), rect.height());
  return ScopedRegion(wlregion);
}

}; // namespace QtWaylandUtils
