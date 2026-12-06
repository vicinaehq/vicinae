#pragma once
#include <QCoreApplication>
#include "services/drives/abstract-drive-manager.hpp"

class DummyDriveManager : public AbstractDriveManager {
public:
  QString id() const override { return "dummy"; }

  QFuture<EjectResult> eject(const QString &) override {
    return QtFuture::makeReadyValueFuture(EjectResult{std::unexpected(
        QCoreApplication::translate("DummyDriveManager", "Not supported on this platform").toStdString())});
  }

protected:
  std::vector<Volume> listVolumes() const override { return {}; }
};
