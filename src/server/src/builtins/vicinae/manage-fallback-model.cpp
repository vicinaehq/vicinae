#include "builtins/vicinae/manage-fallback-model.hpp"
#include "service-registry.hpp"
#include "ui/action-panel/action.hpp"

// --- EnabledFallbackSection ---

void EnabledFallbackSection::sortFiltered() {
  auto fallbackPos = [&](const auto &scored) {
    return std::distance(m_fallbacks.begin(), std::ranges::find(m_fallbacks, m_items[scored.data]));
  };

  std::ranges::stable_sort(m_filtered,
                           [&](const auto &a, const auto &b) { return fallbackPos(a) < fallbackPos(b); });
}

QString EnabledFallbackSection::displayTitle(const RootItemPtr &item) const { return item->title(); }

QString EnabledFallbackSection::displaySubtitle(const RootItemPtr &item) const { return item->subtitle(); }

std::optional<ImageURL> EnabledFallbackSection::displayIcon(const RootItemPtr &item) const {
  return item->iconUrl();
}

std::unique_ptr<ActionPanelState> EnabledFallbackSection::buildActionPanel(const RootItemPtr &item) const {
  auto panel = std::make_unique<ListActionPanelState>();
  auto *section = panel->createSection();

  section->addAction(new StaticAction(tr("Disable fallback"), ImageURL::builtin(BuiltinIcon::Redo),
                                      [id = item->uniqueId()](ApplicationContext *ctx) {
                                        ctx->services->rootItemManager()->disableFallback(id);
                                      }));

  return panel;
}

// --- AvailableFallbackSection ---

QString AvailableFallbackSection::displayTitle(const RootItemPtr &item) const { return item->title(); }

QString AvailableFallbackSection::displaySubtitle(const RootItemPtr &item) const { return item->subtitle(); }

std::optional<ImageURL> AvailableFallbackSection::displayIcon(const RootItemPtr &item) const {
  return item->iconUrl();
}

std::unique_ptr<ActionPanelState> AvailableFallbackSection::buildActionPanel(const RootItemPtr &item) const {
  auto panel = std::make_unique<ListActionPanelState>();
  auto *section = panel->createSection();

  section->addAction(new StaticAction(tr("Enable fallback"), ImageURL::builtin(BuiltinIcon::Redo),
                                      [id = item->uniqueId()](ApplicationContext *ctx) {
                                        ctx->services->rootItemManager()->enableFallback(id);
                                      }));

  return panel;
}

void ManageFallbackModel::onAttached() {
  addSource(&m_enabledSection);
  addSource(&m_availableSection);

  auto *manager = scope().services()->rootItemManager();
  connect(manager, &RootItemManager::fallbackEnabled, this, &ManageFallbackModel::reload);
  connect(manager, &RootItemManager::fallbackDisabled, this, &ManageFallbackModel::reload);
  reload();
}

void ManageFallbackModel::reload() {
  auto *manager = scope().services()->rootItemManager();
  auto fallbacks = manager->fallbackItems();
  m_enabledSection.setFallbackOrder(fallbacks);

  const auto results = manager->search("");
  std::vector<RootItemPtr> enabled;
  std::vector<RootItemPtr> available;
  enabled.reserve(fallbacks.size());
  available.reserve(results.size());

  for (const auto &scored : results) {
    auto item = scored.item.get();
    if (!item->isSuitableForFallback()) continue;
    if (std::ranges::contains(fallbacks, item)) {
      enabled.emplace_back(std::move(item));
    } else {
      available.emplace_back(std::move(item));
    }
  }

  m_enabledSection.setItems(std::move(enabled));
  m_availableSection.setItems(std::move(available));
}
