#include "builtins/browser/browser-tabs-model.hpp"
#include "actions/browser-tab-actions.hpp"
#include "service-registry.hpp"

QString BrowserTabsSection::displayTitle(const BrowserTab &tab) const { return tab.host(); }

QString BrowserTabsSection::displaySubtitle(const BrowserTab &tab) const {
  return QString::fromStdString(tab.title);
}

std::optional<ImageURL> BrowserTabsSection::displayIcon(const BrowserTab &tab) const { return tab.icon(); }

AccessoryList BrowserTabsSection::displayAccessories(const BrowserTab &tab) const {
  if (tab.audible) return {{.text = tab.muted ? tr("Muted") : tr("Playing")}};
  return {};
}

std::unique_ptr<ActionPanelState> BrowserTabsSection::buildActionPanel(const BrowserTab &tab) const {
  return BrowserTabActionGenerator::generate(scope().appContext(), tab);
}

void BrowserTabsSection::initialize() {
  connect(scope().services()->browserExtension(), &BrowserExtensionService::tabsChanged, this,
          &BrowserTabsSection::reload);
  reload();
}

void BrowserTabsSection::reload() {
  auto tabs = scope().services()->browserExtension()->tabs();
  std::erase_if(tabs, [this](const BrowserTab &tab) { return tab.audible != m_playingMedia; });
  setItems(std::move(tabs));
}
