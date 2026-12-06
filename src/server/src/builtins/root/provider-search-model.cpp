#include "builtins/root/provider-search-model.hpp"
#include "service-registry.hpp"

void ProviderSearchSection::initialize() {
  connect(scope().services()->rootItemManager(), &RootItemManager::itemsChanged, this, [this]() {
    search();
    notifyChanged();
  });
  search();
  notifyChanged();
}

void ProviderSearchSection::setFilter(std::string_view query) {
  m_query = QString::fromUtf8(query);
  search();
}

void ProviderSearchSection::search() {
  m_items =
      scope().services()->rootItemManager()->search(m_query, {.providerId = m_providerId.toStdString()});
}

const RootItem *ProviderSearchSection::itemAt(int i) const { return m_items.at(i).item.get().get(); }

QString ProviderSearchSection::itemTitle(int i) const { return itemAt(i)->title(); }

QString ProviderSearchSection::itemSubtitle(int i) const { return itemAt(i)->subtitle(); }

std::optional<ImageURL> ProviderSearchSection::itemIcon(int i) const { return itemAt(i)->iconUrl(); }

std::unique_ptr<ActionPanelState> ProviderSearchSection::actionPanel(int i) const {
  auto *item = itemAt(i);
  auto *manager = scope().services()->rootItemManager();
  return item->newActionPanel(scope().appContext(), manager->itemMetadata(item->uniqueId()));
}
