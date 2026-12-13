#pragma once
#include <cstdint>
#include <span>

namespace Cosmic {

/**
 * Properties of a toplevel, decoded from the `state` array sent by zcosmic_toplevel_handle_v1.
 * The array is a list of 32-bit unsigned integers in native endianness, each one being one of the
 * values of the state enum defined by the protocol.
 */
struct ToplevelState {
  bool maximized = false;
  bool minimized = false;
  bool activated = false;
  bool fullscreen = false;
  bool sticky = false;

  bool operator==(const ToplevelState &) const = default;
};

/**
 * Decode a raw state array. Unknown entries are ignored, which keeps us compatible with newer
 * protocol versions adding states.
 */
ToplevelState decodeToplevelState(std::span<const std::uint32_t> states);

} // namespace Cosmic
