#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>
#include <glaze/core/common.hpp>
#include <glaze/core/meta.hpp>

namespace AI {

enum class ServiceTier : std::uint8_t { Standard, Fast };

constexpr auto SERVICE_TIERS = std::to_array({ServiceTier::Standard, ServiceTier::Fast});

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

struct ModelOptions {
  std::optional<ReasoningOptions> reasoning;
  bool supportsFastMode = false;
  bool operator==(const ModelOptions &) const = default;
};

} // namespace AI

template <> struct glz::meta<AI::ServiceTier> {
  using enum AI::ServiceTier;
  static constexpr auto value = glz::enumerate("standard", Standard, "fast", Fast);
};
