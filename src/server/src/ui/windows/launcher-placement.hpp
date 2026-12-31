#pragma once
#include <QPoint>
#include <QRect>
#include <QSize>

class QScreen;

// coordinates are global for a launcher window, surface-local inside the Linux zone
class LauncherPlacement {
public:
  virtual ~LauncherPlacement() = default;

  virtual QPoint pointer() const = 0;
  virtual QScreen *pointerScreen() const = 0;
  // saved positions and drag guides are relative to its top-left
  virtual QRect screenRect(QScreen *screen) const = 0;
  virtual QRect availableRect(QScreen *screen) const = 0;
  // a restored launcher must be partly visible in it
  virtual QRect reachableRect(QScreen *screen) const = 0;
  virtual QPoint defaultPosition(QScreen *screen, int expandedHeight) const = 0;

  virtual QPoint position() const = 0;
  virtual QSize size() const = 0;
  // returns the position actually applied
  virtual QPoint setPosition(QPoint pos) = 0;
};
