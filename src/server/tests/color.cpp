#include <QTest>
#include "utils/color.hpp"

using color::Format;
using color::Notation;

class ColorTest : public QObject {
  Q_OBJECT

  static std::string hex(std::string_view input) {
    auto parsed = color::parse(input);
    return parsed ? color::format(parsed->color, Format::HexAlpha) : std::string("invalid");
  }

  static std::string as(std::string_view input, Format format) {
    auto parsed = color::parse(input);
    return parsed ? color::format(parsed->color, format) : std::string("invalid");
  }

private slots:
  void parsesHex() {
    QCOMPARE(hex("#f60"), "#FF6600FF");
    QCOMPARE(hex("#F60"), "#FF6600FF");
    QCOMPARE(hex("#ff6600"), "#FF6600FF");
    QCOMPARE(hex("#FF6600"), "#FF6600FF");
    QCOMPARE(hex("#ff660080"), "#FF660080");
    QCOMPARE(hex("#f608"), "#FF660088");
    QCOMPARE(hex("  #ff6600  "), "#FF6600FF");
    QCOMPARE(color::parse("#ff6600")->notation, Notation::Hex);
  }

  void parsesRgb() {
    for (const auto *input : {"rgb(255, 102, 0)", "rgb(255,102,0)", "rgb(255 102 0)", "RGB(255, 102, 0)",
                              "rgb(100%, 40%, 0%)", "  rgb( 255 ,  102 , 0 )  ", "rgba(255 102 0)"}) {
      QCOMPARE(hex(input), "#FF6600FF");
      QCOMPARE(color::parse(input)->notation, Notation::Rgb);
    }
    for (const auto *input : {"rgba(255, 102, 0, 0.5)", "rgba(255,102,0,.5)", "rgb(255 102 0 / 50%)",
                              "rgb(255 102 0 / 0.5)", "rgb(255, 102, 0, 0.5)"}) {
      QCOMPARE(hex(input), "#FF660080");
    }
  }

  void parsesHslAndHwb() {
    for (const auto *input :
         {"hsl(24, 100%, 50%)", "hsl(24deg 100% 50%)", "HSL(24DEG, 100%, 50%)", "hsl(0.0666667turn 100% 50%)",
          "hsl(26.6667grad 100% 50%)", "hsl(384 100% 50%)", "hsl(-336 100% 50%)"}) {
      QCOMPARE(hex(input), "#FF6600FF");
      QCOMPARE(color::parse(input)->notation, Notation::Hsl);
    }
    QCOMPARE(hex("hsla(24, 100%, 50%, 0.5)"), "#FF660080");
    QCOMPARE(hex("hsl(24 100% 50% / 0.5)"), "#FF660080");
    QCOMPARE(hex("hwb(24 0% 0%)"), "#FF6600FF");
    QCOMPARE(hex("hwb(24deg 0% 0% / 50%)"), "#FF660080");
    QCOMPARE(hex("hwb(0 60% 60%)"), "#808080FF");
  }

  void parsesLabFamily() {
    QCOMPARE(as("lab(62 60 70)", Format::Lab), "lab(62% 60 70)");
    QCOMPARE(as("lab(62% 48% 56%)", Format::Lab), "lab(62% 60 70)");
    QCOMPARE(as("lch(62 92 49)", Format::Lch), "lch(62% 92 49deg)");
    QCOMPARE(as("oklab(0.7 0.14 0.14)", Format::Oklab), "oklab(70% 0.14 0.14)");
    QCOMPARE(as("oklab(70% 35% 35%)", Format::Oklab), "oklab(70% 0.14 0.14)");
    QCOMPARE(as("oklch(0.7 0.2 45)", Format::Oklch), "oklch(70% 0.2 45deg)");
    QCOMPARE(as("oklch(70% 0.2 45deg / 0.25)", Format::Oklch), "oklch(70% 0.2 45deg / 25%)");
    QCOMPARE(color::parse("oklch(0.7 0.2 45)")->notation, Notation::Oklch);
  }

  void rejectsNonColors() {
    for (const auto *input : {"",
                              "ff6600",
                              "FF6600",
                              "#",
                              "#ff",
                              "#ff660",
                              "#ff6600f",
                              "# ff6600",
                              "#ggg",
                              "0xff6600",
                              "red",
                              "blue",
                              "green",
                              "Red",
                              "tomato",
                              "transparent",
                              "rebeccapurple",
                              "rgb",
                              "rgb(",
                              "rgb(255,",
                              "rgb(255, 102, 0",
                              "rgb(255, 102)",
                              "rgb(255, 102, 0, 0.5, 1)",
                              "rgb(300, 0, 0)",
                              "rgb(-1, 0, 0)",
                              "rgb(255, 102 0)",
                              "rgb(255 102 0, 0.5)",
                              "rgb(255, 102, 0 / 50%)",
                              "rgb (255, 102, 0)",
                              "rgb(255, 102, 0) x",
                              "rgb(255 102 0 / 2)",
                              "rgb(10deg 0 0)",
                              "hsl(24, 100, 50)",
                              "hsl(24%, 100%, 50%)",
                              "hsl(24, 120%, 50%)",
                              "hwb(24, 0%, 0%)",
                              "lab(62, 60, 70)",
                              "lab(120 0 0)",
                              "lch(62 -1 49)",
                              "oklch(2 0.2 45)",
                              "#ff6600 + 1",
                              "rgb(1e3, 0, 0)",
                              "cmyk(0, 0, 0, 0)",
                              "2 + 2",
                              "rgb(255,102,0,)",
                              "rgb(,255,102,0)",
                              "rgb(1.2.3 0)",
                              "rgb(1+2+3)",
                              "rgb(10%20%30%)",
                              "rgb(255 102 0 /)",
                              "rgb(255 102 0 / 50% / 1)",
                              "hsl(none 100% 50%)",
                              "rgb(.)",
                              "rgb(- 0 0)"}) {
      QVERIFY2(!color::parse(input), input);
    }
  }

  void rejectsNumbersThatOverflow() {
    const std::string huge(400, '9');
    for (const auto &input :
         {"lab(50 " + huge + " 0)", "oklab(0.5 0 " + huge + ")", "lch(50 " + huge + " 0)",
          "oklch(0.5 " + huge + " 0)", "rgb(" + huge + " 0 0)", "hsl(" + huge + " 50% 50%)"}) {
      QVERIFY2(!color::parse(input), input.c_str());
    }
  }

  void acceptsSlashWithoutSpacesAndTabs() {
    QCOMPARE(hex("rgb(255 102 0/50%)"), "#FF660080");
    QCOMPARE(hex("rgb(255\t102\t0)"), "#FF6600FF");
    QCOMPARE(hex("rgb(255 , 102 , 0)"), "#FF6600FF");
  }

  void formatsOpaqueColor() {
    const auto c = color::parse("#ff6600")->color;
    QCOMPARE(color::format(c, Format::Hex), "#FF6600");
    QCOMPARE(color::format(c, Format::HexAlpha), "#FF6600FF");
    QCOMPARE(color::format(c, Format::Rgba), "rgba(255, 102, 0, 1)");
    QCOMPARE(color::format(c, Format::RgbaPercent), "rgba(100%, 40%, 0%, 1)");
    QCOMPARE(color::format(c, Format::RgbCss4), "rgb(255 102 0)");
    QCOMPARE(color::format(c, Format::Hsl), "hsl(24deg, 100%, 50%)");
    QCOMPARE(color::format(c, Format::Hsla), "hsla(24deg, 100%, 50%, 1)");
    QCOMPARE(color::format(c, Format::HslCss4), "hsl(24deg 100% 50%)");
    QCOMPARE(color::format(c, Format::Hwb), "hwb(24deg 0% 0%)");
    QCOMPARE(color::format(c, Format::Lab), "lab(63.2% 57.1 72.6)");
    QCOMPARE(color::format(c, Format::Lch), "lch(63.2% 92.4 51.9deg)");
    QCOMPARE(color::format(c, Format::Oklab), "oklab(69.6% 0.148 0.141)");
    QCOMPARE(color::format(c, Format::Oklch), "oklch(69.6% 0.204 43.5deg)");
    QCOMPARE(color::format(c, Format::NSColor), "NSColor(red: 1, green: 0.4, blue: 0, alpha: 1)");
    QCOMPARE(color::format(c, Format::UIColor), "UIColor(red: 1, green: 0.4, blue: 0, alpha: 1)");
  }

  void formatsTranslucentColor() {
    const auto c = color::parse("rgba(255, 102, 0, 0.5)")->color;
    QCOMPARE(color::format(c, Format::Hex), "#FF6600");
    QCOMPARE(color::format(c, Format::HexAlpha), "#FF660080");
    QCOMPARE(color::format(c, Format::Rgba), "rgba(255, 102, 0, 0.5)");
    QCOMPARE(color::format(c, Format::RgbaPercent), "rgba(100%, 40%, 0%, 0.5)");
    QCOMPARE(color::format(c, Format::RgbCss4), "rgb(255 102 0 / 50%)");
    QCOMPARE(color::format(c, Format::Hsla), "hsla(24deg, 100%, 50%, 0.5)");
    QCOMPARE(color::format(c, Format::HslCss4), "hsl(24deg 100% 50% / 50%)");
    QCOMPARE(color::format(c, Format::Hwb), "hwb(24deg 0% 0% / 50%)");
    QCOMPARE(color::format(c, Format::Lab), "lab(63.2% 57.1 72.6 / 50%)");
    QCOMPARE(color::format(c, Format::Oklch), "oklch(69.6% 0.204 43.5deg / 50%)");
    QCOMPARE(color::format(c, Format::UIColor), "UIColor(red: 1, green: 0.4, blue: 0, alpha: 0.5)");
    QCOMPARE(as("#ff660080", Format::Rgba), "rgba(255, 102, 0, 0.502)");
  }

  void formatsAchromaticWithoutHueNoise() {
    QCOMPARE(as("#ffffff", Format::Oklch), "oklch(100% 0 0deg)");
    QCOMPARE(as("#808080", Format::Lch), "lch(53.6% 0 0deg)");
    QCOMPARE(as("#000", Format::Hsl), "hsl(0deg, 0%, 0%)");
  }

  void clampsOutOfGamutSrgbOutputs() {
    const auto c = color::parse("oklch(0.7 0.3 145)")->color;
    QVERIFY(c.r < 0);
    QCOMPARE(color::format(c, Format::Rgba).find('-'), std::string::npos);
    QCOMPARE(color::format(c, Format::Oklch), "oklch(70% 0.3 145deg)");
  }
};

QTEST_GUILESS_MAIN(ColorTest)
#include "color.moc"
