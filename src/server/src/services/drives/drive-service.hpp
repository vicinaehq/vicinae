#pragma once
#include <memory>
#include "services/drives/abstract-drive-manager.hpp"
#ifdef Q_OS_LINUX
#include "services/drives/linux/udisks-drive-manager.hpp"
#elif defined(Q_OS_MACOS)
#include "services/drives/macos/diskarbitration-drive-manager.hpp"
#elif defined(Q_OS_WIN)
#include "services/drives/windows/windows-drive-manager.hpp"
#else
#include "services/drives/dummy-drive-manager.hpp"
#endif

class DriveService {
public:
  AbstractDriveManager *provider() const { return m_backend.get(); }
  bool available() const { return m_backend->id() != "dummy"; }

  DriveService() {
#ifdef Q_OS_LINUX
    m_backend = std::make_unique<UDisksDriveManager>();
#elif defined(Q_OS_MACOS)
    m_backend = std::make_unique<DiskArbitrationDriveManager>();
#elif defined(Q_OS_WIN)
    m_backend = std::make_unique<WindowsDriveManager>();
#else
    m_backend = std::make_unique<DummyDriveManager>();
#endif
  }

private:
  std::unique_ptr<AbstractDriveManager> m_backend;
};
