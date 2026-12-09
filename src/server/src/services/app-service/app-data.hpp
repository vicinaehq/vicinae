#pragma once
#include <cstdint>
#include <filesystem>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace app_data {

struct Identity {
  // matched exactly or followed by a '.', ignoring ASCII case
  std::vector<std::string> ids;
  // matched exactly, ignoring case
  std::vector<std::string> names;
};

bool matches(std::string_view entry, const Identity &identity);

// Direct children of `root / dir` for each of `dirs` that match `identity`. Symlinks are returned, never
// followed.
std::vector<std::filesystem::path> find(const std::filesystem::path &root,
                                        std::span<const std::string_view> dirs, const Identity &identity);

// Total size of the regular files at or under `path`, without following symlinks.
std::uint64_t diskUsage(const std::filesystem::path &path);

} // namespace app_data
