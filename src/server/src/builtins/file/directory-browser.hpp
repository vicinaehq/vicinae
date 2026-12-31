#pragma once
#include <common/file-category.hpp>
#include <fuzzy/fuzzy-searchable.hpp>
#include <cstddef>
#include <filesystem>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

namespace file_browser {

inline constexpr std::size_t MAX_ENUMERATED_ENTRIES = 20000;

struct Entry {
  std::filesystem::path path;
  std::string name;
  bool isDirectory = false;
  bool isHidden = false;
};

struct Listing {
  std::vector<Entry> entries;
  std::error_code error;
  bool truncated = false;
};

/** `dir` without dot segments or a trailing separator, so that `parent_path()` is its actual parent. */
std::filesystem::path normalizeDirectory(const std::filesystem::path &dir);

/**
 * Immediate children of `dir`, directories first then by case-insensitive name.
 * Symlinks are listed (a symlink to a directory counts as a directory). Unreadable entries are
 * skipped. `error` is set when the directory cannot be opened or iteration stops early, and
 * `truncated` when more than `maxEntries` entries were found.
 */
Listing listDirectory(const std::filesystem::path &dir, std::size_t maxEntries = MAX_ENUMERATED_ENTRIES);

/**
 * Indexes into `entries` that match `query`, best match first. An empty query keeps the
 * listing order. Dotfiles are only included when the query itself starts with a dot.
 */
std::vector<std::size_t> filterEntries(std::span<const Entry> entries, std::string_view query,
                                       std::optional<vicinae::FileCategory> category = std::nullopt);

/** UTF-8 representation of a path, regardless of the platform's native encoding. */
std::string toUtf8(const std::filesystem::path &path);

} // namespace file_browser

template <> struct fuzzy::FuzzySearchable<file_browser::Entry> {
  static fuzzy::Match score(const file_browser::Entry &entry, const fuzzy::Query &query) {
    return fuzzy::scoreWeighted({{std::string_view{entry.name}, 1.0}}, query);
  }
};
