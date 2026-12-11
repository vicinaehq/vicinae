#include "speaker-markers.hpp"
#include <regex>

namespace AI::openrouter {

std::string stripSpeakerMarkers(std::string_view text) {
  const std::regex marker(R"(\s*<\|speaker:\d+\|>\s*)");
  const auto stripped = std::regex_replace(std::string(text), marker, " ");

  const auto first = stripped.find_first_not_of(' ');
  if (first == std::string::npos) return {};
  return stripped.substr(first, stripped.find_last_not_of(' ') - first + 1);
}

} // namespace AI::openrouter
