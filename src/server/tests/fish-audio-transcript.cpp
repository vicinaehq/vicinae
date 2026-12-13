#include <catch2/catch_test_macros.hpp>
#include "services/ai/fish-audio/fish-audio-transcript.hpp"

using AI::fish::stripAnnotations;

// NOLINTBEGIN(bugprone-throwing-static-initialization)
TEST_CASE("speaker markers are removed") {
  REQUIRE(stripAnnotations("<|speaker:0|> Hello world.") == "Hello world.");
  REQUIRE(stripAnnotations("<|speaker:0|>Hello.<|speaker:1|>Hi.") == "Hello. Hi.");
  REQUIRE(stripAnnotations("Hello. <|speaker:12|> Hi there. ") == "Hello. Hi there.");
  REQUIRE(stripAnnotations("<|speaker:0|>") == "");
}

TEST_CASE("audio event cues are removed") {
  REQUIRE(stripAnnotations("<|speaker:0|> [laughter] That's funny.") == "That's funny.");
  REQUIRE(stripAnnotations("That's funny [laughter].") == "That's funny.");
  REQUIRE(stripAnnotations("That's funny [laughter] [cough] okay.") == "That's funny okay.");
  REQUIRE(stripAnnotations("That's funny [laughter]") == "That's funny");
  REQUIRE(stripAnnotations("你好[高兴]。再见") == "你好。再见");
}

TEST_CASE("text without annotations is left alone") {
  REQUIRE(stripAnnotations("Hello world.") == "Hello world.");
  REQUIRE(stripAnnotations("a <|tag|> and speaker:0 and []") == "a <|tag|> and speaker:0 and []");
  REQUIRE(stripAnnotations("") == "");
}
// NOLINTEND(bugprone-throwing-static-initialization)
