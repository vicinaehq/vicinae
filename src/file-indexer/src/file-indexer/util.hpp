#pragma once
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <limits>
#include <optional>
#include <system_error>
#include <vector>
#include "file-indexer/log.hpp"
#include "xdgpp/env/env.hpp"

namespace file_indexer {

class NonCopyable {
public:
  NonCopyable(const NonCopyable &) = delete;
  NonCopyable &operator=(const NonCopyable &) = delete;
  NonCopyable() = default;
};

inline std::filesystem::path homeDir() {
  const char *env = std::getenv("HOME");
  if (!env) return {};
  return env;
}

inline std::filesystem::path cacheDir() { return xdgpp::cacheHome() / "vicinae" / "file-indexer"; }

inline std::filesystem::path databasePath() { return cacheDir() / "file-indexer.db"; }

inline std::filesystem::path normalizePath(const std::filesystem::path &path) {
  auto normalized = std::filesystem::absolute(path).lexically_normal();
  // "/a/b/" keeps an empty last component that never compares equal to the "/a/b" entries we walk
  if (!normalized.has_filename() && normalized.has_relative_path()) { normalized = normalized.parent_path(); }
  return normalized;
}

inline std::vector<std::filesystem::path> normalizePaths(std::vector<std::filesystem::path> paths) {
  for (auto &path : paths) {
    path = normalizePath(path);
  }

  std::ranges::sort(paths);
  auto [first, last] = std::ranges::unique(paths);
  paths.erase(first, last);

  return paths;
}

inline bool isSameOrDescendantOf(const std::filesystem::path &path, const std::filesystem::path &ancestor) {
  auto pathIt = path.begin();
  auto ancestorIt = ancestor.begin();

  for (; ancestorIt != ancestor.end(); ++ancestorIt, ++pathIt) {
    if (pathIt == path.end() || *pathIt != *ancestorIt) return false;
  }

  return true;
}

inline bool isCoveredByAny(const std::filesystem::path &path,
                           const std::vector<std::filesystem::path> &roots) {
  return std::ranges::any_of(
      roots, [&](const std::filesystem::path &root) { return isSameOrDescendantOf(path, root); });
}

inline std::vector<std::filesystem::path> compactSubtrees(std::vector<std::filesystem::path> paths) {
  std::ranges::sort(paths, [](const std::filesystem::path &lhs, const std::filesystem::path &rhs) {
    auto const lhsSize = std::ranges::distance(lhs);
    auto const rhsSize = std::ranges::distance(rhs);
    if (lhsSize != rhsSize) return lhsSize < rhsSize;
    return lhs < rhs;
  });

  std::vector<std::filesystem::path> compacted;
  compacted.reserve(paths.size());

  for (const auto &path : paths) {
    if (!isCoveredByAny(path, compacted)) { compacted.emplace_back(path); }
  }

  return compacted;
}

// the closest configured parent decides, roots win ties
inline bool isSearchable(const std::filesystem::path &path, const std::vector<std::filesystem::path> &roots,
                         const std::vector<std::filesystem::path> &exclusions) {
  auto closestDepth = [&](const std::vector<std::filesystem::path> &parents) {
    std::ptrdiff_t depth = 0;
    for (const auto &parent : parents) {
      if (isSameOrDescendantOf(path, parent)) { depth = std::max(depth, std::ranges::distance(parent)); }
    }
    return depth;
  };

  auto const rootDepth = closestDepth(roots);
  return rootDepth > 0 && rootDepth >= closestDepth(exclusions);
}

// whether walking `root` gets to `path`, or stops at an exclusion in between
inline bool isReachedFrom(const std::filesystem::path &root, const std::filesystem::path &path,
                          const std::vector<std::filesystem::path> &exclusions) {
  return isSameOrDescendantOf(path, root) && isSearchable(path, {root}, exclusions);
}

inline std::vector<std::filesystem::path>
compactScanRoots(std::vector<std::filesystem::path> paths,
                 const std::vector<std::filesystem::path> &exclusions) {
  std::ranges::sort(paths);

  std::vector<std::filesystem::path> compacted;
  compacted.reserve(paths.size());

  for (const auto &path : paths) {
    auto const reached = std::ranges::any_of(
        compacted, [&](const std::filesystem::path &root) { return isReachedFrom(root, path, exclusions); });
    if (!reached) { compacted.emplace_back(path); }
  }

  return compacted;
}

struct ReconcilePlan {
  std::vector<std::filesystem::path> deleteSubtrees;
  std::vector<std::filesystem::path> scanRoots;
};

inline ReconcilePlan buildReconcilePlan(const std::vector<std::filesystem::path> &oldRoots,
                                        const std::vector<std::filesystem::path> &oldExclusions,
                                        const std::vector<std::filesystem::path> &newRoots,
                                        const std::vector<std::filesystem::path> &newExclusions) {
  ReconcilePlan plan;

  for (const auto *paths : {&oldRoots, &oldExclusions, &newRoots, &newExclusions}) {
    for (const auto &path : *paths) {
      bool const wasSearchable = isSearchable(path, oldRoots, oldExclusions);
      bool const searchable = isSearchable(path, newRoots, newExclusions);

      if (wasSearchable && !searchable) { plan.deleteSubtrees.emplace_back(path); }
      if (!wasSearchable && searchable) { plan.scanRoots.emplace_back(path); }
    }
  }

  plan.deleteSubtrees = compactSubtrees(std::move(plan.deleteSubtrees));

  // roots inside of a deleted subtree lose their entries along with it
  for (const auto &root : newRoots) {
    if (isCoveredByAny(root, plan.deleteSubtrees)) { plan.scanRoots.emplace_back(root); }
  }

  plan.scanRoots = compactScanRoots(std::move(plan.scanRoots), newExclusions);

  return plan;
}

inline std::int64_t unixSeconds(std::filesystem::file_time_type time) {
  using namespace std::chrono;
  return static_cast<std::int64_t>(
      duration_cast<seconds>(clock_cast<system_clock>(time).time_since_epoch()).count());
}

inline std::optional<int64_t> fileSizeBytesFor(const std::filesystem::path &path, bool isDirectory) {
  if (isDirectory) return std::nullopt;

  std::error_code ec;
  auto const size = std::filesystem::file_size(path, ec);

  if (ec || size > static_cast<uintmax_t>(std::numeric_limits<int64_t>::max())) { return std::nullopt; }

  return static_cast<int64_t>(size);
}

inline void removeLegacyDbFiles() {
  std::error_code ec;
  auto paths = {
      xdgpp::dataHome() / "vicinae" / "file-indexer.db",
      xdgpp::dataHome() / "vicinae" / "file-indexer" / "file-indexer.db",
  };

  for (const auto &path : paths) {
    auto files = {std::format("{}-wal", path.c_str()), std::format("{}-shm", path.c_str()),
                  std::string{path.c_str()}};

    for (const auto &file : files) {
      if (std::filesystem::remove(file, ec)) { flog::info() << "Removed " << file << "\n"; }
    }
  }
}

inline void purgeDbFiles() {
  auto dir = databasePath();
  auto files = {std::format("{}-wal", dir.c_str()), std::format("{}-shm", dir.c_str()),
                std::string{dir.c_str()}};
  std::error_code ec;

  for (const auto &file : files) {
    if (std::filesystem::remove(file, ec)) { flog::info() << "Removed " << file << "\n"; }
  }
}

inline std::filesystem::path downloadsFolder() { return homeDir() / "Downloads"; }
inline std::filesystem::path documentsFolder() { return homeDir() / "Documents"; }

inline bool isHiddenPath(const std::filesystem::path &path) {
  return std::ranges::any_of(path, [](auto &&part) { return part.string().starts_with('.'); });
}

inline bool isInHomeDirectory(const std::filesystem::path &path) {
  return path.string().starts_with(homeDir().string());
}

inline std::string getLastPathComponent(const std::filesystem::path &path) {
  if (!path.has_filename()) {
    if (path.has_parent_path()) return path.parent_path().filename();
    return path;
  }
  return path.filename();
}

}; // namespace file_indexer
