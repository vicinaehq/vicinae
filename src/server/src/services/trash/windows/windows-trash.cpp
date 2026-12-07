#include <windows.h>
#include <objbase.h>
#include <shellapi.h>
#include "services/trash/windows/windows-trash.hpp"

namespace {

class ComScope {
public:
  ComScope() : m_hr(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE)) {}
  ~ComScope() {
    if (SUCCEEDED(m_hr)) CoUninitialize();
  }
  ComScope(const ComScope &) = delete;
  ComScope &operator=(const ComScope &) = delete;

private:
  HRESULT m_hr;
};

} // namespace

std::optional<std::size_t> WindowsTrash::itemCount() const {
  ComScope const com;
  SHQUERYRBINFO info{.cbSize = sizeof(SHQUERYRBINFO)};
  if (FAILED(SHQueryRecycleBinW(nullptr, &info))) return std::nullopt;
  return static_cast<std::size_t>(info.i64NumItems);
}

bool WindowsTrash::empty() const {
  ComScope const com;
  return SUCCEEDED(
      SHEmptyRecycleBinW(nullptr, nullptr, SHERB_NOCONFIRMATION | SHERB_NOPROGRESSUI | SHERB_NOSOUND));
}

bool WindowsTrash::open() const {
  SHELLEXECUTEINFOW info{
      .cbSize = sizeof(SHELLEXECUTEINFOW),
      .lpVerb = L"open",
      .lpFile = L"shell:RecycleBinFolder",
      .nShow = SW_SHOWNORMAL,
  };
  return ShellExecuteExW(&info) == TRUE;
}
