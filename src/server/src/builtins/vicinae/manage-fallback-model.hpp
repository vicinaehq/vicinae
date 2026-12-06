#pragma once
#include "ui/views/fuzzy-section.hpp"
#include "ui/views/section-list-model.hpp"
#include "services/root-item-manager/root-item-manager.hpp"
#include <QCoreApplication>

using RootItemPtr = std::shared_ptr<RootItem>;

template <> struct fuzzy::FuzzySearchable<RootItemPtr> {
  static fuzzy::Match score(const RootItemPtr &item, const fuzzy::Query &query) {
    auto name = item->title().toStdString();

    std::vector<std::string> keywords;
    keywords.reserve(item->keywords().size());
    for (const auto &kw : item->keywords())
      keywords.emplace_back(kw.toStdString());

    std::vector<fuzzy::WeightedField> fields;
    fields.reserve(1 + keywords.size());
    fields.push_back({name, 1.0});
    for (const auto &kw : keywords)
      fields.push_back({kw, 0.3});

    return fuzzy::scoreWeighted(fields, query);
  }
};

class EnabledFallbackSection : public FuzzySection<RootItemPtr> {
  Q_DECLARE_TR_FUNCTIONS(EnabledFallbackSection)
public:
  QString sectionName() const override { return tr("Enabled"); }

  void setFallbackOrder(std::vector<RootItemPtr> fallbacks) { m_fallbacks = std::move(fallbacks); }

protected:
  void sortFiltered() override;

  QString displayTitle(const RootItemPtr &item) const override;
  QString displaySubtitle(const RootItemPtr &item) const override;
  std::optional<ImageURL> displayIcon(const RootItemPtr &item) const override;
  std::unique_ptr<ActionPanelState> buildActionPanel(const RootItemPtr &item) const override;

private:
  std::vector<RootItemPtr> m_fallbacks;
};

class AvailableFallbackSection : public FuzzySection<RootItemPtr> {
  Q_DECLARE_TR_FUNCTIONS(AvailableFallbackSection)
public:
  QString sectionName() const override { return tr("Available"); }

protected:
  QString displayTitle(const RootItemPtr &item) const override;
  QString displaySubtitle(const RootItemPtr &item) const override;
  std::optional<ImageURL> displayIcon(const RootItemPtr &item) const override;
  std::unique_ptr<ActionPanelState> buildActionPanel(const RootItemPtr &item) const override;
};

class ManageFallbackModel : public SectionListModel {
  Q_OBJECT
  QML_ELEMENT

protected:
  void onAttached() override;

private:
  void reload();

  EnabledFallbackSection m_enabledSection;
  AvailableFallbackSection m_availableSection;
};
