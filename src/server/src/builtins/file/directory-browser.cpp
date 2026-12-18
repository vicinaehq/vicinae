#include "builtins/file/directory-browser.hpp"
#include <algorithm>
#include <cctype>
#include <functional>
#include <QtGlobal>

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

namespace fs = std::filesystem;

namespace file_browser {

std::string toUtf8(const fs::path &path) {
  auto const str = path.u8string();
  return {reinterpret_cast<const char *>(str.data()), str.size()}; // NOLINT
}

namespace {

bool lessIgnoreCase(std::string_view a, std::string_view b) {
  return std::ranges::lexicographical_compare(
      a, b, [](unsigned char x, unsigned char y) { return std::tolower(x) < std::tolower(y); });
}

bool entryLess(const Entry &a, const Entry &b) {
  if (a.isDirectory != b.isDirectory) return a.isDirectory;
  if (lessIgnoreCase(a.name, b.name)) return true;
  if (lessIgnoreCase(b.name, a.name)) return false;
  return a.name < b.name;
}

bool isHiddenEntry([[maybe_unused]] const fs::path &path, std::string_view name) {
  if (name.starts_with('.')) return true;
#ifdef Q_OS_WIN
  auto const attributes = GetFileAttributesW(path.c_str());
  return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_HIDDEN) != 0;
#else
  return false;
#endif
}

std::string_view trim(std::string_view text) {
  while (!text.empty() && std::isspace(static_cast<unsigned char>(text.front()))) {
    text.remove_prefix(1);
  }
  while (!text.empty() && std::isspace(static_cast<unsigned char>(text.back()))) {
    text.remove_suffix(1);
  }
  return text;
}

fs::path normalizeDirectory(const fs::path &dir) {
  auto normalized = dir.lexically_normal();
  if (normalized.has_relative_path() && !normalized.has_filename()) normalized = normalized.parent_path();
  return normalized;
}

bool hasDriveLetter(std::string_view path) {
  return path.size() >= 2 && std::isalpha(static_cast<unsigned char>(path[0])) && path[1] == ':' &&
         (path.size() == 2 || path[2] == '/' || path[2] == '\\');
}

bool isWindowsStyle(std::string_view path) { return hasDriveLetter(path) || path.starts_with("\\\\"); }

bool isSeparator(char c, bool windowsStyle) { return c == '/' || (windowsStyle && c == '\\'); }

char foldChar(char c) {
  if (c == '\\') return '/';
  return static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
}

std::string_view nextComponent(std::string_view &rest, bool windowsStyle) {
  while (!rest.empty() && isSeparator(rest.front(), windowsStyle)) {
    rest.remove_prefix(1);
  }

  std::size_t end = 0;
  while (end < rest.size() && !isSeparator(rest[end], windowsStyle)) {
    ++end;
  }

  auto const component = rest.substr(0, end);
  rest.remove_prefix(end);
  return component;
}

std::optional<std::string_view> homeRemainder(std::string_view path, std::string_view home) {
  bool const windowsStyle = isWindowsStyle(path);

  while (!home.empty() && isSeparator(home.back(), windowsStyle)) {
    home.remove_suffix(1);
  }

  if (home.empty() || path.size() < home.size()) return std::nullopt;
  if (windowsStyle && home.size() == 2 && home[1] == ':') return std::nullopt;

  for (std::size_t i = 0; i < home.size(); ++i) {
    bool const same = windowsStyle ? foldChar(path[i]) == foldChar(home[i]) : path[i] == home[i];
    if (!same) return std::nullopt;
  }

  auto const rest = path.substr(home.size());
  if (!rest.empty() && !isSeparator(rest.front(), windowsStyle)) return std::nullopt;

  return rest;
}

} // namespace

std::optional<fs::path> DirectoryScope::current() const {
  if (m_trail.empty()) return std::nullopt;
  return m_trail.back();
}

std::optional<fs::path> DirectoryScope::entryPoint() const {
  if (m_trail.empty()) return std::nullopt;
  return m_trail.front();
}

bool DirectoryScope::enter(const fs::path &dir) {
  if (dir.empty()) return false;

  auto normalized = normalizeDirectory(dir);
  std::error_code ec;

  if (!fs::is_directory(normalized, ec) || ec) return false;
  if (!m_trail.empty() && m_trail.back() == normalized) return false;

  m_trail.emplace_back(std::move(normalized));
  return true;
}

bool DirectoryScope::up() {
  if (m_trail.empty()) return false;
  m_trail.pop_back();
  return true;
}

Listing listDirectory(const fs::path &dir, std::size_t maxEntries) {
  Listing listing;
  std::error_code ec;

  fs::directory_iterator it(dir, ec);
  if (ec) {
    listing.error = ec;
    return listing;
  }

  constexpr std::size_t INITIAL_CAPACITY = 256;
  listing.entries.reserve(std::min(maxEntries, INITIAL_CAPACITY));

  for (const fs::directory_iterator end; it != end;) {
    if (listing.entries.size() >= maxEntries) {
      listing.truncated = true;
      break;
    }

    const fs::directory_entry &dirEntry = *it;
    std::error_code statusEc;
    bool const isDirectory = dirEntry.is_directory(statusEc) && !statusEc;

    Entry entry;
    entry.path = dirEntry.path();
    entry.name = toUtf8(entry.path.filename());
    entry.isDirectory = isDirectory;
    entry.isHidden = isHiddenEntry(entry.path, entry.name);
    listing.entries.emplace_back(std::move(entry));

    it.increment(ec);
    if (ec) {
      listing.error = ec;
      break;
    }
  }

  std::ranges::sort(listing.entries, entryLess);
  return listing;
}

std::vector<std::size_t> filterEntries(std::span<const Entry> entries, std::string_view query,
                                       std::optional<vicinae::FileCategory> category) {
  auto const text = trim(query);
  bool const includeHidden = text.starts_with('.');

  auto const accepts = [&](const Entry &entry) {
    if (entry.isHidden && !includeHidden) return false;
    if (category && vicinae::fileCategoryFor(entry.path, entry.isDirectory) != *category) return false;
    return true;
  };

  std::vector<std::size_t> result;

  if (text.empty()) {
    result.reserve(std::min(entries.size(), MAX_DISPLAYED_ENTRIES));

    for (std::size_t i = 0; i < entries.size() && result.size() < MAX_DISPLAYED_ENTRIES; ++i) {
      if (accepts(entries[i])) result.emplace_back(i);
    }

    return result;
  }

  fuzzy::Query const fuzzyQuery{text};
  std::vector<Scored<std::size_t>> scored;
  scored.reserve(entries.size());

  for (std::size_t i = 0; i < entries.size(); ++i) {
    if (!accepts(entries[i])) continue;

    auto const match = fuzzy::FuzzySearchable<Entry>::score(entries[i], fuzzyQuery);
    if (match.accepted()) scored.push_back({.data = i, .score = match.score});
  }

  std::ranges::stable_sort(scored, std::greater{});

  result.reserve(std::min(scored.size(), MAX_FILTERED_ENTRIES));
  for (std::size_t i = 0; i < scored.size() && i < MAX_FILTERED_ENTRIES; ++i) {
    result.emplace_back(scored[i].data);
  }

  return result;
}

std::vector<std::string> breadcrumbSegments(std::string_view path, std::string_view home) {
  std::vector<std::string> segments;
  if (path.empty()) return segments;

  bool const windowsStyle = isWindowsStyle(path);
  std::string_view rest = path;

  if (auto const remainder = homeRemainder(path, home)) {
    segments.emplace_back("~");
    rest = *remainder;
  } else if (hasDriveLetter(path)) {
    bool const hasRootSeparator = path.size() > 2;
    segments.emplace_back(std::string{path.substr(0, 2)} + (hasRootSeparator ? "\\" : ""));
    rest = path.substr(hasRootSeparator ? 3 : 2);
  } else if (windowsStyle) {
    rest = path.substr(2);

    std::string root = "\\\\";
    root += nextComponent(rest, true);

    if (auto const share = nextComponent(rest, true); !share.empty()) {
      root += '\\';
      root += share;
    }

    segments.emplace_back(std::move(root));
  } else if (path.front() == '/') {
    segments.emplace_back("/");
    rest = path.substr(1);
  }

  while (true) {
    auto const component = nextComponent(rest, windowsStyle);
    if (component.empty()) break;
    segments.emplace_back(component);
  }

  return segments;
}

std::string displayPath(std::string_view path, std::string_view home) {
  if (auto const remainder = homeRemainder(path, home)) return "~" + std::string{*remainder};
  return std::string{path};
}

} // namespace file_browser
