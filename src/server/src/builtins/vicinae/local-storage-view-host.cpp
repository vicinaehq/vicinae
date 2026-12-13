#include "builtins/vicinae/local-storage-view-host.hpp"
#include "service-registry.hpp"
#include "services/local-storage/local-storage-service.hpp"

void LocalStorageViewHost::initialize() {
  BaseView::initialize();
  initModel();
  model()->addSource(&m_section);
  setSearchPlaceholderText(tr("Search namespaces..."));
}

void LocalStorageViewHost::loadInitialData() {
  auto namespaces = context()->services->localStorage()->namespaces();
  // these hold API keys
  std::erase_if(namespaces, [](const QString &ns) { return ns.startsWith(QStringLiteral("ai:")); });
  m_section.setItems(std::move(namespaces));
}

LocalStorageItemViewHost::LocalStorageItemViewHost(const QString &ns, std::vector<QString> keys)
    : m_ns(ns), m_keys(std::move(keys)) {}

void LocalStorageItemViewHost::initialize() {
  BaseView::initialize();
  initModel();
  m_section.setNamespace(m_ns);
  model()->addSource(&m_section);
  setSearchPlaceholderText(tr("Search items..."));
}

void LocalStorageItemViewHost::loadInitialData() { m_section.setItems(std::move(m_keys)); }
