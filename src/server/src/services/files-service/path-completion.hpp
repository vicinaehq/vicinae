#pragma once
#include <cstddef>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace path_completion {

struct Query {
  std::filesystem::path directory;
  std::string partial;

  bool operator==(const Query &) const = default;
};

struct Entry {
  std::filesystem::path path;
  bool isDirectory = false;
};

constexpr std::size_t DEFAULT_LIMIT = 200;

// Splits a path-like query such as "/", "~" or "~/devel/ru" into the directory to list and the
// partial entry name to match. Returns nullopt for anything that is not an absolute or home path.
std::optional<Query> parse(std::string_view text, const std::filesystem::path &home);

// Lists the entries of query.directory that fuzzy-match query.partial. Hidden entries are only
// included when the partial name starts with a dot.
std::vector<Entry> complete(const Query &query, std::size_t limit = DEFAULT_LIMIT);

} // namespace path_completion
