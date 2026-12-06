#pragma once
#include "ui/views/fuzzy-section.hpp"
#include "ui/views/list-section.hpp"
#include "services/shortcut/shortcut.hpp"
#include <QCoreApplication>
#include <memory>

template <> struct fuzzy::FuzzySearchable<std::shared_ptr<Shortcut>> {
  static fuzzy::Match score(const std::shared_ptr<Shortcut> &s, const fuzzy::Query &query) {
    auto name = s->name().toStdString();
    return fuzzy::scoreWeighted({{name, 1.0}}, query);
  }
};

class ManageShortcutsSection : public ListSection, public FuzzySection<std::shared_ptr<Shortcut>> {
  Q_OBJECT
  QML_ELEMENT

public:
  void initialize() override;
  QString sectionName() const override { return tr("Shortcuts ({count})"); }
  void onSelected(int i) override;
  void onSelectionCleared() override;

protected:
  QString displayTitle(const std::shared_ptr<Shortcut> &item) const override;
  std::optional<ImageURL> displayIcon(const std::shared_ptr<Shortcut> &item) const override;
  std::unique_ptr<ActionPanelState> buildActionPanel(const std::shared_ptr<Shortcut> &item) const override;
  std::optional<ListItemDetail> displayDetail(const std::shared_ptr<Shortcut> &item) const override;

private:
  void reload();
};
