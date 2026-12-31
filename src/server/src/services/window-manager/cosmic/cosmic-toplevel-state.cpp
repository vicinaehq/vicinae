#include "cosmic-toplevel-state.hpp"
#include <algorithm>

namespace Cosmic {

namespace {

// values of the zcosmic_toplevel_handle_v1.state enum
constexpr std::uint32_t STATE_MAXIMIZED = 0;
constexpr std::uint32_t STATE_MINIMIZED = 1;
constexpr std::uint32_t STATE_ACTIVATED = 2;
constexpr std::uint32_t STATE_FULLSCREEN = 3;
constexpr std::uint32_t STATE_STICKY = 4;

} // namespace

ToplevelState decodeToplevelState(std::span<const std::uint32_t> states) {
  auto has = [states](std::uint32_t state) { return std::ranges::contains(states, state); };

  return ToplevelState{
      .maximized = has(STATE_MAXIMIZED),
      .minimized = has(STATE_MINIMIZED),
      .activated = has(STATE_ACTIVATED),
      .fullscreen = has(STATE_FULLSCREEN),
      .sticky = has(STATE_STICKY),
  };
}

} // namespace Cosmic
