#pragma once
#include "ui/views/fuzzy-section.hpp"
#include "ui/views/list-section.hpp"
#include "services/snippet/snippet-db.hpp"
#include <QCoreApplication>

template <> struct fuzzy::FuzzySearchable<snippet::SerializedSnippet> {
  static fuzzy::Match score(const snippet::SerializedSnippet &item, const fuzzy::Query &query) {
    auto name = item.name;
    std::string keyword;
    if (item.expansion) keyword = item.expansion->keyword;
    return fuzzy::scoreWeighted({{name, 1.0}, {keyword, 0.3}}, query);
  }
};

class ManageSnippetsSection : public ListSection, public FuzzySection<snippet::SerializedSnippet> {
  Q_OBJECT
  QML_ELEMENT

public:
  void initialize() override;
  QString sectionName() const override { return tr("Snippets ({count})"); }
  void onSelected(int i) override;
  void onSelectionCleared() override;
  std::unique_ptr<ActionPanelState> emptyActionPanel() const override;

protected:
  QString displayTitle(const snippet::SerializedSnippet &item) const override;
  std::optional<ImageURL> displayIcon(const snippet::SerializedSnippet &item) const override;
  AccessoryList displayAccessories(const snippet::SerializedSnippet &item) const override;
  std::unique_ptr<ActionPanelState> buildActionPanel(const snippet::SerializedSnippet &item) const override;
  std::optional<ListItemDetail> displayDetail(const snippet::SerializedSnippet &item) const override;

private:
  void reload();
};
