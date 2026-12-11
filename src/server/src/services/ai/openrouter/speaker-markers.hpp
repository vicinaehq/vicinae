#pragma once
#include <string>
#include <string_view>

namespace AI::openrouter {

// fish audio's pro models mark speaker turns inline as <|speaker:N|>, and openrouter has no way to turn it
// off
std::string stripSpeakerMarkers(std::string_view text);

} // namespace AI::openrouter
