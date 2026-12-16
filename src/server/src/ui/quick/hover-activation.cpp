#include "ui/quick/hover-activation.hpp"
#include <QCursor>
#include <QGuiApplication>
#include <QMouseEvent>
#include <QWindow>

HoverActivation::HoverActivation(QObject *parent) : QObject(parent), m_anchor(QCursor::pos()) {
  if (auto *app = qGuiApp) { app->installEventFilter(this); }
}

void HoverActivation::setActive(bool active) {
  if (m_active == active) return;
  m_active = active;
  emit activeChanged();
}

void HoverActivation::reset() {
  m_anchor = QCursor::pos();
  m_hasPointer = false;
  setActive(false);
}

bool HoverActivation::pointerMoved(double x, double y) {
  const QPointF pos(x, y);
  const bool moved = m_hasPointer && (pos - m_lastPointer).manhattanLength() > 0.5;
  m_lastPointer = pos;
  m_hasPointer = true;
  return moved;
}

bool HoverActivation::eventFilter(QObject *watched, QEvent *event) {
  switch (event->type()) {
  case QEvent::MouseMove:
    if (!m_active) {
      auto *me = static_cast<QMouseEvent *>(event); // NOLINT
      if (me->globalPosition().toPoint() != m_anchor) { setActive(true); }
    }
    break;
  case QEvent::Show:
    if (auto *window = qobject_cast<QWindow *>(watched); window && !window->transientParent()) { reset(); }
    break;
  default:
    break;
  }

  return QObject::eventFilter(watched, event);
}
