#pragma once
#include "services/drives/abstract-drive-manager.hpp"

class DiskArbitrationDriveManager : public AbstractDriveManager {
public:
  QString id() const override { return "diskarbitration"; }
  QFuture<EjectResult> eject(const QString &volumeId) override;

protected:
  std::vector<Volume> listVolumes() const override;
};
