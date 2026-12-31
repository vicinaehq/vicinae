#include "theme-file.hpp"
#include "common/types.hpp"
#include <algorithm>
#include <expected>
#include "theme/theme.hpp"
#include "theme/colors.hpp"
#include "theme/contrast-helper.hpp"
#include "utils.hpp"
#include <filesystem>
#include <qfont.h>
#include <qguiapplication.h>
#include <qjsondocument.h>
#include <qjsonobject.h>
#include <qlogging.h>
#include <qobjectdefs.h>
#include <qpalette.h>

namespace fs = std::filesystem;

// clang-format on

namespace {

// Only the Windows and macOS platform themes fill `QPalette::Accent`. Elsewhere it holds a Qt
// default, and `Highlight` is the role that KDE fills with the desktop's accent.
constexpr QPalette::ColorRole ACCENT_ROLE =
#if defined(Q_OS_WIN) || defined(Q_OS_MACOS)
    QPalette::Accent;
#else
    QPalette::Highlight;
#endif

std::optional<QColor> systemColor(SystemColor color) {
  const QPalette palette = QGuiApplication::palette();
  const QPalette::ColorRole role = color == SystemColor::Accent ? ACCENT_ROLE : QPalette::Highlight;
  const QColor value = palette.brush(QPalette::Active, role).color();

  if (!value.isValid()) return {};
  return value;
}

} // namespace

void ThemeFile::setParent(const std::shared_ptr<ThemeFile> &file) { m_parent = file; }

const QString &ThemeFile::id() const { return m_data.id; }
const QString &ThemeFile::name() const { return m_data.name; }
const QString &ThemeFile::inherits() const { return m_data.inherits; }
ThemeVariant ThemeFile::variant() const { return m_data.variant; }
const QString &ThemeFile::description() const { return m_data.description; }
const ThemeFile::Icon &ThemeFile::icon() const { return m_data.icon; }
bool ThemeFile::isLight() const { return variant() == ThemeVariant::Light; }
bool ThemeFile::isDark() const { return variant() == ThemeVariant::Dark; }

QColor ThemeFile::resolve(const ColorLike &color) const {
  return std::visit(
      overloads{
          [](const QColor &c) { return c; },
          [](const QString &s) { return Utils::colorFromString(s); },
          [this](SemanticColor c) { return resolve(c); },
          [this](const DynamicColor &d) { return Utils::colorFromString(isLight() ? d.light : d.dark); },
      },
      color);
}

QColor ThemeFile::resolve(SemanticColor color) const {
  if (auto it = m_data.semantics.find(color); it != m_data.semantics.end()) {
    auto visitor =
        overloads{[](const QColor &color) { return color; },
                  [&](const ColorRef &ref) {
                    if (ref.color == color) { return inherit(ref.color); }
                    return applyModifiers(resolve(ref.color), ref.opacity, ref.lighter, ref.darker);
                  },
                  [&](const SystemRef &ref) {
                    if (auto value = systemColor(ref.color)) {
                      return applyModifiers(*value, ref.opacity, ref.lighter, ref.darker);
                    }
                    if (!ref.fallback) { return inherit(color); }
                    return applyModifiers(*ref.fallback, ref.opacity, ref.lighter, ref.darker);
                  }};

    auto color = std::visit(visitor, it->second);
    return color;
  }
  return deriveSemantic(color);
}

QString ThemeFile::resolveAsString(SemanticColor color) const { return Utils::rgbaFromColor(resolve(color)); }

ThemeFile ThemeFile::vicinaeDark() {
  InitData data;
  data.id = "vicinae-dark";
  data.name = "Vicinae Inkwell";
  data.variant = ThemeVariant::Dark;
  data.description = "Cool ink grounds, with your system accent";
  data.semantics = {
      {SemanticColor::Background, QColor("#0f1014")},
      {SemanticColor::SecondaryBackground, QColor("#15161b")},
      {SemanticColor::ListItemSelectionBackground, QColor("#272831")},
      {SemanticColor::GridItemBackground, QColor("#1b1c22")},
      {SemanticColor::Foreground, QColor("#e7e5e4")},
      {SemanticColor::BackgroundBorder, QColor("#373842")},
      {SemanticColor::Accent, SystemRef{.color = SystemColor::Accent, .fallback = QColor("#b8944e")}},
      {SemanticColor::LinkDefault, QColor("#c9a76e")},
      {SemanticColor::TextSelectionBackground, QColor("#264f78")},
      {SemanticColor::TextSelectionForeground, QColor("#e7e5e4")},

      {SemanticColor::Red, QColor("#B9543B")},
      {SemanticColor::Orange, QColor("#F0883E")},
      {SemanticColor::Yellow, QColor("#c9a76e")},
      {SemanticColor::Green, QColor("#3A9C61")},
      {SemanticColor::Cyan, QColor("#6a8a7c")},
      {SemanticColor::Blue, QColor("#2F6FED")},
      {SemanticColor::Magenta, QColor("#BC8CFF")},
      {SemanticColor::Purple, QColor("#BC8CFF")},

      {SemanticColor::SyntaxKeyword, QColor("#8eb7e8")},
      {SemanticColor::SyntaxControlFlow, QColor("#c6a0db")},
      {SemanticColor::SyntaxFunction, QColor("#e6c384")},
      {SemanticColor::SyntaxType, QColor("#7fc5c0")},
      {SemanticColor::SyntaxString, QColor("#b2c98f")},
      {SemanticColor::SyntaxNumber, QColor("#e9aa80")},
      {SemanticColor::SyntaxConstant, QColor("#c4a7e7")},
      {SemanticColor::SyntaxAttribute, QColor("#9abfdd")},
      {SemanticColor::SyntaxPreprocessor, QColor("#d99ca7")},
      {SemanticColor::SyntaxSpecial, QColor("#e6c384")},
      {SemanticColor::SyntaxError, QColor("#ef8b82")},
      {SemanticColor::SyntaxComment, QColor("#868b98")},
      {SemanticColor::SyntaxHeading, QColor("#e6c384")},
      {SemanticColor::SyntaxEmphasis, QColor("#d99ca7")},
      {SemanticColor::SyntaxLink, QColor("#7fc5c0")},
      {SemanticColor::SyntaxLinkTarget, QColor("#96a9c8")},
      {SemanticColor::SyntaxInlineCode, QColor("#e9aa80")},
      {SemanticColor::SyntaxMarker, QColor("#8eb7e8")},
  };

  return ThemeFile(data);
}

ThemeFile ThemeFile::vicinaeLight() {
  InitData data;
  data.id = "vicinae-light";
  data.variant = ThemeVariant::Light;
  data.name = "Vicinae Sandstone";
  data.description = "Warm cream grounds, with your system accent";
  data.semantics = {
      {SemanticColor::Background, QColor("#faf8f4")},
      {SemanticColor::SecondaryBackground, QColor("#f0ece5")},
      {SemanticColor::ListItemSelectionBackground, QColor("#cac0aa")},
      {SemanticColor::Foreground, QColor("#1c1917")},
      {SemanticColor::BackgroundBorder, QColor("#82807a")},
      {SemanticColor::GridItemBackground, QColor("#e6e1d5")},
      {SemanticColor::Accent, SystemRef{.color = SystemColor::Accent, .fallback = QColor("#8a6d35")}},
      {SemanticColor::LinkDefault, QColor("#7a6132")},
      {SemanticColor::TextSelectionBackground, QColor("#add6ff")},
      {SemanticColor::TextSelectionForeground, QColor("#1c1917")},

      {SemanticColor::Red, QColor("#b9543b")},
      {SemanticColor::Orange, QColor("#c97a30")},
      {SemanticColor::Yellow, QColor("#9a7b3f")},
      {SemanticColor::Green, QColor("#2d7a4d")},
      {SemanticColor::Cyan, QColor("#44635a")},
      {SemanticColor::Blue, QColor("#1F6FEB")},
      {SemanticColor::Magenta, QColor("#8B6EBF")},
      {SemanticColor::Purple, QColor("#8B6EBF")},

      {SemanticColor::SyntaxKeyword, QColor("#245c9a")},
      {SemanticColor::SyntaxControlFlow, QColor("#8353a6")},
      {SemanticColor::SyntaxFunction, QColor("#805c1a")},
      {SemanticColor::SyntaxType, QColor("#236c70")},
      {SemanticColor::SyntaxString, QColor("#50702d")},
      {SemanticColor::SyntaxNumber, QColor("#9b4b24")},
      {SemanticColor::SyntaxConstant, QColor("#8052a6")},
      {SemanticColor::SyntaxAttribute, QColor("#316b8b")},
      {SemanticColor::SyntaxPreprocessor, QColor("#9b4e62")},
      {SemanticColor::SyntaxSpecial, QColor("#96651e")},
      {SemanticColor::SyntaxError, QColor("#b43932")},
      {SemanticColor::SyntaxComment, QColor("#716e69")},
      {SemanticColor::SyntaxHeading, QColor("#805c1a")},
      {SemanticColor::SyntaxEmphasis, QColor("#9b4e62")},
      {SemanticColor::SyntaxLink, QColor("#236c70")},
      {SemanticColor::SyntaxLinkTarget, QColor("#596a84")},
      {SemanticColor::SyntaxInlineCode, QColor("#9b4b24")},
      {SemanticColor::SyntaxMarker, QColor("#245c9a")},
  };

  return ThemeFile(data);
}

QColor ThemeFile::inherit(SemanticColor color) const {
  return m_parent ? m_parent->resolve(color) : QColor();
}

QColor ThemeFile::deriveSemantic(SemanticColor color) const {
  switch (color) {
  case SemanticColor::SyntaxKeyword:
    return resolve(SemanticColor::Blue);
  case SemanticColor::SyntaxControlFlow:
    return resolve(SemanticColor::Purple);
  case SemanticColor::SyntaxFunction:
    return resolve(SemanticColor::Yellow);
  case SemanticColor::SyntaxType:
    return resolve(SemanticColor::Cyan);
  case SemanticColor::SyntaxString:
    return resolve(SemanticColor::Green);
  case SemanticColor::SyntaxNumber:
    return resolve(SemanticColor::Orange);
  case SemanticColor::SyntaxConstant:
    return resolve(SemanticColor::Purple);
  case SemanticColor::SyntaxAttribute:
    return resolve(SemanticColor::Cyan);
  case SemanticColor::SyntaxPreprocessor:
    return resolve(SemanticColor::Magenta);
  case SemanticColor::SyntaxSpecial:
    return resolve(SemanticColor::Yellow);
  case SemanticColor::SyntaxError:
    return resolve(SemanticColor::Red);
  case SemanticColor::SyntaxComment:
    return resolve(SemanticColor::TextMuted);
  case SemanticColor::SyntaxHeading:
    return resolve(SemanticColor::Accent);
  case SemanticColor::SyntaxEmphasis:
    return resolve(SemanticColor::Magenta);
  case SemanticColor::SyntaxLink:
    return resolve(SemanticColor::Cyan);
  case SemanticColor::SyntaxLinkTarget:
    return resolve(SemanticColor::Blue);
  case SemanticColor::SyntaxInlineCode:
    return resolve(SemanticColor::Orange);
  case SemanticColor::SyntaxMarker:
    return resolve(SemanticColor::Blue);

  case SemanticColor::LinkDefault:
    return resolve(SemanticColor::Blue);
  case SemanticColor::LinkVisited:
    return resolve(SemanticColor::Purple);

  case SemanticColor::LoadingBar:
    return resolve(SemanticColor::TextMuted);
  case SemanticColor::DynamicToastSpinner:
    return resolve(SemanticColor::Foreground);

  case SemanticColor::ListItemSelectionForeground:
    return resolve(SemanticColor::Foreground);

  case SemanticColor::ListItemSecondarySelectionForeground:
    return resolve(SemanticColor::ListItemSelectionForeground);
  case SemanticColor::ListItemSecondarySelectionBackground:
    return resolve(SemanticColor::ListItemSelectionBackground);
  case SemanticColor::ListItemSecondaryHoverForeground:
    return resolve(SemanticColor::ListItemSecondarySelectionForeground);
  case SemanticColor::ListItemSecondaryHoverBackground:
    return isDark() ? resolve(SemanticColor::ListItemSecondarySelectionBackground).darker(110)
                    : mix(resolve(SemanticColor::ListItemSecondarySelectionBackground),
                          resolve(SemanticColor::Background), 0.25f);

  case ButtonPrimaryBackground:
    return withAlphaF(resolve(SemanticColor::ListItemSelectionBackground), 0.7);
  case ButtonPrimaryForeground:
    return resolve(SemanticColor::Foreground);
  case ButtonPrimaryHoverBackground:
    return withAlphaF(resolve(SemanticColor::ButtonPrimaryBackground), 0.7);
  case ButtonPrimaryHoverForeground:
    return resolve(SemanticColor::ButtonPrimaryBackground);
  case SemanticColor::ButtonPrimaryFocusOutline:
    return resolve(SemanticColor::InputBorderFocus);

  case SemanticColor::ScrollBarBackground:
    return withAlphaF(resolve(SemanticColor::Foreground), 0.25);
  case SemanticColor::SecondaryScrollBarBackground:
    return resolve(SemanticColor::ScrollBarBackground);

  case SemanticColor::PopoverBackground:
    return resolve(SemanticColor::Background);
  case SemanticColor::PopoverBorder:
    return resolve(SemanticColor::MainWindowBorder);

  case SemanticColor::TooltipBackground:
    return resolve(SemanticColor::PopoverBackground);
  case SemanticColor::TooltipBorder:
    return resolve(SemanticColor::PopoverBorder);
  case SemanticColor::TooltipForeground:
    return resolve(SemanticColor::Foreground);

  case SemanticColor::SecondaryBackgroundBorder:
    return resolve(SemanticColor::BackgroundBorder).lighter();
  case SemanticColor::ListItemSelectionBackground:
    return resolve(SemanticColor::SecondaryBackground);
  case SemanticColor::ListItemHoverBackground:
    return isDark() ? resolve(SemanticColor::ListItemSelectionBackground).darker(110)
                    : mix(resolve(SemanticColor::ListItemSelectionBackground),
                          resolve(SemanticColor::Background), 0.25f);
  case SemanticColor::ListItemHoverForegroud:
    return resolve(SemanticColor::Foreground);

  case SemanticColor::GridItemBackground:
    return resolve(SemanticColor::SecondaryBackground);
  case SemanticColor::GridItemSelectionOutline:
    return resolve(SemanticColor::Foreground);
  case SemanticColor::GridItemHoverOutline:
    return resolve(SemanticColor::GridItemSelectionOutline);

  case SemanticColor::AccentForeground: {
    const QColor accent = resolve(SemanticColor::Accent);
    const QColor black(Qt::black);
    const QColor white(Qt::white);

    return ContrastHelper::getContrastRatio(accent, black) > ContrastHelper::getContrastRatio(accent, white)
               ? black
               : white;
  }

  case SemanticColor::TextSelectionBackground:
    return resolve(SemanticColor::Accent);
  case SemanticColor::TextSelectionForeground:
    return resolve(SemanticColor::AccentForeground);

  case SemanticColor::InputBackground:
    return resolve(SemanticColor::GridItemBackground);
  case SemanticColor::InputBorder:
    return resolve(SemanticColor::BackgroundBorder);
  case SemanticColor::InputBorderFocus:
    return mix(resolve(SemanticColor::InputBorder), resolve(SemanticColor::Foreground), 0.4f);
  case SemanticColor::InputBorderError:
    return resolve(SemanticColor::Red);
  case SemanticColor::TextPlaceholder:
    return withAlphaF(resolve(SemanticColor::TextPrimary), 0.6);

  case SemanticColor::Accent:
    return resolve(SemanticColor::Blue);

  case SemanticColor::TextPrimary:
    return resolve(SemanticColor::Foreground);
  case SemanticColor::TextMuted:
    return withAlphaF(resolve(SemanticColor::TextPrimary), 0.7);
  case SemanticColor::TextDanger:
    return resolve(SemanticColor::Red);
  case SemanticColor::TextSuccess:
    return resolve(SemanticColor::Green);

  case SemanticColor::MainWindowBorder: {
    auto color = resolve(SemanticColor::BackgroundBorder);
    return isLight() ? color.darker(110) : color.lighter(110);
  }
  case SemanticColor::MainWindowOuterBorder:
    return QColor::fromRgbF(0, 0, 0, isLight() ? 0.15f : 0.5f);
  case SemanticColor::MainWindowShadowColor:
    return QColor::fromRgbF(0, 0, 0, 0.3f);
  case SemanticColor::MainWindowDim:
    return QColor::fromRgbF(0, 0, 0, isLight() ? 0.25f : 0.4f);
  case SemanticColor::SettingsWindowBorder:
    return resolve(SemanticColor::MainWindowBorder);
  case SemanticColor::StatusBarBackground:
    return resolve(SemanticColor::SecondaryBackground);

  case SemanticColor::ShortcutIndicatorBorder:
    return resolve(SemanticColor::BackgroundBorder);

  default:
    break;
  }

  return inherit(color);
}

QColor ThemeFile::withAlphaF(const QColor &color, float alpha) {
  QColor col = color;
  col.setAlphaF(alpha);
  return col;
}

QColor ThemeFile::mix(const QColor &a, const QColor &b, float t) {
  t = std::clamp(t, 0.0f, 1.0f);
  return QColor::fromRgbF(a.redF() + (b.redF() - a.redF()) * t, a.greenF() + (b.greenF() - a.greenF()) * t,
                          a.blueF() + (b.blueF() - a.blueF()) * t,
                          a.alphaF() + (b.alphaF() - a.alphaF()) * t);
}

QColor ThemeFile::applyModifiers(QColor color, std::optional<double> opacity, std::optional<int> lighter,
                                 std::optional<int> darker) const {
  if (opacity) {
    auto bg = resolve(SemanticColor::Background);
    float const a = std::clamp(static_cast<float>(*opacity), 0.0f, 1.0f);
    color = QColor(qRound(color.red() * a + bg.red() * (1.0f - a)),
                   qRound(color.green() * a + bg.green() * (1.0f - a)),
                   qRound(color.blue() * a + bg.blue() * (1.0f - a)));
  }
  if (darker) color = color.darker(std::max(0, *darker + 100));
  if (lighter) color = color.lighter(std::max(0, *lighter + 100));
  return color;
}

std::optional<std::filesystem::path> ThemeFile::path() const { return m_data.path; }
