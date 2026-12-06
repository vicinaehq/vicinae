#pragma once
#include "ui/views/fuzzy-section.hpp"
#include "ui/views/list-section.hpp"
#include "services/browser-extension-service.hpp"

using BrowserTab = BrowserExtensionService::BrowserTab;

template <> struct fuzzy::FuzzySearchable<BrowserTab> {
  static fuzzy::Match score(const BrowserTab &tab, const fuzzy::Query &query) {
    return fuzzy::scoreWeighted({{tab.url, 1.0}, {tab.title, 0.6}}, query);
  }
};

class BrowserTabsSection : public ListSection, public FuzzySection<BrowserTab> {
  Q_OBJECT
  QML_ELEMENT
  Q_PROPERTY(bool playingMedia MEMBER m_playingMedia)

public:
  void initialize() override;

  QString sectionName() const override {
    return m_playingMedia ? tr("Playing Media ({count})") : tr("Tabs ({count})");
  }

protected:
  QString displayTitle(const BrowserTab &tab) const override;
  QString displaySubtitle(const BrowserTab &tab) const override;
  std::optional<ImageURL> displayIcon(const BrowserTab &tab) const override;
  AccessoryList displayAccessories(const BrowserTab &tab) const override;
  std::unique_ptr<ActionPanelState> buildActionPanel(const BrowserTab &tab) const override;

private:
  void reload();

  bool m_playingMedia = false;
};
