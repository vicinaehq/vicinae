#include <QCoreApplication>
#include "services/drives/windows/windows-drive-manager.hpp"

QFuture<EjectResult> WindowsDriveManager::eject(const QString &) {
  return QtFuture::makeReadyValueFuture(EjectResult{std::unexpected(
      QCoreApplication::translate("WindowsDriveManager", "Not supported on this platform").toStdString())});
}

std::vector<Volume> WindowsDriveManager::listVolumes() const { return {}; }
