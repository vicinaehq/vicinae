#pragma once
#include "services/file-chooser/abstract-file-chooser.hpp"
#include <windows.h>
#include <shobjidl_core.h>
#include <wrl/client.h>

/// Selection of several directories at once, which the Qt folder dialog does not support.
class WinFolderChooser : public AbstractFileChooser {
  Q_OBJECT

public:
  using AbstractFileChooser::AbstractFileChooser;

  bool isAvailable() const override { return true; }
  bool open(const FileChooserOptions &options) override;
  void close() override;

private:
  void run(HWND owner);

  Microsoft::WRL::ComPtr<IFileOpenDialog> m_dialog;
};
