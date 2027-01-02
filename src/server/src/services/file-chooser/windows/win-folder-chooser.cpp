#include "win-folder-chooser.hpp"
#include <QGuiApplication>
#include <QPointer>
#include <QTimer>
#include <QWindow>
#include <utility>

using Microsoft::WRL::ComPtr;

static std::vector<std::filesystem::path> selectedPaths(IFileOpenDialog *dialog) {
  std::vector<std::filesystem::path> paths;
  ComPtr<IShellItemArray> items;
  DWORD count = 0;

  if (FAILED(dialog->GetResults(&items)) || FAILED(items->GetCount(&count))) return paths;

  for (DWORD i = 0; i < count; ++i) {
    ComPtr<IShellItem> item;
    PWSTR path = nullptr;
    if (FAILED(items->GetItemAt(i, &item)) || FAILED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)))
      continue;
    paths.emplace_back(path);
    CoTaskMemFree(path);
  }

  return paths;
}

bool WinFolderChooser::open(const FileChooserOptions &) {
  auto *window = QGuiApplication::focusWindow();
  auto *owner = window ? reinterpret_cast<HWND>(window->winId()) : nullptr;

  // the dialog blocks until it is dismissed: let the caller return first
  QTimer::singleShot(0, this, [this, owner]() { run(owner); });
  return true;
}

void WinFolderChooser::run(HWND owner) {
  ComPtr<IFileOpenDialog> dialog;
  FILEOPENDIALOGOPTIONS flags = 0;

  if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog))) ||
      FAILED(dialog->GetOptions(&flags)) ||
      FAILED(dialog->SetOptions(flags | FOS_PICKFOLDERS | FOS_ALLOWMULTISELECT | FOS_FORCEFILESYSTEM))) {
    emit rejected();
    return;
  }

  dialog->SetTitle(qUtf16Printable(tr("Select directories")));
  dialog->SetOkButtonLabel(qUtf16Printable(tr("Select")));

  // close() clears m_dialog before dismissing, in which case there is no result to report
  m_dialog = dialog;
  QPointer<WinFolderChooser> const self(this);
  bool const accepted = SUCCEEDED(dialog->Show(owner));
  if (!self || !m_dialog) return;
  m_dialog.Reset();

  auto const paths = accepted ? selectedPaths(dialog.Get()) : std::vector<std::filesystem::path>{};

  if (paths.empty()) {
    emit rejected();
  } else {
    emit filesChosen(paths);
  }
}

void WinFolderChooser::close() {
  if (auto dialog = std::exchange(m_dialog, nullptr)) dialog->Close(HRESULT_FROM_WIN32(ERROR_CANCELLED));
}
