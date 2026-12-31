#pragma once

#include <algorithm>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace AI {

struct ReasoningChoice {
  std::string id;
  std::string name;
  bool operator==(const ReasoningChoice &) const = default;
};

struct ReasoningOptions {
  std::string id;
  std::vector<ReasoningChoice> choices;
  std::optional<std::string> current;
  bool offers(std::string_view choice) const {
    return std::ranges::contains(choices, choice, &ReasoningChoice::id);
  }
  bool operator==(const ReasoningOptions &) const = default;
};

} // namespace AI
