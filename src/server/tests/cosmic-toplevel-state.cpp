#include <catch2/catch_test_macros.hpp>
#include <array>
#include <cstdint>
#include <span>
#include "services/window-manager/cosmic/cosmic-toplevel-state.hpp"

TEST_CASE("empty cosmic toplevel state means no flags") {
  auto state = Cosmic::decodeToplevelState(std::span<const std::uint32_t>{});

  REQUIRE_FALSE(state.maximized);
  REQUIRE_FALSE(state.minimized);
  REQUIRE_FALSE(state.activated);
  REQUIRE_FALSE(state.fullscreen);
  REQUIRE_FALSE(state.sticky);
}

TEST_CASE("cosmic toplevel state decodes every protocol state") {
  constexpr std::array states{std::uint32_t{0}, std::uint32_t{1}, std::uint32_t{2}, std::uint32_t{3},
                              std::uint32_t{4}};

  auto state = Cosmic::decodeToplevelState(states);

  REQUIRE(state.maximized);
  REQUIRE(state.minimized);
  REQUIRE(state.activated);
  REQUIRE(state.fullscreen);
  REQUIRE(state.sticky);
}

TEST_CASE("cosmic toplevel state only sets activated when activated is present") {
  constexpr std::array states{std::uint32_t{0}, std::uint32_t{3}};

  auto state = Cosmic::decodeToplevelState(states);

  REQUIRE(state.maximized);
  REQUIRE(state.fullscreen);
  REQUIRE_FALSE(state.activated);
  REQUIRE_FALSE(state.minimized);
  REQUIRE_FALSE(state.sticky);
}

TEST_CASE("cosmic toplevel state ignores unknown states") {
  constexpr std::array states{std::uint32_t{2}, std::uint32_t{42}};

  auto state = Cosmic::decodeToplevelState(states);

  REQUIRE(state.activated);
  REQUIRE_FALSE(state.maximized);
  REQUIRE_FALSE(state.minimized);
  REQUIRE_FALSE(state.fullscreen);
  REQUIRE_FALSE(state.sticky);
}
