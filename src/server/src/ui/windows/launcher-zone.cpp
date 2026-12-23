#include "ui/windows/launcher-zone.hpp"
#include <QMouseEvent>
#include <QQuickWindow>
#include <algorithm>

LauncherZonePlacement::LauncherZonePlacement(QQuickWindow *window) : QObject(window), m_window(window) {
  m_window->installEventFilter(this);
  // Qt keeps the wl_surface of a hidden window and gives it a new layer surface on the next show. A
  // reused surface isn't told again which output it is on, and muffin refuses to make it a layer
  // surface twice, so get a new one per show.
  connect(m_window, &QWindow::visibleChanged, this, [this](bool visible) {
    if (!visible) m_window->destroy();
  });
}

QScreen *LauncherZonePlacement::pointerScreen() const { return m_window->screen(); }

QRect LauncherZonePlacement::screenRect(QScreen *screen) const {
  if (screen != m_window->screen()) return {};
  return {QPoint(), m_window->size()};
}

QPoint LauncherZonePlacement::defaultPosition(QScreen *screen, int expandedHeight) const {
  const QRect zone = screenRect(screen);
  return {(zone.width() - size().width()) / 2, (zone.height() - expandedHeight) / 2};
}

QPoint LauncherZonePlacement::position() const { return m_window->property("launcherPosition").toPoint(); }

QSize LauncherZonePlacement::size() const { return m_window->property("launcherSize").toSize(); }

QPoint LauncherZonePlacement::setPosition(QPoint pos) {
  const QSize free = m_window->size() - size();
  pos.setX(std::clamp(pos.x(), 0, std::max(0, free.width())));
  pos.setY(std::clamp(pos.y(), 0, std::max(0, free.height())));
  m_window->setProperty("launcherPosition", QPointF(pos));
  return pos;
}

bool LauncherZonePlacement::eventFilter(QObject *obj, QEvent *event) {
  switch (event->type()) {
  case QEvent::MouseButtonPress:
  case QEvent::MouseMove:
  case QEvent::MouseButtonRelease:
    m_pointer = static_cast<QMouseEvent *>(event)->position().toPoint(); // NOLINT
    break;
  default:
    break;
  }
  return QObject::eventFilter(obj, event);
}
