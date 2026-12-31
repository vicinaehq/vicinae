#pragma once
#include <filesystem>
#include <vector>

struct FilePreferences;

/**
 * The closest listed parent directory decides whether a path is searched, included ones winning ties.
 * Paths without any listed parent are only searched if no directory is included.
 */
struct FileSearchScope {
  std::vector<std::filesystem::path> included;
  std::vector<std::filesystem::path> excluded;

  static FileSearchScope fromPreferences(const FilePreferences &preferences);

  bool isUnrestricted() const { return included.empty() && excluded.empty(); }
  bool contains(const std::filesystem::path &path) const;
  std::vector<std::filesystem::path> excludedInside(const std::filesystem::path &directory) const;
};
