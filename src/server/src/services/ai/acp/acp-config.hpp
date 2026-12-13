#pragma once

#include <algorithm>
#include <glaze/json.hpp>
#include <optional>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <variant>
#include <vector>
#include "services/ai/ai-model-options.hpp"

namespace AI::acp {

struct ConfigChoice {
  std::string value;
  std::optional<std::string> name;
  std::optional<std::string> description;
};

struct ConfigEntry {
  std::optional<std::string> value;
  std::optional<std::string> name;
  std::optional<std::string> description;
  std::optional<std::vector<ConfigChoice>> options;
};

struct ConfigOption {
  std::string id;
  std::optional<std::string> category;
  std::optional<std::string> type;
  std::optional<glz::raw_json> currentValue;
  std::optional<std::vector<ConfigEntry>> options;
  std::optional<glz::raw_json> description;
};

inline bool isSpeedOption(const ConfigOption &option) {
  const bool adapterToggle =
      option.category == "model_config" && (option.id == "fast" || option.id == "fast-mode");
  return (adapterToggle || option.category == "speed") && !option.id.empty() && option.currentValue;
}

// Options are read one by one so that a single entry Vicinae cannot represent does not hide the others.
inline std::optional<std::vector<ConfigOption>> parseConfigOptions(std::string_view json) {
  constexpr glz::opts LENIENT{.error_on_unknown_keys = false};
  std::vector<glz::raw_json> entries;
  if (glz::read<LENIENT>(entries, json)) return std::nullopt;
  std::vector<ConfigOption> options;
  options.reserve(entries.size());
  for (const auto &entry : entries) {
    ConfigOption option;
    if (glz::read<LENIENT>(option, entry.str)) {
      // Malformed choices must not hide an active Fast tier. Recover only the reported state.
      struct ReportedState {
        std::string id;
        std::optional<std::string> category;
        std::optional<glz::raw_json> currentValue;
      } state;
      if (glz::read<LENIENT>(state, entry.str)) continue;
      option = ConfigOption{.id = std::move(state.id),
                            .category = std::move(state.category),
                            .currentValue = std::move(state.currentValue)};
      if (!isSpeedOption(option)) continue;
    }
    options.emplace_back(std::move(option));
  }
  return options;
}

inline std::optional<ReasoningOptions> reasoningOptions(std::span<const ConfigOption> options) {
  const auto option = std::ranges::find_if(options, [](const auto &item) {
    return item.category == "thought_level" && item.type.value_or("select") == "select" && item.options;
  });
  if (option == options.end()) return std::nullopt;
  ReasoningOptions result{.id = option->id};
  result.choices.reserve(option->options->size());
  for (const auto &entry : *option->options) {
    if (entry.value) result.choices.emplace_back(*entry.value, entry.name.value_or(*entry.value));
    if (entry.options) {
      result.choices.reserve(result.choices.size() + entry.options->size());
      for (const auto &choice : *entry.options)
        result.choices.emplace_back(choice.value, choice.name.value_or(choice.value));
    }
  }
  if (result.choices.empty()) return std::nullopt;
  if (option->currentValue) {
    std::string current;
    if (!glz::read_json(current, option->currentValue->str) &&
        std::ranges::contains(result.choices, current, &ReasoningChoice::id))
      result.current = std::move(current);
  }
  return result;
}

using ConfigValue = std::variant<std::string, bool>;

struct ServiceTierOption {
  enum class Encoding : std::uint8_t { Boolean, OnOff, StandardFast };

  std::string id;
  Encoding encoding;
  ServiceTier current;
  std::optional<std::string> description;

  ConfigValue value(ServiceTier tier) const {
    const bool fast = tier == ServiceTier::Fast;
    if (encoding == Encoding::Boolean) return fast;
    if (encoding == Encoding::OnOff) return std::string(fast ? "on" : "off");
    return std::string(fast ? "fast" : "standard");
  }
};

// Whether a speed option says Fast is on, even one whose shape Vicinae cannot control.
inline bool reportsFast(std::span<const ConfigOption> options) {
  return std::ranges::any_of(options, [](const auto &option) {
    if (!isSpeedOption(option)) return false;
    bool enabled = false;
    if (!glz::read_json(enabled, option.currentValue->str)) return enabled;
    std::string value;
    return !glz::read_json(value, option.currentValue->str) && (value == "on" || value == "fast");
  });
}

inline std::optional<ServiceTierOption> serviceTierOption(std::span<const ConfigOption> options) {
  using Encoding = ServiceTierOption::Encoding;
  for (const auto &option : options) {
    if (!isSpeedOption(option)) continue;

    std::optional<std::string> description;
    if (option.description) {
      std::string text;
      if (!glz::read_json(text, option.description->str) && !text.empty()) description = std::move(text);
    }
    if (option.type == "boolean") {
      bool fast = false;
      if (glz::read_json(fast, option.currentValue->str)) continue;
      return ServiceTierOption{option.id, Encoding::Boolean, fast ? ServiceTier::Fast : ServiceTier::Standard,
                               std::move(description)};
    }
    if (option.type.value_or("select") != "select" || !option.options) continue;
    std::vector<ConfigChoice> choices;
    choices.reserve(option.options->size());
    for (const auto &entry : *option.options) {
      if (entry.value) choices.emplace_back(*entry.value, entry.name, entry.description);
      if (entry.options) choices.insert(choices.end(), entry.options->begin(), entry.options->end());
    }
    if (choices.size() != 2) continue;
    std::string current;
    if (glz::read_json(current, option.currentValue->str)) continue;
    const auto fast = std::ranges::find_if(
        choices, [](const auto &choice) { return choice.value == "on" || choice.value == "fast"; });
    if (fast == choices.end()) continue;
    const bool toggle = fast->value == "on";
    const auto &standard = fast == choices.begin() ? choices.back() : choices.front();
    if (standard.value != (toggle ? "off" : "standard") ||
        (current != fast->value && current != standard.value))
      continue;
    if (!description && fast->description && !fast->description->empty()) description = fast->description;
    return ServiceTierOption{option.id, toggle ? Encoding::OnOff : Encoding::StandardFast,
                             current == fast->value ? ServiceTier::Fast : ServiceTier::Standard,
                             std::move(description)};
  }
  return std::nullopt;
}

enum class TierAction : std::uint8_t { Proceed, Set, Stop };

constexpr TierAction tierAction(ServiceTier requested, std::optional<ServiceTier> current, bool attempted) {
  if (current == requested) return TierAction::Proceed;
  if (!attempted) return current ? TierAction::Set : TierAction::Proceed;
  // After asking to disable Fast, refuse to submit a potentially billable prompt if the agent still reports
  // it.
  return requested == ServiceTier::Standard && current ? TierAction::Stop : TierAction::Proceed;
}

} // namespace AI::acp
