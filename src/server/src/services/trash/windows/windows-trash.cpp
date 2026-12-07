#include <windows.h>
#include <shellapi.h>
#include "services/trash/windows/windows-trash.hpp"
#include "utils/scoped-com.hpp"

std::optional<std::size_t> WindowsTrash::itemCount() const {
  ScopedCom const com;
  SHQUERYRBINFO info{.cbSize = sizeof(SHQUERYRBINFO)};
  if (FAILED(SHQueryRecycleBinW(nullptr, &info))) return std::nullopt;
  return static_cast<std::size_t>(info.i64NumItems);
}

bool WindowsTrash::empty() const {
  ScopedCom const com;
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
