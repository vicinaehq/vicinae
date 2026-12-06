#include <QFile>
#include "services/trash/xdg/xdg-trash.hpp"

namespace fs = std::filesystem;

bool XdgTrash::moveToTrash(const fs::path &path) const {
  QString trashed;
  if (!QFile::moveToTrash(QString::fromStdString(path.string()), &trashed)) return false;

  // Qt reports success when it hard-links a file into the trash but can't unlink the original (read-only
  // parent directory): drop the stray trash entry and report the failure.
  std::error_code ec;
  fs::path const inTrash = trashed.toStdString();
  if (trashed.isEmpty() || !fs::equivalent(path, inTrash, ec)) return true;
  fs::remove(inTrash, ec);
  fs::remove(inTrash.parent_path().parent_path() / "info" / (inTrash.filename().string() + ".trashinfo"), ec);
  return false;
}
