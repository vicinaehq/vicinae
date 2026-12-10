#pragma once
#include "ui/windows/launcher-placement.hpp"
#include <QObject>

class QQuickWindow;

// The launcher drawn inside a layer-shell surface covering the usable area of one output.
// Positions are surface-local, and moving the launcher moves its item, not the surface.
// The window exposes the item through its `launcherPosition` and `launcherSize` properties.
class LauncherZonePlacement : public QObject, public LauncherPlacement {
public:
  explicit LauncherZonePlacement(QQuickWindow *window);

  QPoint pointer() const override { return m_pointer; }
  QScreen *pointerScreen() const override;
  QRect screenRect(QScreen *screen) const override;
  QRect availableRect(QScreen *screen) const override { return screenRect(screen); }
  QRect reachableRect(QScreen *screen) const override { return screenRect(screen); }
  QPoint defaultPosition(QScreen *screen, int expandedHeight) const override;

  QPoint position() const override;
  QSize size() const override;
  QPoint setPosition(QPoint pos) override;

private:
  bool eventFilter(QObject *obj, QEvent *event) override;

  QQuickWindow *m_window;
  QPoint m_pointer;
};
