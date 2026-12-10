#pragma once
#include <QPoint>
#include <QRect>
#include <QSize>

class QScreen;

// Where the launcher sits and how it moves. Pointer, positions and rects share one
// coordinate space: global coordinates when the launcher is its own window,
// surface-local ones when it is drawn inside the Linux layer-shell zone.
class LauncherPlacement {
public:
  virtual ~LauncherPlacement() = default;

  virtual QPoint pointer() const = 0;
  virtual QScreen *pointerScreen() const = 0;
  // saved positions and drag guides are relative to its top-left
  virtual QRect screenRect(QScreen *screen) const = 0;
  // the area drag snapping aligns the launcher to
  virtual QRect availableRect(QScreen *screen) const = 0;
  // a restored launcher must be partly visible in it
  virtual QRect reachableRect(QScreen *screen) const = 0;
  virtual QPoint defaultPosition(QScreen *screen, int expandedHeight) const = 0;

  virtual QPoint position() const = 0;
  virtual QSize size() const = 0;
  // returns the position actually applied
  virtual QPoint setPosition(QPoint pos) = 0;
};
