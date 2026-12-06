#pragma once
#include "services/builtin-icon/builtin-icon.hpp"
#include "ui/views/fuzzy-section.hpp"
#include "ui/views/list-section.hpp"
#include <QCoreApplication>

struct IconEntry {
  BuiltinIcon icon;
  std::string name;
};

template <> struct fuzzy::FuzzySearchable<IconEntry> {
  static fuzzy::Match score(const IconEntry &e, const fuzzy::Query &query) {
    return fuzzy::scoreWeighted({{e.name, 1.0}}, query);
  }
};

class BuiltinIconsSection : public ListSection, public FuzzySection<IconEntry> {
  Q_OBJECT
  QML_ELEMENT

public:
  void initialize() override;
  QString sectionName() const override { return tr("Icons ({count})"); }

protected:
  QString displayTitle(const IconEntry &e) const override;
  QString displaySubtitle(const IconEntry &) const override { return {}; }
  std::optional<ImageURL> displayIcon(const IconEntry &e) const override;
  std::unique_ptr<ActionPanelState> buildActionPanel(const IconEntry &e) const override;
};
