#pragma once
#include <QObject>
#include <QPoint>
#include <QPointF>
#include <QtQml/qqmlregistration.h>

class HoverActivation : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_SINGLETON
  Q_PROPERTY(bool active READ active NOTIFY activeChanged)

public:
  explicit HoverActivation(QObject *parent = nullptr);

  bool active() const { return m_active; }

  Q_INVOKABLE void reset();

  /// Records the pointer position (in window/global coordinates) and returns true if it differs from the
  /// previously recorded one. Used to tell real mouse movement apart from items moving under a stationary
  /// cursor (keyboard navigation, scrolling), so that selection only follows the mouse when it is actually moved.
  Q_INVOKABLE bool pointerMoved(double x, double y);
signals:
  void activeChanged();

protected:
  bool eventFilter(QObject *watched, QEvent *event) override;

private:
  void setActive(bool active);

  bool m_active = false;
  QPoint m_anchor;
  QPointF m_lastPointer;
  bool m_hasPointer = false;
};
