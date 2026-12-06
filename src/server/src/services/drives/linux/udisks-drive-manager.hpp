#pragma once
#include "services/drives/abstract-drive-manager.hpp"

class UDisksDriveManager : public AbstractDriveManager {
public:
  QString id() const override { return "udisks"; }
  QFuture<EjectResult> eject(const QString &volumeId) override;

protected:
  std::vector<Volume> listVolumes() const override;
};
