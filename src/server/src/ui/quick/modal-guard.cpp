#include "ui/quick/modal-guard.hpp"
#include <QObject>
#include <QQuickItem>

void ModalGuard::block(QQuickItem *overlay) {
  if (!overlay) return;
  auto it = m_depth.find(overlay);
  if (it == m_depth.end()) {
    // If the popup is destroyed while open, onVisibleChanged(false) never fires
    // and the block would linger, leaving the window content disabled. Drop the
    // entry on destruction; unblock() then restores the content.
    connect(overlay, &QObject::destroyed, this, [this, overlay]() { unblock(overlay); });
    it = m_depth.emplace(overlay, 0).first;
  }
  if (++it->second == 1) setContentEnabled(overlay, false);
}

void ModalGuard::unblock(QQuickItem *overlay) {
  if (!overlay) return;
  const auto it = m_depth.find(overlay);
  if (it == m_depth.end()) return;
  if (--it->second > 0) return;
  m_depth.erase(it);
  setContentEnabled(overlay, true);
}

void ModalGuard::setContentEnabled(QQuickItem *overlay, bool enabled) {
  auto *host = overlay->parentItem();
  if (!host) return;
  for (auto *child : host->childItems()) {
    if (child != overlay) child->setEnabled(enabled);
  }
}
