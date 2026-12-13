#include <QFile>
#include <QStorageInfo>
#include <set>
#include <string>
#include <unistd.h>
#include <vector>
#include "xdgpp/env/env.hpp"
#include "services/app-service/app-service.hpp"
#include "services/trash/xdg/xdg-trash.hpp"

namespace fs = std::filesystem;

namespace {

constexpr auto TRASH_URL = "trash:///";

fs::path homeTrash() { return xdgpp::dataHome() / "Trash"; }

std::vector<fs::path> entries(const fs::path &dir) {
  std::vector<fs::path> result;
  std::error_code ec;
  for (fs::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
    result.emplace_back(it->path());
  }
  return result;
}

// Existing trash directories as defined by the freedesktop.org trash specification: the home trash, then
// $topdir/.Trash/$uid (only when .Trash is a sticky directory, not a symlink) and $topdir/.Trash-$uid per
// volume.
std::vector<fs::path> trashDirectories() {
  auto const volumes = QStorageInfo::mountedVolumes();
  auto const uid = std::to_string(getuid());
  std::vector<fs::path> candidates;
  candidates.reserve((volumes.size() * 2) + 1);
  candidates.emplace_back(homeTrash());

  for (const auto &volume : volumes) {
    if (!volume.isValid() || !volume.isReady()) continue;
    fs::path const top = volume.rootPath().toStdString();
    std::error_code ec;
    auto const shared = fs::symlink_status(top / ".Trash", ec);
    if (!ec && fs::is_directory(shared) &&
        (shared.permissions() & fs::perms::sticky_bit) != fs::perms::none) {
      candidates.emplace_back(top / ".Trash" / uid);
    }
    candidates.emplace_back(top / (".Trash-" + uid));
  }

  std::set<fs::path> seen;
  std::vector<fs::path> dirs;
  dirs.reserve(candidates.size());
  for (const auto &candidate : candidates) {
    std::error_code ec;
    auto dir = fs::canonical(candidate, ec);
    if (ec || !fs::is_directory(dir / "info", ec)) continue;
    if (seen.insert(dir).second) dirs.emplace_back(std::move(dir));
  }
  return dirs;
}

} // namespace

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

std::optional<std::size_t> XdgTrash::itemCount() const {
  std::size_t count = 0;
  for (const auto &dir : trashDirectories()) {
    for (const auto &entry : entries(dir / "info")) {
      if (entry.extension() == ".trashinfo") ++count;
    }
  }
  return count;
}

bool XdgTrash::empty() const {
  bool ok = true;
  for (const auto &dir : trashDirectories()) {
    for (const auto *sub : {"files", "info"}) {
      for (const auto &entry : entries(dir / sub)) {
        std::error_code ec;
        fs::remove_all(entry, ec);
        if (ec) ok = false;
      }
    }
    std::error_code ec;
    fs::remove(dir / "directorysizes", ec);
  }
  return ok;
}

bool XdgTrash::open() const {
  if (m_appDb.openTarget(TRASH_URL)) return true;

  if (auto const fileManager = m_appDb.findDefaultOpenerForMime("inode/directory");
      fileManager && fileManager->acceptsUrls()) {
    return m_appDb.launch(*fileManager, {TRASH_URL});
  }

  auto const files = homeTrash() / "files";
  std::error_code ec;
  fs::create_directories(files, ec);
  return m_appDb.openTarget(QString::fromStdString(files.string()));
}
