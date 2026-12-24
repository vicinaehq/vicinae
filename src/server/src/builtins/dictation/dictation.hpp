#pragma once
#include <string_view>
#include <QString>
#include "services/builtin-icon/builtin-icon.hpp"
#include "services/dictation/dictation-action.hpp"
#include "theme/colors.hpp"
#include "ui/image/url.hpp"
#include "ui/image/command-icon.hpp"

namespace Dictation {

constexpr auto REPOSITORY_ID = std::string_view("dictation");
constexpr auto NO_MODEL = std::string_view("none");
constexpr auto AUTO_LANGUAGE = std::string_view("auto");
constexpr auto COLOR = SemanticColor::Blue;

inline const auto ICON = CommandIcon::url("dictation");
inline const auto VOCABULARY_ICON = CommandIcon::url("dictation-vocabulary");

inline const auto STYLE_ICON = CommandIcon::url("dictation-style");

// dictated text is shown verbatim, never interpreted as markup
inline QString escapeMarkdown(const QString &text) {
  const auto SPECIAL = QStringLiteral("\\`*_{}[]()#+-.!<>|~");
  QString out;
  out.reserve(text.size() * 2);
  for (const auto ch : text) {
    if (SPECIAL.contains(ch)) out += QLatin1Char('\\');
    out += ch;
  }
  return out;
}

inline QString qs(std::string_view view) {
  return QString::fromUtf8(view.data(), static_cast<qsizetype>(view.size()));
}

} // namespace Dictation
