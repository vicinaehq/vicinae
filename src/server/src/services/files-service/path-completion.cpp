#include "services/files-service/path-completion.hpp"
#include "fuzzy/fzf.hpp"
#include <algorithm>
#include <cctype>

namespace fs = std::filesystem;

namespace path_completion {

namespace {

bool isSeparator(char c) {
  if constexpr (fs::path::preferred_separator == '/') {
    return c == '/';
  } else {
    return c == '/' || c == '\\';
  }
}

bool isAbsolutePathLike(std::string_view text) {
  if (text.starts_with('/')) return true;
  return text.size() >= 3 && std::isalpha(static_cast<unsigned char>(text.at(0))) && text.at(1) == ':' &&
         isSeparator(text.at(2));
}

std::string lowered(std::string_view str) {
  std::string out(str);
  std::ranges::transform(out, out.begin(), [](unsigned char c) { return std::tolower(c); });
  return out;
}

struct Candidate {
  Entry entry;
  std::string name;
  int score = 0;
};

} // namespace

std::optional<Query> parse(std::string_view text, const fs::path &home) {
  std::string expanded;

  if (text == "~") {
    expanded = home.string() + "/";
  } else if (text.starts_with("~/")) {
    expanded = home.string() + std::string(text.substr(1));
  } else if (isAbsolutePathLike(text)) {
    expanded = text;
  } else {
    return std::nullopt;
  }

  if (isSeparator(expanded.back())) return Query{.directory = expanded, .partial = {}};

  fs::path const path(expanded);
  return Query{.directory = path.parent_path(), .partial = path.filename().string()};
}

std::vector<Entry> complete(const Query &query, std::size_t limit) {
  std::vector<Candidate> candidates;
  bool const showHidden = query.partial.starts_with('.');
  auto const &matcher = fzf::threadLocalMatcher();
  std::error_code ec;

  for (const auto &dirEntry :
       fs::directory_iterator(query.directory, fs::directory_options::skip_permission_denied, ec)) {
    auto const name = dirEntry.path().filename().string();
    if (name.starts_with('.') && !showHidden) continue;

    int score = 0;
    if (!query.partial.empty()) {
      auto const result = matcher.match(name, query.partial);
      if (!result.matched()) continue;
      score = result.score;
    }

    std::error_code typeEc;
    bool const isDirectory = dirEntry.is_directory(typeEc);
    candidates.push_back({
        .entry = {.path = dirEntry.path(), .isDirectory = isDirectory},
        .name = lowered(name),
        .score = score,
    });
  }

  std::ranges::sort(candidates, [](const Candidate &a, const Candidate &b) {
    if (a.score != b.score) return a.score > b.score;
    if (a.entry.isDirectory != b.entry.isDirectory) return a.entry.isDirectory;
    return a.name < b.name;
  });

  std::vector<Entry> entries;
  entries.reserve(std::min(limit, candidates.size()));
  for (auto &candidate : candidates) {
    if (entries.size() == limit) break;
    entries.push_back(std::move(candidate.entry));
  }

  return entries;
}

} // namespace path_completion
