#pragma once
#include "ui/views/fuzzy-section.hpp"
#include "ui/views/list-section.hpp"
#include "services/oauth/oauth-token-store.hpp"
#include <QCoreApplication>

template <> struct fuzzy::FuzzySearchable<OAuth::TokenSet> {
  static fuzzy::Match score(const OAuth::TokenSet &set, const fuzzy::Query &query) {
    auto extId = set.extensionId.toStdString();
    auto providerId = set.providerId.value_or("").toStdString();
    return fuzzy::scoreWeighted({{extId, 1.0}, {providerId, 0.5}}, query);
  }
};

class OAuthTokenStoreSection : public ListSection, public FuzzySection<OAuth::TokenSet> {
  Q_OBJECT
  QML_ELEMENT

public:
  void initialize() override;
  QString sectionName() const override { return tr("OAuth Token Sets ({count})"); }

protected:
  QString displayTitle(const OAuth::TokenSet &set) const override;
  QString displaySubtitle(const OAuth::TokenSet &set) const override;
  std::optional<ImageURL> displayIcon(const OAuth::TokenSet &set) const override;
  AccessoryList displayAccessories(const OAuth::TokenSet &set) const override;
  std::unique_ptr<ActionPanelState> buildActionPanel(const OAuth::TokenSet &set) const override;

private:
  void reload();
};
