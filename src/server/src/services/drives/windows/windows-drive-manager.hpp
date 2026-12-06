#pragma once
#include "services/drives/abstract-drive-manager.hpp"

class WindowsDriveManager : public AbstractDriveManager {
public:
  QString id() const override { return "windows"; }
  QFuture<EjectResult> eject(const QString &volumeId) override;

protected:
  std::vector<Volume> listVolumes() const override;
};
