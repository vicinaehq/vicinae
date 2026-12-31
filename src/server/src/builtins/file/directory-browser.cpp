#include "builtins/file/directory-browser.hpp"
#include <algorithm>
#include <cctype>
#include <functional>

namespace fs = std::filesystem;

namespace file_browser {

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

std::string_view trim(std::string_view text) {
  while (!text.empty() && std::isspace(static_cast<unsigned char>(text.front()))) {
    text.remove_prefix(1);
  }
  while (!text.empty() && std::isspace(static_cast<unsigned char>(text.back()))) {
    text.remove_suffix(1);
  }
  return text;
}

} // namespace

fs::path normalizeDirectory(const fs::path &dir) {
  auto normalized = dir.lexically_normal();
  if (normalized.has_relative_path() && !normalized.has_filename()) normalized = normalized.parent_path();
  return normalized;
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
    entry.name = entry.path.filename().string();
    entry.isDirectory = isDirectory;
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
    if (entry.name.starts_with('.') && !includeHidden) return false;
    if (category && vicinae::fileCategoryFor(entry.path, entry.isDirectory) != *category) return false;
    return true;
  };

  std::vector<std::size_t> result;

  if (text.empty()) {
    result.reserve(entries.size());

    for (std::size_t i = 0; i < entries.size(); ++i) {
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

  result.reserve(scored.size());
  for (auto const &match : scored) {
    result.emplace_back(match.data);
  }

  return result;
}

} // namespace file_browser
