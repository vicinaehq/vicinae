#include "utils/color.hpp"
#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <format>
#include <limits>
#include <numbers>

namespace color {

namespace {

using Vec3 = std::array<double, 3>;
using Mat3 = std::array<Vec3, 3>;

constexpr Mat3 LINEAR_SRGB_TO_XYZ_D65 = {{
    {0.41239079926595934, 0.357584339383878, 0.1804807884018343},
    {0.21263900587151027, 0.715168678767756, 0.07219231536073371},
    {0.01933081871559182, 0.11919477979462598, 0.9505321522496607},
}};

constexpr Mat3 XYZ_D65_TO_LINEAR_SRGB = {{
    {3.2409699419045226, -1.537383177570094, -0.4986107602930034},
    {-0.9692436362808796, 1.8759675015077202, 0.04155505740717559},
    {0.05563007969699366, -0.20397695888897652, 1.0569715142428786},
}};

constexpr Mat3 D65_TO_D50 = {{
    {1.0479298208405488, 0.022946793341019088, -0.05019222954313557},
    {0.029627815688159344, 0.990434484573249, -0.01707382502938514},
    {-0.009243058152591178, 0.015055144896577895, 0.7518742899580008},
}};

constexpr Mat3 D50_TO_D65 = {{
    {0.9554734527042182, -0.023098536874261423, 0.0632593086610217},
    {-0.028369706963208136, 1.0099954580058226, 0.021041398966943008},
    {0.012314001688319899, -0.020507696433477912, 1.3303659366080753},
}};

constexpr Mat3 LINEAR_SRGB_TO_LMS = {{
    {0.4122214708, 0.5363325363, 0.0514459929},
    {0.2119034982, 0.6806995451, 0.1073969566},
    {0.0883024619, 0.2817188376, 0.6299787005},
}};

constexpr Mat3 LMS_TO_OKLAB = {{
    {0.2104542553, 0.7936177850, -0.0040720468},
    {1.9779984951, -2.4285922050, 0.4505937099},
    {0.0259040371, 0.7827717662, -0.8086757660},
}};

constexpr Mat3 OKLAB_TO_LMS = {{
    {1.0, 0.3963377774, 0.2158037573},
    {1.0, -0.1055613458, -0.0638541728},
    {1.0, -0.0894841775, -1.2914855480},
}};

constexpr Mat3 LMS_TO_LINEAR_SRGB = {{
    {4.0767416621, -3.3077115913, 0.2309699292},
    {-1.2684380046, 2.6097574011, -0.3413193965},
    {-0.0041960863, -0.7034186147, 1.7076147010},
}};

constexpr Vec3 D50_WHITE = {0.3457 / 0.3585, 1.0, (1.0 - 0.3457 - 0.3585) / 0.3585};
constexpr double LAB_KAPPA = 24389.0 / 27.0;
constexpr double LAB_EPSILON = 216.0 / 24389.0;

constexpr double LAB_AB_PERCENT_SCALE = 125;
constexpr double LCH_CHROMA_PERCENT_SCALE = 150;
constexpr double OKLAB_AB_PERCENT_SCALE = 0.4;
constexpr double INF = std::numeric_limits<double>::infinity();

Vec3 multiply(const Mat3 &m, const Vec3 &v) {
  return {
      (m[0][0] * v[0]) + (m[0][1] * v[1]) + (m[0][2] * v[2]),
      (m[1][0] * v[0]) + (m[1][1] * v[1]) + (m[1][2] * v[2]),
      (m[2][0] * v[0]) + (m[2][1] * v[1]) + (m[2][2] * v[2]),
  };
}

double toLinear(double c) {
  const double abs = std::abs(c);
  if (abs <= 0.04045) return c / 12.92;
  return std::copysign(std::pow((abs + 0.055) / 1.055, 2.4), c);
}

double toGamma(double c) {
  const double abs = std::abs(c);
  if (abs <= 0.0031308) return c * 12.92;
  return std::copysign((1.055 * std::pow(abs, 1 / 2.4)) - 0.055, c);
}

Vec3 linearOf(const Rgba &c) { return {toLinear(c.r), toLinear(c.g), toLinear(c.b)}; }

Rgba fromLinear(const Vec3 &lin, double alpha) {
  return {.r = toGamma(lin[0]), .g = toGamma(lin[1]), .b = toGamma(lin[2]), .alpha = alpha};
}

double normalizeHue(double deg) {
  const double h = std::fmod(deg, 360);
  return h < 0 ? h + 360 : h;
}

double toDegrees(double rad) { return rad * 180 / std::numbers::pi; }
double toRadians(double deg) { return deg * std::numbers::pi / 180; }

// hue is meaningless below `achromatic` chroma, which would otherwise surface rounding noise
Vec3 toPolar(const Vec3 &v, double achromatic) {
  const double chroma = std::hypot(v[1], v[2]);
  if (chroma < achromatic) return {v[0], 0, 0};
  return {v[0], chroma, normalizeHue(toDegrees(std::atan2(v[2], v[1])))};
}

Vec3 fromPolar(const Vec3 &v) {
  return {v[0], v[1] * std::cos(toRadians(v[2])), v[1] * std::sin(toRadians(v[2]))};
}

Vec3 toLab(const Rgba &c) {
  const auto xyz = multiply(D65_TO_D50, multiply(LINEAR_SRGB_TO_XYZ_D65, linearOf(c)));
  std::array<double, 3> f{};
  for (std::size_t i = 0; i < 3; ++i) {
    const double v = xyz[i] / D50_WHITE[i];
    f[i] = v > LAB_EPSILON ? std::cbrt(v) : ((LAB_KAPPA * v) + 16) / 116;
  }
  return {(116 * f[1]) - 16, 500 * (f[0] - f[1]), 200 * (f[1] - f[2])};
}

Rgba fromLab(const Vec3 &lab, double alpha) {
  const double f1 = (lab[0] + 16) / 116;
  const double f0 = (lab[1] / 500) + f1;
  const double f2 = f1 - (lab[2] / 200);
  const auto component = [](double f) {
    const double cube = f * f * f;
    return cube > LAB_EPSILON ? cube : ((116 * f) - 16) / LAB_KAPPA;
  };
  const double y = lab[0] > LAB_KAPPA * LAB_EPSILON ? f1 * f1 * f1 : lab[0] / LAB_KAPPA;
  const Vec3 xyz = {component(f0) * D50_WHITE[0], y * D50_WHITE[1], component(f2) * D50_WHITE[2]};
  return fromLinear(multiply(XYZ_D65_TO_LINEAR_SRGB, multiply(D50_TO_D65, xyz)), alpha);
}

Vec3 toOklab(const Rgba &c) {
  auto lms = multiply(LINEAR_SRGB_TO_LMS, linearOf(c));
  for (auto &v : lms) {
    v = std::cbrt(v);
  }
  return multiply(LMS_TO_OKLAB, lms);
}

Rgba fromOklab(const Vec3 &lab, double alpha) {
  auto lms = multiply(OKLAB_TO_LMS, lab);
  for (auto &v : lms) {
    v = v * v * v;
  }
  return fromLinear(multiply(LMS_TO_LINEAR_SRGB, lms), alpha);
}

Rgba fromHsl(double hue, double s, double l, double alpha) {
  const auto f = [&](double n) {
    const double k = std::fmod(n + (hue / 30), 12);
    return l - (s * std::min(l, 1 - l) * std::max(-1.0, std::min({k - 3, 9 - k, 1.0})));
  };
  return {.r = f(0), .g = f(8), .b = f(4), .alpha = alpha};
}

Rgba fromHwb(double hue, double white, double black, double alpha) {
  if (white + black >= 1) {
    const double gray = white / (white + black);
    return {.r = gray, .g = gray, .b = gray, .alpha = alpha};
  }
  auto rgb = fromHsl(hue, 1, 0.5, alpha);
  for (double *c : {&rgb.r, &rgb.g, &rgb.b}) {
    *c = (*c * (1 - white - black)) + white;
  }
  return rgb;
}

struct Hsl {
  double hue;
  double s;
  double l;
};

Hsl toHsl(double r, double g, double b) {
  const double max = std::max({r, g, b});
  const double min = std::min({r, g, b});
  const double delta = max - min;
  const double l = (max + min) / 2;
  double hue = 0;
  double s = 0;

  if (delta > 0) {
    s = (l == 0 || l == 1) ? 0 : (max - l) / std::min(l, 1 - l);
    if (max == r) {
      hue = ((g - b) / delta) + (g < b ? 6 : 0);
    } else if (max == g) {
      hue = ((b - r) / delta) + 2;
    } else {
      hue = ((r - g) / delta) + 4;
    }
    hue *= 60;
  }

  return {.hue = hue, .s = s, .l = l};
}

bool equalsIgnoreCase(std::string_view a, std::string_view b) {
  return std::ranges::equal(a, b, [](char x, char y) {
    return std::tolower(static_cast<unsigned char>(x)) == std::tolower(static_cast<unsigned char>(y));
  });
}

class Parser {
public:
  enum class Unit : std::uint8_t { None, Percent, Deg, Rad, Grad, Turn };

  struct Value {
    double number;
    Unit unit;
  };

  struct Arguments {
    std::array<Value, 3> values;
    std::optional<Value> alpha;
    bool legacy;
  };

  explicit Parser(std::string_view text) : m_text(text) {}

  std::string_view identifier() {
    const auto start = m_pos;
    while (!atEnd() && std::isalpha(static_cast<unsigned char>(peek()))) {
      ++m_pos;
    }
    return m_text.substr(start, m_pos - start);
  }

  // `(a b c [/ alpha])` or, with commas, `(a, b, c[, alpha])`, followed by the end of the text
  std::optional<Arguments> arguments() {
    if (!consume('(')) return std::nullopt;

    Arguments args{};

    for (std::size_t i = 0; i < 3; ++i) {
      const bool spaced = skipSpaces();
      if (i == 1) args.legacy = consume(',');
      if (i == 2 && args.legacy && !consume(',')) return std::nullopt;
      if (i > 0 && !args.legacy && !spaced) return std::nullopt;
      skipSpaces();
      auto next = value();
      if (!next) return std::nullopt;
      args.values[i] = *next;
    }

    skipSpaces();
    if (consume(args.legacy ? ',' : '/')) {
      skipSpaces();
      args.alpha = value();
      if (!args.alpha) return std::nullopt;
      skipSpaces();
    }

    if (!consume(')') || !atEnd()) return std::nullopt;
    return args;
  }

private:
  bool atEnd() const { return m_pos >= m_text.size(); }
  char peek() const { return m_text[m_pos]; }

  bool consume(char c) {
    if (atEnd() || peek() != c) return false;
    ++m_pos;
    return true;
  }

  bool skipSpaces() {
    const auto start = m_pos;
    while (!atEnd() && std::isspace(static_cast<unsigned char>(peek()))) {
      ++m_pos;
    }
    return m_pos != start;
  }

  std::optional<double> number() {
    const bool negative = consume('-');
    if (!negative) consume('+');

    double result = 0;
    bool hasDigits = false;

    while (!atEnd() && std::isdigit(static_cast<unsigned char>(peek()))) {
      result = (result * 10) + (peek() - '0');
      hasDigits = true;
      ++m_pos;
    }

    if (consume('.')) {
      double scale = 0.1;
      while (!atEnd() && std::isdigit(static_cast<unsigned char>(peek()))) {
        result += (peek() - '0') * scale;
        scale /= 10;
        hasDigits = true;
        ++m_pos;
      }
    }

    if (!hasDigits || !std::isfinite(result)) return std::nullopt;
    return negative ? -result : result;
  }

  std::optional<Value> value() {
    auto num = number();
    if (!num) return std::nullopt;
    if (consume('%')) return Value{.number = *num, .unit = Unit::Percent};

    const auto unit = identifier();
    if (unit.empty()) return Value{.number = *num, .unit = Unit::None};

    static constexpr std::array<std::pair<std::string_view, Unit>, 4> UNITS = {{
        {"deg", Unit::Deg},
        {"rad", Unit::Rad},
        {"grad", Unit::Grad},
        {"turn", Unit::Turn},
    }};

    for (const auto &[name, u] : UNITS) {
      if (equalsIgnoreCase(unit, name)) return Value{.number = *num, .unit = u};
    }

    return std::nullopt;
  }

  std::string_view m_text;
  std::size_t m_pos = 0;
};

using Value = Parser::Value;
using Unit = Parser::Unit;

std::optional<double> hue(const Value &v) {
  switch (v.unit) {
  case Unit::None:
  case Unit::Deg:
    return normalizeHue(v.number);
  case Unit::Rad:
    return normalizeHue(toDegrees(v.number));
  case Unit::Grad:
    return normalizeHue(v.number * 0.9);
  case Unit::Turn:
    return normalizeHue(v.number * 360);
  case Unit::Percent:
    return std::nullopt;
  }
  return std::nullopt;
}

// a plain number, or a percentage of `percentScale`, within [min, max] once scaled
std::optional<double> scalar(const Value &v, double percentScale, double min, double max) {
  double n = 0;
  if (v.unit == Unit::None) {
    n = v.number;
  } else if (v.unit == Unit::Percent) {
    n = v.number / 100 * percentScale;
  } else {
    return std::nullopt;
  }
  if (n < min || n > max) return std::nullopt;
  return n;
}

std::optional<double> percent(const Value &v) {
  if (v.unit != Unit::Percent || v.number < 0 || v.number > 100) return std::nullopt;
  return v.number / 100;
}

std::optional<double> alphaOf(const std::optional<Value> &v) {
  if (!v) return 1.0;
  return scalar(*v, 1, 0, 1);
}

std::optional<int> hexDigit(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  const char lower = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  if (lower >= 'a' && lower <= 'f') return lower - 'a' + 10;
  return std::nullopt;
}

std::optional<Rgba> parseHex(std::string_view digits) {
  const auto size = digits.size();
  if (size != 3 && size != 4 && size != 6 && size != 8) return std::nullopt;

  const bool shortForm = size <= 4;
  const std::size_t channels = shortForm ? size : size / 2;
  std::array<double, 4> values = {0, 0, 0, 255};

  for (std::size_t i = 0; i < channels; ++i) {
    if (shortForm) {
      auto d = hexDigit(digits[i]);
      if (!d) return std::nullopt;
      values[i] = (*d * 16) + *d;
    } else {
      auto hi = hexDigit(digits[i * 2]);
      auto lo = hexDigit(digits[(i * 2) + 1]);
      if (!hi || !lo) return std::nullopt;
      values[i] = (*hi * 16) + *lo;
    }
  }

  return Rgba{.r = values[0] / 255, .g = values[1] / 255, .b = values[2] / 255, .alpha = values[3] / 255};
}

std::optional<Rgba> parseRgb(const Parser::Arguments &args, double alpha) {
  std::array<double, 3> channels{};
  for (std::size_t i = 0; i < 3; ++i) {
    auto c = scalar(args.values[i], 255, 0, 255);
    if (!c) return std::nullopt;
    channels[i] = *c / 255;
  }
  return Rgba{.r = channels[0], .g = channels[1], .b = channels[2], .alpha = alpha};
}

std::optional<Rgba> parseHsl(const Parser::Arguments &args, double alpha) {
  auto h = hue(args.values[0]);
  auto s = percent(args.values[1]);
  auto l = percent(args.values[2]);
  if (!h || !s || !l) return std::nullopt;
  return fromHsl(*h, *s, *l, alpha);
}

std::optional<Rgba> parseHwb(const Parser::Arguments &args, double alpha) {
  auto h = hue(args.values[0]);
  auto w = percent(args.values[1]);
  auto b = percent(args.values[2]);
  if (!h || !w || !b) return std::nullopt;
  return fromHwb(*h, *w, *b, alpha);
}

std::optional<Rgba> parseLab(const Parser::Arguments &args, double alpha) {
  auto l = scalar(args.values[0], 100, 0, 100);
  auto a = scalar(args.values[1], LAB_AB_PERCENT_SCALE, -INF, INF);
  auto b = scalar(args.values[2], LAB_AB_PERCENT_SCALE, -INF, INF);
  if (!l || !a || !b) return std::nullopt;
  return fromLab({*l, *a, *b}, alpha);
}

std::optional<Rgba> parseLch(const Parser::Arguments &args, double alpha) {
  auto l = scalar(args.values[0], 100, 0, 100);
  auto c = scalar(args.values[1], LCH_CHROMA_PERCENT_SCALE, 0, INF);
  auto h = hue(args.values[2]);
  if (!l || !c || !h) return std::nullopt;
  return fromLab(fromPolar({*l, *c, *h}), alpha);
}

std::optional<Rgba> parseOklab(const Parser::Arguments &args, double alpha) {
  auto l = scalar(args.values[0], 1, 0, 1);
  auto a = scalar(args.values[1], OKLAB_AB_PERCENT_SCALE, -INF, INF);
  auto b = scalar(args.values[2], OKLAB_AB_PERCENT_SCALE, -INF, INF);
  if (!l || !a || !b) return std::nullopt;
  return fromOklab({*l, *a, *b}, alpha);
}

std::optional<Rgba> parseOklch(const Parser::Arguments &args, double alpha) {
  auto l = scalar(args.values[0], 1, 0, 1);
  auto c = scalar(args.values[1], OKLAB_AB_PERCENT_SCALE, 0, INF);
  auto h = hue(args.values[2]);
  if (!l || !c || !h) return std::nullopt;
  return fromOklab(fromPolar({*l, *c, *h}), alpha);
}

struct Function {
  std::string_view name;
  Notation notation;
  bool allowsLegacy;
  std::optional<Rgba> (*parse)(const Parser::Arguments &, double);
};

constexpr auto FUNCTIONS = std::to_array<Function>({
    {"rgb", Notation::Rgb, true, parseRgb},
    {"rgba", Notation::Rgb, true, parseRgb},
    {"hsl", Notation::Hsl, true, parseHsl},
    {"hsla", Notation::Hsl, true, parseHsl},
    {"hwb", Notation::Hwb, false, parseHwb},
    {"lab", Notation::Lab, false, parseLab},
    {"lch", Notation::Lch, false, parseLch},
    {"oklab", Notation::Oklab, false, parseOklab},
    {"oklch", Notation::Oklch, false, parseOklch},
});

std::string_view trim(std::string_view text) {
  const auto isSpace = [](char c) { return std::isspace(static_cast<unsigned char>(c)) != 0; };
  while (!text.empty() && isSpace(text.front())) {
    text.remove_prefix(1);
  }
  while (!text.empty() && isSpace(text.back())) {
    text.remove_suffix(1);
  }
  return text;
}

// fixed precision without trailing zeros
std::string num(double value, int decimals) {
  auto str = std::format("{:.{}f}", value, decimals);
  if (str.contains('.')) {
    while (str.back() == '0') {
      str.pop_back();
    }
    if (str.back() == '.') str.pop_back();
  }
  if (str == "-0") return "0";
  return str;
}

std::string hueStr(double deg) {
  const auto str = num(deg, 1);
  return str == "360" ? "0" : str;
}

double clamp01(double v) { return std::clamp(v, 0.0, 1.0); }
int byte(double v) { return static_cast<int>(std::lround(clamp01(v) * 255)); }

std::string alphaSuffix(double alpha) {
  if (alpha >= 1) return {};
  return std::format(" / {}%", num(alpha * 100, 1));
}

std::string appleColor(std::string_view type, const Rgba &c) {
  return std::format("{}(red: {}, green: {}, blue: {}, alpha: {})", type, num(clamp01(c.r), 3),
                     num(clamp01(c.g), 3), num(clamp01(c.b), 3), num(c.alpha, 3));
}

} // namespace

std::optional<Parsed> parse(std::string_view text) {
  text = trim(text);
  if (text.empty()) return std::nullopt;

  if (text.front() == '#') {
    auto rgba = parseHex(text.substr(1));
    if (!rgba) return std::nullopt;
    return Parsed{.color = *rgba, .notation = Notation::Hex};
  }

  Parser parser(text);
  const auto name = parser.identifier();
  const auto fn =
      std::ranges::find_if(FUNCTIONS, [&](const Function &f) { return equalsIgnoreCase(name, f.name); });
  if (fn == FUNCTIONS.end()) return std::nullopt;

  const auto args = parser.arguments();
  if (!args || (args->legacy && !fn->allowsLegacy)) return std::nullopt;

  const auto alpha = alphaOf(args->alpha);
  if (!alpha) return std::nullopt;

  auto rgba = fn->parse(*args, *alpha);
  if (!rgba || !std::isfinite(rgba->r) || !std::isfinite(rgba->g) || !std::isfinite(rgba->b)) {
    return std::nullopt;
  }
  return Parsed{.color = *rgba, .notation = fn->notation};
}

std::string format(const Rgba &c, Format format) {
  const double alpha = clamp01(c.alpha);
  const double r = clamp01(c.r);
  const double g = clamp01(c.g);
  const double b = clamp01(c.b);

  switch (format) {
  case Format::Hex:
    return std::format("#{:02X}{:02X}{:02X}", byte(r), byte(g), byte(b));
  case Format::HexAlpha:
    return std::format("#{:02X}{:02X}{:02X}{:02X}", byte(r), byte(g), byte(b), byte(alpha));
  case Format::Rgba:
    return std::format("rgba({}, {}, {}, {})", byte(r), byte(g), byte(b), num(alpha, 3));
  case Format::RgbaPercent:
    return std::format("rgba({}%, {}%, {}%, {})", num(r * 100, 1), num(g * 100, 1), num(b * 100, 1),
                       num(alpha, 3));
  case Format::RgbCss4:
    return std::format("rgb({} {} {}{})", byte(r), byte(g), byte(b), alphaSuffix(alpha));
  case Format::Hsl: {
    const auto hsl = toHsl(r, g, b);
    return std::format("hsl({}deg, {}%, {}%)", hueStr(hsl.hue), num(hsl.s * 100, 1), num(hsl.l * 100, 1));
  }
  case Format::Hsla: {
    const auto hsl = toHsl(r, g, b);
    return std::format("hsla({}deg, {}%, {}%, {})", hueStr(hsl.hue), num(hsl.s * 100, 1), num(hsl.l * 100, 1),
                       num(alpha, 3));
  }
  case Format::HslCss4: {
    const auto hsl = toHsl(r, g, b);
    return std::format("hsl({}deg {}% {}%{})", hueStr(hsl.hue), num(hsl.s * 100, 1), num(hsl.l * 100, 1),
                       alphaSuffix(alpha));
  }
  case Format::Hwb: {
    const auto hsl = toHsl(r, g, b);
    const double white = std::min({r, g, b});
    const double black = 1 - std::max({r, g, b});
    return std::format("hwb({}deg {}% {}%{})", hueStr(hsl.hue), num(white * 100, 1), num(black * 100, 1),
                       alphaSuffix(alpha));
  }
  case Format::Lab: {
    const auto lab = toLab(c);
    return std::format("lab({}% {} {}{})", num(lab[0], 1), num(lab[1], 1), num(lab[2], 1),
                       alphaSuffix(alpha));
  }
  case Format::Lch: {
    const auto lch = toPolar(toLab(c), 0.05);
    return std::format("lch({}% {} {}deg{})", num(lch[0], 1), num(lch[1], 1), hueStr(lch[2]),
                       alphaSuffix(alpha));
  }
  case Format::Oklab: {
    const auto lab = toOklab(c);
    return std::format("oklab({}% {} {}{})", num(lab[0] * 100, 1), num(lab[1], 3), num(lab[2], 3),
                       alphaSuffix(alpha));
  }
  case Format::Oklch: {
    const auto lch = toPolar(toOklab(c), 0.0005);
    return std::format("oklch({}% {} {}deg{})", num(lch[0] * 100, 1), num(lch[1], 3), hueStr(lch[2]),
                       alphaSuffix(alpha));
  }
  case Format::NSColor:
    return appleColor("NSColor", {.r = r, .g = g, .b = b, .alpha = alpha});
  case Format::UIColor:
    return appleColor("UIColor", {.r = r, .g = g, .b = b, .alpha = alpha});
  }

  return {};
}

std::string_view notationName(Notation notation) {
  switch (notation) {
  case Notation::Hex:
    return "HEX";
  case Notation::Rgb:
    return "RGB";
  case Notation::Hsl:
    return "HSL";
  case Notation::Hwb:
    return "HWB";
  case Notation::Lab:
    return "Lab";
  case Notation::Lch:
    return "LCH";
  case Notation::Oklab:
    return "Oklab";
  case Notation::Oklch:
    return "Oklch";
  }
  return {};
}

} // namespace color
