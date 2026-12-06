#include <QCoreApplication>
#include "services/drives/macos/diskarbitration-drive-manager.hpp"

QFuture<EjectResult> DiskArbitrationDriveManager::eject(const QString &) {
  return QtFuture::makeReadyValueFuture(EjectResult{std::unexpected(
      QCoreApplication::translate("DiskArbitrationDriveManager", "Not supported on this platform")
          .toStdString())});
}

std::vector<Volume> DiskArbitrationDriveManager::listVolumes() const { return {}; }
