#include <QTimer>
#include <algorithm>
#include <iterator>
#include <utility>
#include "services/screenshots/screenshot-service.hpp"

#ifdef Q_OS_MACOS
#include "services/screenshots/macos/macos-screenshot-provider.hpp"
#endif

ScreenshotService::ScreenshotService(QObject *parent) : QObject(parent) {
#ifdef Q_OS_MACOS
  m_provider = new MacosScreenshotProvider(this);
#endif
  if (!m_provider) return;

  connect(m_provider, &AbstractScreenshotProvider::partial, this,
          [this](std::vector<Screenshot> items) { mergeItems(std::move(items)); });
  connect(m_provider, &AbstractScreenshotProvider::directoryScanned, this,
          [this](const std::filesystem::path &directory, std::vector<Screenshot> items) {
            replaceDirectory(directory, std::move(items));
          });
  connect(m_provider, &AbstractScreenshotProvider::refreshed, this, [this](ScreenshotResult result) {
    m_result.error = std::move(result.error);
    setItems(std::move(result.items));
    m_loading = false;
    emit loadingChanged();
    emit refreshed();
    if (std::exchange(m_refreshPending, false)) refresh();
  });

  QTimer::singleShot(0, m_provider, &AbstractScreenshotProvider::scanDirectory);
}

void ScreenshotService::refresh() {
  if (!m_provider) return;
  if (m_loading) {
    m_refreshPending = true;
    return;
  }
  m_loading = true;
  emit loadingChanged();
  m_provider->refresh();
}

void ScreenshotService::setItems(std::vector<Screenshot> items) {
  sortNewestFirst(items);
  if (items == m_result.items) return;
  m_result.items = std::move(items);
  emit itemsChanged();
}

void ScreenshotService::mergeItems(std::vector<Screenshot> items) {
  auto merged = m_result.items;
  merged.reserve(merged.size() + items.size());
  for (auto &item : items) {
    const auto existing = std::ranges::find(merged, item.path, &Screenshot::path);
    if (existing != merged.end()) {
      *existing = std::move(item);
    } else {
      merged.emplace_back(std::move(item));
    }
  }
  setItems(std::move(merged));
}

void ScreenshotService::replaceDirectory(const std::filesystem::path &directory,
                                         std::vector<Screenshot> items) {
  auto merged = m_result.items;
  std::erase_if(merged, [&](const Screenshot &item) { return item.path.parent_path() == directory; });
  merged.reserve(merged.size() + items.size());
  std::ranges::move(items, std::back_inserter(merged));
  setItems(std::move(merged));
}
