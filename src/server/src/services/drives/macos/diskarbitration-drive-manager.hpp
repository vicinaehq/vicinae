#pragma once
#include <DiskArbitration/DiskArbitration.h>
#include <QTimer>
#include "services/drives/abstract-drive-manager.hpp"

class DiskArbitrationDriveManager : public AbstractDriveManager {
public:
  DiskArbitrationDriveManager();
  ~DiskArbitrationDriveManager() override;

  QString id() const override { return "diskarbitration"; }
  QFuture<EjectResult> eject(const QString &volumeId) override;

protected:
  std::vector<Volume> listVolumes() const override;

private:
  DASessionRef m_session;
  QTimer m_refreshTimer;
};
