#pragma once
#include <QCoreApplication>
#include "fuzzy/fuzzy-searchable.hpp"
#include "services/drives/abstract-drive-manager.hpp"
#include "ui/views/mono-list-view-host.hpp"

template <> struct fuzzy::FuzzySearchable<Volume> {
  static fuzzy::Match score(const Volume &v, const fuzzy::Query &query) {
    return fuzzy::scoreWeighted({{v.label.toStdString(), 1.0},
                                 {QString::fromStdU16String(v.mountPoint.u16string()).toStdString(), 0.8},
                                 {v.driveModel.toStdString(), 0.6},
                                 {v.device.toStdString(), 0.5}},
                                query);
  }
};

namespace Drives {

/**
 * Label of the volume, falling back to the last component of its mount point or the mount point
 * itself (e.g. "/" or "C:\").
 */
QString displayName(const Volume &volume);

} // namespace Drives

class ManageDrivesViewHost : public MonoListViewHost<Volume> {
  Q_DECLARE_TR_FUNCTIONS(ManageDrivesViewHost)

public:
  void onMount() override;

  QString sectionName() const override { return tr("Drives"); }
  QString displayId(const ItemType &v) const override { return v.id; }
  QString displayTitle(const ItemType &v) const override { return Drives::displayName(v); }
  QString displaySubtitle(const ItemType &v) const override;
  std::optional<ImageURL> displayIcon(const ItemType &v) const override;
  AccessoryList displayAccessories(const ItemType &v) const override;
  std::unique_ptr<ActionPanelState> buildActionPanel(const ItemType &v) const override;

  bool hasDetailPane() const override { return true; }
  std::optional<ListItemDetail> displayDetail(const ItemType &v) const override;

private:
  void reload();
};
