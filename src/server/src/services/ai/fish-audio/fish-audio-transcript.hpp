#pragma once
#include <string>
#include <string_view>

namespace AI::fish {

// the pro models put <|speaker:N|> markers and [laughter]-style cues in the transcript, and compatible
// endpoints such as openrouter's can't turn them off
std::string stripAnnotations(std::string_view text);

} // namespace AI::fish
