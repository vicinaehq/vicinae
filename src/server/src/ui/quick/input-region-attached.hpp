#pragma once
#include <QList>
#include <QObject>
#include <QPointer>
#include <QRect>
#include <QWindow>
#include <qqmlregistration.h>

class QQuickItem;
class QQuickWindow;

class InputRegionAttached : public QObject {
  Q_OBJECT
  Q_PROPERTY(QList<QRect> rects READ rects WRITE setRects NOTIFY rectsChanged)

public:
  explicit InputRegionAttached(QObject *parent);

  QList<QRect> rects() const { return m_rects; }
  void setRects(const QList<QRect> &value);

signals:
  void rectsChanged();

private:
  void onWindowChanged(QQuickWindow *window);
  void apply();

  QPointer<QWindow> m_window;
  QList<QRect> m_rects;
};

class InputRegion : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(InputRegion)
  QML_UNCREATABLE("")
  QML_ATTACHED(InputRegionAttached)

public:
  static InputRegionAttached *qmlAttachedProperties(QObject *object) {
    return new InputRegionAttached(object);
  }
};
