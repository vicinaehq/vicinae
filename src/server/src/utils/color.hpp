#pragma once
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace color {

// sRGB, gamma encoded. Channels are not clamped so that wide gamut input survives conversions.
struct Rgba {
  double r = 0;
  double g = 0;
  double b = 0;
  double alpha = 1;
};

enum class Notation : std::uint8_t { Hex, Rgb, Hsl, Hwb, Lab, Lch, Oklab, Oklch };

struct Parsed {
  Rgba color;
  Notation notation;
};

enum class Format : std::uint8_t {
  Hex,
  HexAlpha,
  Rgba,
  RgbaPercent,
  RgbCss4,
  Hsl,
  Hsla,
  HslCss4,
  Hwb,
  Lab,
  Lch,
  Oklab,
  Oklch,
  NSColor,
  UIColor,
};

std::optional<Parsed> parse(std::string_view text);
std::string format(const Rgba &color, Format format);
std::string_view notationName(Notation notation);

} // namespace color
