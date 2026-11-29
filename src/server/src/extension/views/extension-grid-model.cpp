#include "extension/views/extension-grid-model.hpp"

#include <cstdlib>
#include <utility>
#include "common/types.hpp"
#include "fuzzy/fuzzy-searchable.hpp"
#include "services/clipboard/clipboard-mime.hpp"
#include "theme/theme.hpp"
#include "theme/theme-file.hpp"
#include "ui/image/url.hpp"
#include "ui/views/view-utils.hpp"

template <> struct fuzzy::FuzzySearchable<GridItemViewModel> {
  static fuzzy::Match score(const GridItemViewModel &item, const fuzzy::Query &query) {
    std::vector<fuzzy::WeightedField> fields;
    fields.reserve(2 + item.keywords.size());
    fields.push_back({item.title, 1.0});
    fields.push_back({item.subtitle, 0.5});
    for (const auto &kw : item.keywords)
      fields.push_back({kw, 0.3});

    return fuzzy::scoreWeighted(fields, query);
  }
};

// --- ExtensionGridSection ---

ExtensionGridSection::ExtensionGridSection(std::string name, std::vector<GridItemViewModel> items,
                                           std::optional<int> columns, std::optional<double> aspectRatio,
                                           std::optional<GridInset> inset, bool filtering, NotifyFn notify,
                                           const std::optional<ActionPannelModel> *globalActions)
    : m_name(std::move(name)), m_items(std::move(items)), m_columns(columns), m_aspectRatio(aspectRatio),
      m_inset(inset), m_filtering(filtering), m_notify(std::move(notify)), m_globalActions(globalActions) {}

std::optional<double> ExtensionGridSection::inset() const {
  if (m_inset) return insetRatio(*m_inset);
  return std::nullopt;
}

int ExtensionGridSection::count() const {
  if (m_filtering && !m_query.empty()) return static_cast<int>(m_filtered.size());
  return static_cast<int>(m_items.size());
}

void ExtensionGridSection::setFilter(std::string_view query) {
  m_query = std::string(query);
  if (!m_filtering) return;
  fuzzy::fuzzyFilter<GridItemViewModel>(std::span<const GridItemViewModel>(m_items), m_query, m_filtered);
}

void ExtensionGridSection::onSelected(int i) {
  if (m_onItemSelected) m_onItemSelected(itemAt(i));
}

const GridItemViewModel *ExtensionGridSection::itemAt(int i) const {
  if (m_filtering && !m_query.empty()) {
    if (i < 0 || std::cmp_greater_equal(i, m_filtered.size())) return nullptr;
    return &m_items[m_filtered[i].data];
  }
  if (i < 0 || std::cmp_greater_equal(i, m_items.size())) return nullptr;
  return &m_items[i];
}

std::optional<ImageURL> ExtensionGridSection::itemIcon(int i) const {
  if (auto *item = itemAt(i)) {
    if (auto *image = std::get_if<ImageLikeModel>(&item->content)) return ImageURL(*image);
  }
  return std::nullopt;
}

QString ExtensionGridSection::itemTitle(int i) const {
  auto *item = itemAt(i);
  return item ? QString::fromStdString(item->title) : QString{};
}

QString ExtensionGridSection::itemSubtitle(int i) const {
  auto *item = itemAt(i);
  return item ? QString::fromStdString(item->subtitle) : QString{};
}

QString ExtensionGridSection::itemTooltip(int i) const {
  auto *item = itemAt(i);
  return item && item->tooltip ? QString::fromStdString(*item->tooltip) : QString{};
}

std::optional<QString> ExtensionGridSection::itemColor(int i) const {
  auto *item = itemAt(i);
  if (!item) return std::nullopt;
  auto *color = std::get_if<ColorLike>(&item->content);
  if (!color) return std::nullopt;

  const auto &theme = ThemeService::instance().theme();
  return std::visit(
      overloads{
          [](const QColor &c) -> QString { return c.name(QColor::HexArgb); },
          [](const QString &c) -> QString { return c; },
          [&](const SemanticColor &c) -> QString { return theme.resolve(c).name(QColor::HexArgb); },
          [&](const DynamicColor &c) -> QString { return theme.isLight() ? c.light : c.dark; },
      },
      *color);
}

bool ExtensionGridSection::isDraggable(int i) const {
  auto *item = itemAt(i);
  return item && item->dragContent.has_value();
}

std::unique_ptr<QMimeData> ExtensionGridSection::dragMimeData(int i) const {
  auto *item = itemAt(i);
  return item && item->dragContent ? Clipboard::mimeDataForContent(*item->dragContent) : nullptr;
}

bool ExtensionGridSection::actionPanelPending(int i) const {
  const auto *item = itemAt(i);
  return item && item->deferredActions && !item->deferredActions->mounted;
}

std::unique_ptr<ActionPanelState> ExtensionGridSection::actionPanel(int i) const {
  if (auto *it = itemAt(i); it && it->actionPannel) {
    return ExtensionActionPanelBuilder::build(*it->actionPannel, m_notify,
                                              ActionPanelState::ShortcutPreset::List);
  }
  if (m_globalActions && *m_globalActions) {
    return ExtensionActionPanelBuilder::build(**m_globalActions, m_notify,
                                              ActionPanelState::ShortcutPreset::List);
  }
  return nullptr;
}

// --- ExtensionGridModel ---

// rows of items on each side of the selection whose actions are loaded ahead of it, and rows that keep theirs
static constexpr int DEFERRED_LOAD_ROWS = 2;
static constexpr int DEFERRED_KEEP_ROWS = 6;

ExtensionGridModel::ExtensionGridModel(NotifyFn notify, QObject *parent)
    : SectionGridModel(parent), m_notify(std::move(notify)) {
  connect(&m_deferredActions, &DeferredActionsLoader::timedOut, this, [this] { scope().clearActions(); });
  connect(this, &SectionGridModel::actionPanelRefreshed, this, &ExtensionGridModel::syncDeferredActions);
}

const GridItemViewModel *ExtensionGridModel::itemAtGlobal(int idx) const {
  if (idx < 0 || idx >= totalItemCount()) return nullptr;

  int section = 0;
  int item = 0;
  int sourceIdx = 0;
  int itemIdx = 0;
  fromGlobal(idx, section, item);
  if (!resolveSelection(section, item, sourceIdx, itemIdx)) return nullptr;

  return m_ownedSections.at(sourceIdx)->itemAt(itemIdx);
}

void ExtensionGridModel::syncDeferredActions() {
  const int selected = toGlobal(selectedSection(), selectedItem());
  const int loadRadius = DEFERRED_LOAD_ROWS * columns();
  const int keepRadius = DEFERRED_KEEP_ROWS * columns();
  const DeferredActions *current = nullptr;
  std::vector<const DeferredActions *> near;
  std::vector<const DeferredActions *> far;

  for (int idx = selected - keepRadius; idx <= selected + keepRadius; ++idx) {
    const auto *item = itemAtGlobal(idx);
    if (!item || !item->deferredActions) continue;

    const auto *panel = &*item->deferredActions;
    if (idx == selected) current = panel;
    (std::abs(idx - selected) <= loadRadius ? near : far).emplace_back(panel);
  }

  m_deferredActions.sync(current, near, far);
}

void ExtensionGridModel::setExtensionData(const GridModel &model, bool resetSelection) {
  m_model = model;
  m_placeholder = QString::fromStdString(model.searchPlaceholderText);

  if (model.columns) { setColumns(*model.columns); }
  if (model.aspectRatio > 0.0) { setAspectRatio(model.aspectRatio); }
  if (m_fit != model.fit) {
    m_fit = model.fit;
    emit fitChanged();
  }

  double newInset = insetRatio(model.inset);
  if (m_fit == ObjectFit::Fill) newInset = 0.0;
  setInset(newInset);

  rebuildFromSections(resetSelection);

  emit emptyViewChanged();
}

void ExtensionGridModel::rebuildFromSections(bool resetSelection) {
  int const prevSection = selectedSection();
  int const prevItem = selectedItem();
  int const prevRow = flatRowForSelection();

  clearSources();
  m_ownedSections.clear();

  std::string freeItems;
  std::vector<GridItemViewModel> freeBuf;

  auto flushFree = [&]() {
    if (freeBuf.empty()) return;
    auto section = std::make_unique<ExtensionGridSection>(std::move(freeItems), std::move(freeBuf),
                                                          std::nullopt, std::nullopt, std::nullopt,
                                                          m_model.filtering, m_notify, &m_model.actions);
    section->setOnItemSelected([this](const GridItemViewModel *item) {
      if (auto handler = m_model.onSelectionChanged) {
        if (item) { m_notify(handler->c_str(), {item->id.c_str()}); }
      }
    });
    addSource(section.get());
    m_ownedSections.push_back(std::move(section));
    freeBuf = {};
    freeItems = {};
  };

  for (const auto &child : m_model.items) {
    if (auto item = std::get_if<GridItemViewModel>(&child)) {
      freeBuf.push_back(*item);
    } else if (auto sec = std::get_if<GridSectionModel>(&child)) {
      flushFree();
      auto section =
          std::make_unique<ExtensionGridSection>(sec->title, sec->children, sec->columns, sec->aspectRatio,
                                                 sec->inset, m_model.filtering, m_notify, &m_model.actions);
      section->setOnItemSelected([this](const GridItemViewModel *item) {
        if (auto handler = m_model.onSelectionChanged) {
          if (item) { m_notify(handler->c_str(), {item->id.c_str()}); }
        }
      });
      addSource(section.get());
      m_ownedSections.push_back(std::move(section));
    }
  }
  flushFree();

  setSelectFirstOnReset(resetSelection);
  if (m_model.filtering && !m_filter.isEmpty()) {
    SectionGridModel::setFilter(m_filter);
  } else {
    rebuild();
  }
  setSelectFirstOnReset(false);

  if (!resetSelection) {
    bool const prevValid = prevSection >= 0 && std::cmp_less(prevSection, m_ownedSections.size()) &&
                           prevItem >= 0 && prevItem < m_ownedSections[prevSection]->count();

    if (prevValid) {
      if (prevSection == selectedSection() && prevItem == selectedItem()) {
        refreshActionPanel();
        if (flatRowForSelection() != prevRow) emit selectionChanged();
      } else {
        select(prevSection, prevItem);
      }
    } else {
      selectFirst();
    }
  } else {
    selectFirst();
  }
}

void ExtensionGridModel::setFilter(const QString &text) {
  m_filter = text;
  if (m_model.filtering) {
    setSelectFirstOnReset(true);
    SectionGridModel::setFilter(text);
    setSelectFirstOnReset(false);
    selectFirst();
  }
}

QString ExtensionGridModel::searchPlaceholder() const {
  return m_placeholder.isEmpty() ? tr("Search...") : m_placeholder;
}

QString ExtensionGridModel::emptyTitle() const {
  if (m_model.emptyView) return QString::fromStdString(m_model.emptyView->title);
  return tr("No results");
}

QString ExtensionGridModel::emptyDescription() const {
  if (m_model.emptyView) return QString::fromStdString(m_model.emptyView->description);
  return {};
}

ImageUrl ExtensionGridModel::emptyIcon() const {
  if (m_model.emptyView && m_model.emptyView->icon) return ImageUrl(ImageURL(*m_model.emptyView->icon));
  return {};
}

void ExtensionGridModel::onSelectionCleared() {
  m_deferredActions.selectionCleared();

  std::unique_ptr<ActionPanelState> panel;

  if (m_model.emptyView && m_model.emptyView->actions) {
    panel = ExtensionActionPanelBuilder::build(*m_model.emptyView->actions, m_notify,
                                               ActionPanelState::ShortcutPreset::List);
  } else if (m_model.actions) {
    panel = ExtensionActionPanelBuilder::build(*m_model.actions, m_notify,
                                               ActionPanelState::ShortcutPreset::List);
  }

  if (panel) {
    panel->finalize();
    scope().setActions(std::move(panel));
  } else {
    SectionGridModel::onSelectionCleared();
  }
}
