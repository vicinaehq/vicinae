#include <catch2/catch_test_macros.hpp>
#include "services/ai/openrouter/speaker-markers.hpp"

using AI::openrouter::stripSpeakerMarkers;

// NOLINTBEGIN(bugprone-throwing-static-initialization)
TEST_CASE("speaker markers are removed from transcripts") {
  REQUIRE(stripSpeakerMarkers("<|speaker:0|> Hello world.") == "Hello world.");
  REQUIRE(stripSpeakerMarkers("<|speaker:0|>Hello.<|speaker:1|>Hi.") == "Hello. Hi.");
  REQUIRE(stripSpeakerMarkers("Hello. <|speaker:12|> Hi there. ") == "Hello. Hi there.");
  REQUIRE(stripSpeakerMarkers("<|speaker:0|>") == "");
}

TEST_CASE("transcripts without speaker markers are left alone") {
  REQUIRE(stripSpeakerMarkers("Hello world.") == "Hello world.");
  REQUIRE(stripSpeakerMarkers("a <|tag|> and speaker:0") == "a <|tag|> and speaker:0");
  REQUIRE(stripSpeakerMarkers("") == "");
}
// NOLINTEND(bugprone-throwing-static-initialization)
