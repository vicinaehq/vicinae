#include "extension/views/deferred-actions-loader.hpp"
#include <chrono>
#include <ranges>

// how long the panel of the previous item stays up while the one of the selected item loads
static constexpr std::chrono::milliseconds PENDING_TIMEOUT(300);

DeferredActionsLoader::DeferredActionsLoader(QObject *parent) : QObject(parent) {
  m_timeout.setSingleShot(true);
  m_timeout.setInterval(PENDING_TIMEOUT);
  connect(&m_timeout, &QTimer::timeout, this, [this] {
    emit timedOut();
    setPending(false);
  });
}

void DeferredActionsLoader::sync(const DeferredActions *selected, Panels near, Panels far) {
  std::vector<std::string> mount;
  std::unordered_set<std::string> kept;
  const auto isRequested = [&](const DeferredActions &panel) {
    return panel.mounted || m_requested.contains(panel.handler);
  };

  for (const auto *panel : near) {
    if (!isRequested(*panel)) mount.emplace_back(panel->handler);
    kept.insert(panel->handler);
  }

  for (const auto *panel : far) {
    if (isRequested(*panel)) kept.insert(panel->handler);
  }

  const auto release =
      m_requested | std::views::filter([&](const std::string &handler) { return !kept.contains(handler); }) |
      std::ranges::to<std::vector>();
  m_requested = std::move(kept);

  if (!mount.empty() || !release.empty()) emit requested(mount, release);

  setPending(selected && !selected->mounted);
}

void DeferredActionsLoader::setPending(bool pending) {
  if (pending) {
    m_timeout.start();
  } else {
    m_timeout.stop();
  }

  if (m_pending == pending) return;
  m_pending = pending;
  emit pendingChanged();
}
