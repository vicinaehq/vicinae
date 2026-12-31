#pragma once
#include <array>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace search_index {

enum class ActionType { OpenUrl, OpenPath, CopyText, PasteText, RevealPath, LaunchCommand, Deeplink };

constexpr std::string_view actionTypeToString(ActionType type) {
  switch (type) {
  case ActionType::OpenUrl:
    return "open-url";
  case ActionType::OpenPath:
    return "open-path";
  case ActionType::CopyText:
    return "copy-text";
  case ActionType::PasteText:
    return "paste-text";
  case ActionType::RevealPath:
    return "reveal-path";
  case ActionType::LaunchCommand:
    return "launch-command";
  case ActionType::Deeplink:
    return "deeplink";
  }
  return {};
}

inline std::optional<ActionType> actionTypeFromString(std::string_view str) {
  std::string normalized;
  normalized.reserve(str.size());

  for (char const c : str) {
    if (c == '-' || c == '_' || c == ' ') continue;
    normalized.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
  }

  struct Alias {
    std::string_view name;
    ActionType type;
  };

  static constexpr std::array<Alias, 12> ALIASES = {{
      {"openurl", ActionType::OpenUrl},
      {"url", ActionType::OpenUrl},
      {"openpath", ActionType::OpenPath},
      {"path", ActionType::OpenPath},
      {"copytext", ActionType::CopyText},
      {"copy", ActionType::CopyText},
      {"pastetext", ActionType::PasteText},
      {"paste", ActionType::PasteText},
      {"revealpath", ActionType::RevealPath},
      {"reveal", ActionType::RevealPath},
      {"launchcommand", ActionType::LaunchCommand},
      {"deeplink", ActionType::Deeplink},
  }};

  for (const auto &alias : ALIASES) {
    if (normalized == alias.name) return alias.type;
  }

  return std::nullopt;
}

struct IndexAction {
  ActionType type = ActionType::OpenUrl;
  std::string target;
  std::optional<std::string> title;
  std::optional<std::string> app;
  std::optional<std::string> fallbackText;
  bool concealed = false;
};

struct IndexItemInput {
  std::string id;
  std::string title;
  std::string subtitle;
  std::vector<std::string> keywords;
  std::optional<std::string> icon;
  IndexAction action;
  std::optional<std::uint64_t> updatedAt;
};

struct IndexedItem {
  std::string source;
  std::string sourceName;
  std::optional<std::string> sourceIcon;
  std::string id;
  std::string title;
  std::string subtitle;
  std::vector<std::string> keywords;
  std::optional<std::string> icon;
  IndexAction action;
  std::uint32_t visitCount = 0;
  std::uint64_t lastVisitedAt = 0;
  std::uint64_t updatedAt = 0;
};

struct IndexSourceInfo {
  std::string source;
  std::string name;
  std::optional<std::string> icon;
  std::uint32_t itemCount = 0;
  std::uint64_t updatedAt = 0;
};

struct UpsertRequest {
  std::string source;
  std::optional<std::string> sourceName;
  std::optional<std::string> sourceIcon;
  std::vector<IndexItemInput> items;
  bool replace = false;
};

struct UpsertResult {
  std::uint32_t upserted = 0;
  std::uint32_t removed = 0;
};

struct QueryOptions {
  std::optional<std::string> source;
  std::size_t limit = 25;
};

struct ScoredIndexItem {
  IndexedItem item;
  double score = 0.0;
};

} // namespace search_index
