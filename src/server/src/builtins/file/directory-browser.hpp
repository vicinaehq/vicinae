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
inline constexpr std::size_t MAX_DISPLAYED_ENTRIES = 500;
inline constexpr std::size_t MAX_FILTERED_ENTRIES = 100;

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

/**
 * Stack of directories the user drilled into, starting from the entry point.
 * An empty stack means the regular, global file search is active.
 */
class DirectoryScope {
public:
  bool active() const { return !m_trail.empty(); }
  std::size_t depth() const { return m_trail.size(); }

  std::optional<std::filesystem::path> current() const;
  std::optional<std::filesystem::path> entryPoint() const;

  /**
   * Scope into an existing directory. Returns false (leaving the scope untouched) if the path
   * is not a directory or is already the current scope.
   */
  bool enter(const std::filesystem::path &dir);

  /**
   * Step back one level. Stepping back from the entry point deactivates the scope.
   * Returns false if no scope was active.
   */
  bool up();

  void reset() { m_trail.clear(); }

private:
  std::vector<std::filesystem::path> m_trail;
};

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

/**
 * Labels of the breadcrumb for `path`. A path inside `home` starts with "~", otherwise with the
 * root: "/" on POSIX, "C:\" for drive paths and "\\server\share" for UNC paths. Both separators
 * are accepted for Windows-style paths. This is purely lexical and does not touch the filesystem.
 */
std::vector<std::string> breadcrumbSegments(std::string_view path, std::string_view home);

/** `path` with the home directory abbreviated to "~". */
std::string displayPath(std::string_view path, std::string_view home);

} // namespace file_browser

template <> struct fuzzy::FuzzySearchable<file_browser::Entry> {
  static fuzzy::Match score(const file_browser::Entry &entry, const fuzzy::Query &query) {
    return fuzzy::scoreWeighted({{std::string_view{entry.name}, 1.0}}, query);
  }
};
