#include "fish-audio-transcript.hpp"
#include <regex>

namespace AI::fish {

namespace {

constexpr auto ANNOTATIONS = R"((?:\s*(?:<\|speaker:\d+\|>|\[[^\[\]]+\]))+\s*)";
constexpr auto BEFORE_PUNCTUATION = R"((?=[,.!?;:]|，|。|！|？|$))";

} // namespace

std::string stripAnnotations(std::string_view text) {
  const std::regex beforePunctuation(std::string(ANNOTATIONS) + BEFORE_PUNCTUATION);
  const std::regex annotations(ANNOTATIONS);

  auto stripped = std::regex_replace(std::string(text), beforePunctuation, "");
  stripped = std::regex_replace(stripped, annotations, " ");

  const auto first = stripped.find_first_not_of(' ');
  if (first == std::string::npos) return {};
  return stripped.substr(first, stripped.find_last_not_of(' ') - first + 1);
}

} // namespace AI::fish
