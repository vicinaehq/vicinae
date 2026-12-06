#include <QCoreApplication>
#include "services/drives/linux/udisks-drive-manager.hpp"

QFuture<EjectResult> UDisksDriveManager::eject(const QString &) {
  return QtFuture::makeReadyValueFuture(EjectResult{std::unexpected(
      QCoreApplication::translate("UDisksDriveManager", "Not supported on this platform").toStdString())});
}

std::vector<Volume> UDisksDriveManager::listVolumes() const { return {}; }
