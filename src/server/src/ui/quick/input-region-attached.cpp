#include "ui/quick/input-region-attached.hpp"
#include <QQuickItem>
#include <QQuickWindow>
#include <QRegion>

InputRegionAttached::InputRegionAttached(QObject *parent) : QObject(parent) {
  if (auto *window = qobject_cast<QQuickWindow *>(parent)) {
    onWindowChanged(window);
  } else if (const auto *item = qobject_cast<QQuickItem *>(parent)) {
    connect(item, &QQuickItem::windowChanged, this, &InputRegionAttached::onWindowChanged);
    onWindowChanged(item->window());
  }
}

void InputRegionAttached::setRects(const QList<QRect> &value) {
  if (m_rects == value) return;
  m_rects = value;
  emit rectsChanged();
  apply();
}

void InputRegionAttached::onWindowChanged(QQuickWindow *window) {
  m_window = window;
  apply();
}

void InputRegionAttached::apply() {
  if (!m_window) return;
  QRegion region;
  for (const QRect &rect : std::as_const(m_rects))
    region += rect;
  m_window->setMask(region);
}
