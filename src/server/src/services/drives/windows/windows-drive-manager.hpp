#pragma once
#include "services/drives/abstract-drive-manager.hpp"

class WindowsDriveManager : public AbstractDriveManager {
public:
  WindowsDriveManager();
  ~WindowsDriveManager() override;

  QString id() const override { return "windows"; }
  QFuture<EjectResult> eject(const QString &volumeId) override;

protected:
  std::vector<Volume> listVolumes() const override;

private:
  // hidden top-level window receiving the WM_DEVICECHANGE volume broadcasts (HWND)
  void *m_window = nullptr;
};
