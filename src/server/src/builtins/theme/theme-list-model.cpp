#include "builtins/theme/theme-list-model.hpp"
#include "service-registry.hpp"
#include "actions/app-actions.hpp"
#include "actions/theme-actions.hpp"
#include "actions/clipboard-actions.hpp"
#include "fuzzy/fuzzy-searchable.hpp"
#include "fuzzy/scored.hpp"
#include "keyboard/keybind.hpp"
#include "navigation-controller.hpp"
#include <algorithm>
#include <utility>

void ThemeSection::setThemes(const QString &name, std::vector<std::shared_ptr<ThemeFile>> themes) {
  m_name = name;
  m_themes = std::move(themes);
  notifyChanged();
}

QString ThemeSection::itemTitle(int i) const { return m_themes[i]->name(); }

QString ThemeSection::itemSubtitle(int i) const {
  auto desc = m_themes[i]->description();
  return desc.isEmpty() ? tr("Default theme description") : desc;
}

std::optional<ImageURL> ThemeSection::itemIcon(int i) const {
  const auto &theme = m_themes[i];
  if (theme->icon()) {
    return ImageURL::local(*theme->icon()).withFallback(ImageURL::builtin(BuiltinIcon::Vicinae));
  }
  return ImageURL::builtin(BuiltinIcon::Vicinae);
}

QVariant ThemeSection::customData(int i, int role) const {
  const auto &theme = m_themes[i];
  switch (role) {
  case PaletteColor0:
    return theme->resolve(SemanticColor::Red);
  case PaletteColor1:
    return theme->resolve(SemanticColor::Blue);
  case PaletteColor2:
    return theme->resolve(SemanticColor::Cyan);
  case PaletteColor3:
    return theme->resolve(SemanticColor::Green);
  case PaletteColor4:
    return theme->resolve(SemanticColor::Magenta);
  case PaletteColor5:
    return theme->resolve(SemanticColor::Orange);
  case PaletteColor6:
    return theme->resolve(SemanticColor::Foreground);
  case PaletteColor7:
    return theme->resolve(SemanticColor::TextMuted);
  default:
    return {};
  }
}

QHash<int, QVariant> ThemeSection::customRoleDefaults() const {
  return {
      {PaletteColor0, QColor(Qt::transparent)}, {PaletteColor1, QColor(Qt::transparent)},
      {PaletteColor2, QColor(Qt::transparent)}, {PaletteColor3, QColor(Qt::transparent)},
      {PaletteColor4, QColor(Qt::transparent)}, {PaletteColor5, QColor(Qt::transparent)},
      {PaletteColor6, QColor(Qt::transparent)}, {PaletteColor7, QColor(Qt::transparent)},
  };
}

QHash<int, QByteArray> ThemeSection::customRoleNames() const {
  return {
      {PaletteColor0, "paletteColor0"}, {PaletteColor1, "paletteColor1"}, {PaletteColor2, "paletteColor2"},
      {PaletteColor3, "paletteColor3"}, {PaletteColor4, "paletteColor4"}, {PaletteColor5, "paletteColor5"},
      {PaletteColor6, "paletteColor6"}, {PaletteColor7, "paletteColor7"},
  };
}

std::unique_ptr<ActionPanelState> ThemeSection::actionPanel(int i) const {
  const auto &theme = m_themes[i];

  auto panel = std::make_unique<ListActionPanelState>();
  auto *section = panel->createSection();
  auto *setTheme = new SetThemeAction(theme->id());
  auto textEditor = scope().services()->appDb()->textEditor();

  panel->setTitle(theme->name());
  section->addAction(setTheme);

  if (theme->path() && textEditor) {
    auto *open = new OpenAppAction(textEditor, tr("Open theme file"),
                                   {QString::fromStdString(theme->path()->string())});
    open->setShortcut(Keybind::OpenAction);
    section->addAction(open);
  }

  auto *utils = panel->createSection();
  auto *copyId = new CopyToClipboardAction(Clipboard::Text(theme->id()), tr("Copy ID"));
  copyId->setShortcut(Keybind::CopyNameAction);
  utils->addAction(copyId);

  if (theme->path()) {
    auto *copyPath = new CopyToClipboardAction(
        Clipboard::Text(QString::fromStdString(theme->path()->string())), tr("Copy path"));
    copyPath->setShortcut(Keybind::CopyPathAction);
    utils->addAction(copyPath);
  }

  return panel;
}

void ThemeListModel::onAttached() {

  m_themeService = &ThemeService::instance();
  m_config = scope().services()->config();

  addSource(&m_currentSection);
  addSource(&m_availableSection);

  m_currentSection.setOnThemeSelected(
      [this](const std::shared_ptr<ThemeFile> &theme) { m_themeService->setTheme(theme->id()); });
  m_availableSection.setOnThemeSelected(
      [this](const std::shared_ptr<ThemeFile> &theme) { m_themeService->setTheme(theme->id()); });

  connect(m_config, &config::Manager::configChanged, this,
          [this](const config::ConfigValue &next, const config::ConfigValue &prev) {
            if (next.systemTheme().name != prev.systemTheme().name) { regenerateThemes(); }
          });

  regenerateThemes();
}

void ThemeListModel::setFilter(const QString &text) {
  m_query = text;
  regenerateThemes();
}

void ThemeListModel::beforePop() {
  auto configuredTheme = QString::fromStdString(m_config->value().systemTheme().name);
  m_themeService->setTheme(configuredTheme);
}

void ThemeListModel::regenerateThemes() {
  auto themes = m_themeService->themes();
  auto query = m_query.toStdString();
  auto currentId = QString::fromStdString(m_config->value().systemTheme().name);

  std::vector<std::shared_ptr<ThemeFile>> current;
  std::vector<Scored<std::shared_ptr<ThemeFile>>> scoredAvailable;

  fuzzy::Query const fuzzyQuery{query};
  for (auto &theme : themes) {
    int score = 0;
    if (!query.empty()) {
      auto name = theme->name().toStdString();
      auto desc = theme->description().toStdString();
      auto const m = fuzzy::scoreWeighted({{name, 1.0}, {desc, 0.5}}, fuzzyQuery);
      if (!m.accepted()) continue;
      score = m.score;
    }

    if (theme->id() == currentId) {
      current.push_back(std::move(theme));
    } else {
      scoredAvailable.emplace_back(std::move(theme), score);
    }
  }

  if (!query.empty()) std::ranges::stable_sort(scoredAvailable, std::greater{});

  std::vector<std::shared_ptr<ThemeFile>> available;
  available.reserve(scoredAvailable.size());
  for (auto &s : scoredAvailable)
    available.emplace_back(std::move(s.data));

  m_currentSection.setThemes(tr("Current Theme"), std::move(current));
  m_availableSection.setThemes(tr("Available Themes"), std::move(available));
}
