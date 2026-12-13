#pragma once
#include <cstdint>

// Kept apart from OmniPainter so that headers naming a mask don't pull in QPainter.
struct ImageMask {
  enum ImageMaskType : std::uint8_t { NoMask, CircleMask, RoundedRectangleMask };
};
