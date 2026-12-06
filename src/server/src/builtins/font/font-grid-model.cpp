#include "builtins/font/font-grid-model.hpp"
#include "actions/clipboard-actions.hpp"
#include "extension/model/grid-model.hpp"
#include "common/context.hpp"
#include "config/config.hpp"
#include "fuzzy/fuzzy-searchable.hpp"
#include "keyboard/keybind.hpp"
#include "navigation-controller.hpp"
#include "service-registry.hpp"
#include "ui/action-panel/action-panel-state.hpp"
#include "ui/action-panel/action.hpp"
#include "ui/image/url.hpp"
#include "ui/views/view-utils.hpp"
#include <QCoreApplication>

namespace {

class SetAppFont : public AbstractAction {
  QString m_family;

  void execute(ApplicationContext *ctx) override {
    ctx->services->config()->mergeWithUser(
        {.font = config::Partial<config::FontConfig>{.normal = {.family = m_family.toStdString()}}});
  }

public:
  SetAppFont(const QString &family)
      : AbstractAction(QCoreApplication::translate("SetAppFont", "Set as vicinae font"),
                       ImageURL::builtin(BuiltinIcon::Text)),
        m_family(family) {}
};

class PreviewFontAction : public AbstractAction {
  QString m_family;
  FontCategory m_category;

  void execute(ApplicationContext *ctx) override {
    ctx->navigation->pushView(
        new QmlViewHost(u"FontDemoView",
                        {{QStringLiteral("family"), m_family},
                         {QStringLiteral("specimen"), FontService::specimenMarkdown(m_family, m_category)}}));
  }

public:
  PreviewFontAction(const QString &family, FontCategory category)
      : AbstractAction(QCoreApplication::translate("PreviewFontAction", "Preview font"),
                       ImageURL::builtin(BuiltinIcon::Eye)),
        m_family(family), m_category(category) {}
};

std::unique_ptr<ActionPanelState> buildFontActionPanel(const FontFamily *family) {
  if (!family) return nullptr;

  auto panel = std::make_unique<ListActionPanelState>();
  auto section = panel->createSection();
  auto copyFamily = new CopyToClipboardAction(
      Clipboard::Text(family->name), QCoreApplication::translate("font-grid-model", "Copy font family"));
  auto preview = new PreviewFontAction(family->family, family->primary);

  copyFamily->setShortcut(Keybind::CopyAction);
  preview->setPrimary(true);
  section->addAction(preview);
  section->addAction(copyFamily);
  section->addAction(new SetAppFont(family->family));

  return panel;
}

} // namespace

void FontGridSource::setBucket(QString name, std::vector<const FontFamily *> families) {
  m_name = std::move(name);
  m_families = std::move(families);
  m_search = false;
}

void FontGridSource::setResults(QString name, std::span<Scored<const FontFamily *>> results) {
  m_name = std::move(name);
  m_results = results;
  m_search = true;
}

QString FontGridSource::itemTitle(int i) const {
  const FontFamily *family = familyAt(i);
  return family ? family->name : QString{};
}

QString FontGridSource::itemTooltip(int i) const { return itemTitle(i); }

std::optional<ImageURL> FontGridSource::itemIcon(int i) const {
  const FontFamily *family = familyAt(i);
  if (!family) return std::nullopt;

  if (family->glyph.isEmpty())
    return ImageURL::fontPreview(QString(), QStringLiteral("?")).setFill(SemanticColor::Foreground);

  auto url = ImageURL::fontPreview(family->family, family->glyph);
  if (!family->color) url.setFill(SemanticColor::Foreground);
  return url;
}

std::unique_ptr<ActionPanelState> FontGridSource::actionPanel(int i) const {
  return buildFontActionPanel(familyAt(i));
}

FontGridModel::FontGridModel(QObject *parent) : SectionGridModel(parent) {}

void FontGridModel::onAttached() {
  m_fontService = ServiceRegistry::instance()->fontService();
  connect(this, &SectionGridModel::selectionChanged, this, &FontGridModel::updateNavigationTitle);
  setColumns(6);
  setAspectRatio(1.0);
  setInset(insetRatio(GridInset::Medium));
  buildFilterOptions();
  rebuildRoot();
  m_categoryFilterModel.setStringOptions(categoryFilterOptions());
  restoreCategoryFilter();
}

void FontGridModel::updateNavigationTitle() {
  const FontFamily *family = familyAt(selectedSection(), selectedItem());
  const QString name = family ? family->name : QString{};
  const QString command = scope().appContext()->navigation->activeCommand()->name();
  scope().setNavigationTitle(name.isEmpty() ? name : QStringLiteral("%1 - %2").arg(command).arg(name));
}

void FontGridModel::buildFilterOptions() {
  FontCategoryMask present = 0;
  for (const auto &family : m_fontService->fontFamilies()) {
    present |= family.categories;
  }

  m_filterCategories.clear();
  m_categoryNames.clear();
  for (const FontCategory category : FontService::orderedCategories()) {
    if (present & categoryBit(category)) {
      m_filterCategories.push_back(category);
      m_categoryNames.push_back(FontService::categoryName(category));
    }
  }
}

void FontGridModel::rebuildRoot() {
  std::vector<const FontFamily *> members;
  for (const auto &family : m_fontService->fontFamilies()) {
    if (!m_categoryFilter || family.has(*m_categoryFilter)) members.push_back(&family);
  }

  const int n = static_cast<int>(members.size());
  const QString title =
      m_categoryFilter ? QStringLiteral("%1 (%2)")
                             .arg(QCoreApplication::translate(
                                 "font-categories", qPrintable(FontService::categoryName(*m_categoryFilter))))
                             .arg(n)
                       : tr("All Fonts (%1)").arg(n);
  m_rootSource.setBucket(title, std::move(members));
}

void FontGridModel::setFilter(const QString &text) {
  if (text.isEmpty()) {
    m_mode = Mode::Root;
  } else {
    m_mode = Mode::Search;
    const auto &all = m_fontService->fontFamilies();
    auto results = m_scorer.score(std::span<const FontFamily>(all), text.toStdString(),
                                  [this](const FontFamily &f, const fuzzy::Query &query) -> fuzzy::Match {
                                    if (m_categoryFilter && !f.has(*m_categoryFilter)) return {};
                                    return fuzzy::scoreWeighted({{f.name.toStdString(), 1.0}}, query);
                                  });
    m_searchSource.setResults(tr("Results (%1)").arg(results.size()), results);
  }
  applyReset();
}

QStringList FontGridModel::categoryFilterOptions() const {
  QStringList options{tr("All")};
  for (const auto &name : m_categoryNames) {
    options << QCoreApplication::translate("font-categories", qPrintable(name));
  }
  return options;
}

QStringList FontGridModel::categoryFilterKeys() const {
  QStringList keys{QStringLiteral("All")};
  keys << m_categoryNames;
  return keys;
}

void FontGridModel::restoreCategoryFilter() {
  const auto saved = scope().command()->storage().getItem("fontCategory");
  if (saved.isUndefined() || saved.isNull()) return;
  if (const auto index = categoryFilterKeys().indexOf(saved.toString()); index > 0) {
    setCategoryFilter(static_cast<int>(index));
  }
}

void FontGridModel::setCategoryFilter(int index) {
  if (index == m_currentCategoryFilter) return;
  m_currentCategoryFilter = index;
  emit currentCategoryFilterChanged();

  filterByCategory(index <= 0 ? std::nullopt : std::optional<int>(index - 1));
  scope().command()->storage().setItem("fontCategory", categoryFilterKeys().value(index));
  if (const auto text = host()->searchText(); !text.isEmpty()) setFilter(text);
}

void FontGridModel::filterByCategory(std::optional<int> index) {
  if (index && *index >= 0 && *index < static_cast<int>(m_filterCategories.size()))
    m_categoryFilter = m_filterCategories[*index];
  else
    m_categoryFilter = std::nullopt;

  rebuildRoot();
  if (m_mode == Mode::Root) applyReset();
}

void FontGridModel::applyReset() {
  setSelectFirstOnReset(true);
  rebuildSections();
  setSelectFirstOnReset(false);
  selectFirst();
}

void FontGridModel::rebuildSections() {
  clearSources();
  addSource(m_mode == Mode::Search ? &m_searchSource : &m_rootSource);
  rebuild();
}

const FontFamily *FontGridModel::familyAt(int section, int item) const {
  int sourceIdx = 0, itemIdx = 0;
  if (!resolveSelection(section, item, sourceIdx, itemIdx)) return nullptr;
  auto *src = dynamic_cast<FontGridSource *>(sources()[sourceIdx]);
  return src ? src->familyAt(itemIdx) : nullptr;
}
