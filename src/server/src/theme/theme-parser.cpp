#include <array>
#include <fstream>
#include <ranges>
#include <set>
#include <sstream>
#include <string_view>
#include <variant>
#include "theme/colors.hpp"
#include "theme/theme-file.hpp"
#include "common/types.hpp"
#include "tomlplusplus/toml.hpp"

namespace fs = std::filesystem;

static const std::vector<std::pair<std::string, SemanticColor>> RECOGNIZED_KEYS = {
    {"core.accent", SemanticColor::Accent},
    {"core.accent_foreground", SemanticColor::AccentForeground},
    {"core.background", SemanticColor::Background},
    {"core.foreground", SemanticColor::Foreground},
    {"core.secondary_background", SemanticColor::SecondaryBackground},
    {"core.border", SemanticColor::BackgroundBorder},

    {"syntax.keyword", SemanticColor::SyntaxKeyword},
    {"syntax.control_flow", SemanticColor::SyntaxControlFlow},
    {"syntax.function", SemanticColor::SyntaxFunction},
    {"syntax.type", SemanticColor::SyntaxType},
    {"syntax.string", SemanticColor::SyntaxString},
    {"syntax.number", SemanticColor::SyntaxNumber},
    {"syntax.constant", SemanticColor::SyntaxConstant},
    {"syntax.attribute", SemanticColor::SyntaxAttribute},
    {"syntax.preprocessor", SemanticColor::SyntaxPreprocessor},
    {"syntax.special", SemanticColor::SyntaxSpecial},
    {"syntax.error", SemanticColor::SyntaxError},
    {"syntax.comment", SemanticColor::SyntaxComment},
    {"syntax.heading", SemanticColor::SyntaxHeading},
    {"syntax.emphasis", SemanticColor::SyntaxEmphasis},
    {"syntax.link", SemanticColor::SyntaxLink},
    {"syntax.link_target", SemanticColor::SyntaxLinkTarget},
    {"syntax.inline_code", SemanticColor::SyntaxInlineCode},
    {"syntax.marker", SemanticColor::SyntaxMarker},

    {"shortcut.border", SemanticColor::ShortcutIndicatorBorder},

    {"main_window.border", SemanticColor::MainWindowBorder},
    {"main_window.shadow", SemanticColor::MainWindowShadowColor},
    {"main_window.outer_border", SemanticColor::MainWindowOuterBorder},
    {"main_window.dim", SemanticColor::MainWindowDim},
    {"main_window.footer.background", SemanticColor::StatusBarBackground},
    {"settings_window.border", SemanticColor::SettingsWindowBorder},

    {"accents.blue", SemanticColor::Blue},
    {"accents.green", SemanticColor::Green},
    {"accents.magenta", SemanticColor::Magenta},
    {"accents.orange", SemanticColor::Orange},
    {"accents.red", SemanticColor::Red},
    {"accents.yellow", SemanticColor::Yellow},
    {"accents.cyan", SemanticColor::Cyan},
    {"accents.purple", SemanticColor::Purple},

    {"text.default", SemanticColor::TextPrimary},
    {"text.muted", SemanticColor::TextMuted},
    {"text.danger", SemanticColor::TextDanger},
    {"text.success", SemanticColor::TextSuccess},
    {"text.placeholder", SemanticColor::TextPlaceholder},
    {"text.links.default", SemanticColor::LinkDefault},
    {"text.links.visited", SemanticColor::LinkVisited},

    {"text.selection.background", SemanticColor::TextSelectionBackground},
    {"text.selection.foreground", SemanticColor::TextSelectionForeground},

    {"input.background", SemanticColor::InputBackground},
    {"input.border", SemanticColor::InputBorder},
    {"input.border_focus", SemanticColor::InputBorderFocus},
    {"input.border_error", SemanticColor::InputBorderError},

    {"button.primary.background", SemanticColor::ButtonPrimaryBackground},
    {"button.primary.foreground", SemanticColor::ButtonPrimaryForeground},
    {"button.primary.hover.background", SemanticColor::ButtonPrimaryHoverBackground},
    {"button.primary.hover.foreground", SemanticColor::ButtonPrimaryHoverForeground},
    {"button.primary.focus.outline", SemanticColor::ButtonPrimaryFocusOutline},

    {"list.item.hover.background", SemanticColor::ListItemHoverBackground},
    {"list.item.hover.foreground", SemanticColor::ListItemHoverForegroud},
    {"list.item.hover.secondary_foreground", SemanticColor::ListItemSecondaryHoverForeground},
    {"list.item.selection.background", SemanticColor::ListItemSelectionBackground},
    {"list.item.selection.foreground", SemanticColor::ListItemSelectionForeground},
    {"list.item.selection.secondary_background", SemanticColor::ListItemSecondarySelectionBackground},
    {"list.item.selection.secondary_foreground", SemanticColor::ListItemSecondarySelectionForeground},

    {"grid.item.selection.outline", SemanticColor::GridItemSelectionOutline},
    {"grid.item.hover.outline", SemanticColor::GridItemHoverOutline},
    {"grid.item.background", SemanticColor::GridItemBackground},

    {"scrollbars.background", SemanticColor::ScrollBarBackground},
    {"scrollbars.secondary_background", SemanticColor::SecondaryScrollBarBackground},

    {"tooltip.background", SemanticColor::TooltipBackground},
    {"tooltip.foreground", SemanticColor::TooltipForeground},
    {"tooltip.border", SemanticColor::TooltipBorder},

    {"loading.bar", SemanticColor::LoadingBar},
    {"loading.spinner", SemanticColor::DynamicToastSpinner},
};

static ThemeVariant parseVariant(const std::string &variant) {
  if (variant == "light") return ThemeVariant::Light;
  return ThemeVariant::Dark;
}

static std::string serializeVariant(ThemeVariant variant) {
  switch (variant) {
  case ThemeVariant::Light:
    return "light";
  case ThemeVariant::Dark:
    return "dark";
  }
  return "dark";
}

std::optional<std::string> ThemeFile::keyFromSemantic(SemanticColor color) {
  static std::unordered_map<SemanticColor, std::string> reverseMapping;

  if (reverseMapping.empty()) {
    reverseMapping.reserve(RECOGNIZED_KEYS.size());
    for (const auto &[k, v] : RECOGNIZED_KEYS) {
      reverseMapping[v] = k;
    }
  }

  if (auto it = reverseMapping.find(color); it != reverseMapping.end()) { return it->second; }

  return {};
}

std::optional<SemanticColor> ThemeFile::semanticFromKey(const std::string &key) {
  static std::unordered_map<std::string, SemanticColor> map;

  if (map.empty()) { map = {RECOGNIZED_KEYS.begin(), RECOGNIZED_KEYS.end()}; }

  if (auto it = map.find(key); it != map.end()) { return it->second; }
  return {};
}

constexpr auto RECOGNIZED_SYSTEM_KEYS = std::to_array<std::pair<std::string_view, SystemColor>>({
    {"accent", SystemColor::Accent},
    {"accent_base", SystemColor::AccentBase},
});

std::optional<SystemColor> ThemeFile::systemColorFromKey(const std::string &key) {
  auto const it =
      std::ranges::find_if(RECOGNIZED_SYSTEM_KEYS, [&](const auto &entry) { return entry.first == key; });

  if (it == RECOGNIZED_SYSTEM_KEYS.end()) return {};
  return it->second;
}

constexpr QStringView SEMANTIC_REF_PREFIX = u"colors.";
constexpr QStringView SYSTEM_REF_PREFIX = u"system.";

static std::expected<ThemeFile::MappedColor, std::string> parseColorName(const QString &colorName) {
  if (colorName.startsWith(SEMANTIC_REF_PREFIX)) {
    std::string const name = colorName.sliced(SEMANTIC_REF_PREFIX.size()).toStdString();
    if (auto semantic = ThemeFile::semanticFromKey(name)) { return ThemeFile::ColorRef{.color = *semantic}; }
  }

  if (colorName.startsWith(SYSTEM_REF_PREFIX)) {
    std::string const name = colorName.sliced(SYSTEM_REF_PREFIX.size()).toStdString();
    if (auto system = ThemeFile::systemColorFromKey(name)) { return ThemeFile::SystemRef{.color = *system}; }
  }

  QColor color(colorName);

  if (color.isValid()) return color;
  color = QColor("#" + colorName);
  if (color.isValid()) return color;

  return std::unexpected(colorName.toStdString() + " is not a valid color name or reference");
}

static std::expected<ThemeFile::MappedColor, std::string> parseColor(toml::node_view<toml::node> node) {
  if (auto str = node.as_string()) { return parseColorName(str->value_or("")); }

  if (auto table = node.as_table()) {
    auto name = (*table)["name"].value<std::string>();

    if (!name) { return std::unexpected("Color value expressed as a map should have a name key"); }

    auto color = parseColorName(name->c_str());

    if (!color) return color;

    if (auto *system = std::get_if<ThemeFile::SystemRef>(&*color)) {
      if (auto fallback = (*table)["fallback"].value<std::string>()) {
        auto const parsed = parseColorName(fallback->c_str());

        if (!parsed) return std::unexpected(parsed.error());

        auto const *literal = std::get_if<QColor>(&*parsed);

        if (!literal) { return std::unexpected("A system color fallback must be a literal color"); }

        system->fallback = *literal;
      }
    }

    auto opacity = (*table)["opacity"].value<double>();
    auto lighter = (*table)["lighter"].value<int>();
    auto darker = (*table)["darker"].value<int>();
    const auto visitor = overloads{[&](QColor &color) -> ThemeFile::MappedColor {
                                     if (opacity) color.setAlphaF(*opacity);
                                     if (lighter) color = color.lighter(*lighter);
                                     if (darker) color = color.darker(*darker);
                                     return color;
                                   },
                                   [&](ThemeFile::ColorRef &ref) -> ThemeFile::MappedColor {
                                     if (opacity) ref.opacity = opacity;
                                     if (lighter) ref.lighter = lighter;
                                     if (darker) ref.darker = darker;
                                     return ref;
                                   },
                                   [&](ThemeFile::SystemRef &ref) -> ThemeFile::MappedColor {
                                     if (opacity) ref.opacity = opacity;
                                     if (lighter) ref.lighter = lighter;
                                     if (darker) ref.darker = darker;
                                     return ref;
                                   }};

    return std::visit(visitor, *color);
  }

  return std::unexpected("Not a valid color");
}

std::expected<ThemeFile::ParseResult, std::string> ThemeFile::fromFile(const fs::path &path) {
  std::ifstream stream(path);
  if (!stream) return std::unexpected("Failed to open " + path.string());
  std::stringstream content;
  content << stream.rdbuf();
  return fromString(content.str(), path);
}

std::expected<ThemeFile::ParseResult, std::string> ThemeFile::fromString(std::string_view content,
                                                                         const fs::path &path) {
  try {
    InitData data;
    DiagnosticList diagnostics;
    auto file = toml::parse(content, path.string());
    QString filename = QString::fromStdString(path.filename().string());

    data.id = filename.slice(0, filename.lastIndexOf('.'));

    auto metaPtr = file["meta"].as_table();

    if (!metaPtr) { return std::unexpected("a [meta] table is required"); }

    auto &meta = *metaPtr;

    auto name = meta["name"].as_string();
    auto description = meta["description"].as_string();
    auto variant = meta["variant"].as_string();

    if (!name) return std::unexpected("meta.name must be a string");
    if (!description) return std::unexpected("meta.description must be a string");
    if (!variant) return std::unexpected(R"(meta.variant must be a string ("light" | "dark"))");

    data.name = QString::fromStdString(name->value_or(""));
    data.description = QString::fromStdString(description->value_or(""));
    data.variant = parseVariant(variant->value_or(""));
    data.path = path;

    if (meta.contains("inherits")) {
      auto inherits = meta["inherits"].as_string();
      if (!inherits) return std::unexpected("meta.inherits must be a string");
      data.inherits = QString::fromStdString(inherits->get());
    } else {
      data.inherits = data.variant == ThemeVariant::Dark ? "vicinae-dark" : "vicinae-light";
    }

    if (auto ptr = meta["icon"].as_string()) {
      std::string const icon = ptr->value_or("");
      fs::path iconPath = icon;

      if (!icon.starts_with('/')) { iconPath = path.parent_path() / icon; }

      data.icon = iconPath;
    }

    using Traverser = std::function<void(toml::table & table, const std::string &root)>;

    Traverser traverse = [&](toml::table &table, const std::string &root = "") {
      for (const auto &[k, v] : table) {
        if (k == "meta") continue;

        std::string nodePath = root;
        std::string const key(k.str());
        if (!nodePath.empty()) nodePath += '.';
        nodePath += key;

        if (nodePath.starts_with("colors.")) {
          std::string const colorPath = nodePath.substr(7);
          if (auto semantic = semanticFromKey(colorPath)) {
            auto color = parseColor(toml::node_view(v));
            if (!color) {
              diagnostics.emplace_back(nodePath + " is not a valid color: " + color.error());
              continue;
            }
            data.semantics[*semantic] = *color;
            continue;
          }
        }

        if (auto table = v.as_table()) {
          traverse(*table, nodePath);
          continue;
        }

        diagnostics.emplace_back("unused config key " + nodePath);
      }
    };

    traverse(*file.as_table(), "");

    std::set<SemanticColor> refCallStack;

    std::function<bool(const ColorRef &)> checkRef = [&](const ColorRef &ref) {
      if (refCallStack.contains(ref.color)) return false;
      refCallStack.insert(ref.color);
      if (auto it = data.semantics.find(ref.color); it != data.semantics.end()) {
        if (auto ref = std::get_if<ColorRef>(&it->second)) { return checkRef(*ref); }
      }
      return true;
    };

    for (const auto &[k, v] : data.semantics) {
      if (auto ref = std::get_if<ColorRef>(&v)) {
        refCallStack.clear();
        if (!checkRef(*ref)) {
          return std::unexpected("Detected circular binding for key " + keyFromSemantic(k).value_or("???"));
        }
      }
    }

    return ParseResult{.file = ThemeFile(data), .diagnostics = std::move(diagnostics)};
  } catch (const std::exception &error) {
    return std::unexpected(std::string("Parsing error: ") + error.what());
  }
}

std::string ThemeFile::toToml() const {
  std::ostringstream doc;

  doc << "[meta]\n";
  doc << "name = " << std::quoted(name().toStdString()) << "\n";
  doc << "description = " << std::quoted(description().toStdString()) << "\n";
  doc << "variant = " << std::quoted(serializeVariant(variant())) << "\n";
  doc << "inherits = " << std::quoted(inherits().toStdString()) << "\n";

  if (icon()) { doc << "icon = " << std::quoted(icon()->string()) << "\n"; }

  std::map<std::string, std::vector<std::pair<std::string, SemanticColor>>> mapped;
  std::vector<std::string> tableNames;

  for (const auto &[k, v] : RECOGNIZED_KEYS) {
    auto pos = k.find_last_of('.');
    std::string const tableName = k.substr(0, pos);
    std::string const key = k.substr(pos + 1);
    if (!mapped.contains(tableName)) { tableNames.emplace_back(tableName); }
    mapped[tableName].emplace_back(std::pair<std::string, SemanticColor>({key, v}));
  }

  for (const auto &tableName : tableNames) {
    doc << "\n";
    doc << "[colors." << tableName << "]\n";
    for (const auto &[k, v] : mapped[tableName]) {
      QColor const color = resolve(v);
      QString const colorName =
          color.name(color.alpha() == 0xFF ? QColor::NameFormat::HexRgb : QColor::HexArgb);
      doc << k << " = " << std::quoted(colorName.toStdString()) << "\n";
    }
  }

  return doc.str();
}
