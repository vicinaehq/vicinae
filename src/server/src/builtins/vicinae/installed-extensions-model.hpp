#pragma once
#include "ui/views/fuzzy-section.hpp"
#include "ui/views/list-section.hpp"
#include "services/extension-registry/extension-manifest.hpp"
#include <QCoreApplication>

template <> struct fuzzy::FuzzySearchable<ExtensionManifest> {
  static fuzzy::Match score(const ExtensionManifest &m, const fuzzy::Query &query) {
    auto title = m.title.toStdString();
    auto desc = m.description.toStdString();
    auto author = m.author.toStdString();
    return fuzzy::scoreWeighted({{title, 1.0}, {desc, 0.5}, {author, 0.2}}, query);
  }
};

class InstalledExtensionsSection : public ListSection, public FuzzySection<ExtensionManifest> {
  Q_OBJECT
  QML_ELEMENT

public:
  void initialize() override;
  QString sectionName() const override { return tr("Installed Extensions ({count})"); }

protected:
  QString displayTitle(const ExtensionManifest &m) const override;
  QString displaySubtitle(const ExtensionManifest &m) const override;
  std::optional<ImageURL> displayIcon(const ExtensionManifest &m) const override;
  AccessoryList displayAccessories(const ExtensionManifest &m) const override;
  std::unique_ptr<ActionPanelState> buildActionPanel(const ExtensionManifest &m) const override;

private:
  void reload();
};
