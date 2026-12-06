#include <algorithm>
#include <utility>

#include <QKeyEvent>

#include "keyboard/keyboard.hpp"
#include "ui/views/drag-utils.hpp"
#include "ui/views/section-list-model.hpp"
#include "services/navigation/list-navigation.hpp"
#include "ui/views/view-utils.hpp"

SectionListModel::SectionListModel(QObject *parent) : QAbstractListModel(parent) {
  connect(&ThemeService::instance(), &ThemeService::themeChanged, this, [this]() {
    if (rowCount() > 0) emit dataChanged(index(0), index(rowCount() - 1), {IconSource});
  });
}

void SectionListModel::componentComplete() {
  m_complete = true;
  if (m_host) attach();
}

void SectionListModel::setHost(QmlViewHost *host) {
  if (m_host == host) return;
  m_host = host;
  emit hostChanged();
  // a model created from C++ is never completed by the QML engine
  if (m_host && (m_complete || !m_declared)) attach();
}

QQmlListProperty<ListSection> SectionListModel::sections() {
  using List = QQmlListProperty<ListSection>;
  return {
      this,
      &m_declaredSections,
      [](List *list, ListSection *section) {
        if (!section) return;
        static_cast<std::vector<ListSection *> *>(list->data)->emplace_back(section);
        qobject_cast<SectionListModel *>(list->object)->addSource(section);
      },
      [](List *list) {
        return static_cast<qsizetype>(static_cast<std::vector<ListSection *> *>(list->data)->size());
      },
      [](List *list, qsizetype i) { return static_cast<std::vector<ListSection *> *>(list->data)->at(i); },
      nullptr};
}

void SectionListModel::attach() {
  if (m_attached) return;
  m_attached = true;

  m_scope = ViewScope(m_host->context(), m_host);
  for (auto *source : m_sources)
    source->setScope(m_scope);

  connect(m_host, &QmlViewHost::searchTextChanged, this, [this]() { setFilter(m_host->searchText()); });
  connect(m_host, &QmlViewHost::reactivated, this, [this]() {
    for (auto *source : m_sources)
      source->onViewReactivated();
    refreshActionPanel();
  });
  connect(m_host, &QmlViewHost::aboutToPop, this, &SectionListModel::beforePop);
  m_host->setKeyHandler(
      [model = QPointer(this)](QKeyEvent *event) { return model && model->handleKey(event); });

  onAttached();
  for (auto *source : m_sources)
    source->initialize();
  if (const auto text = m_host->searchText(); !text.isEmpty()) setFilter(text);
  if (m_selectedIndex < 0) onSelectionCleared();
}

bool SectionListModel::handleKey(QKeyEvent *event) {
  if (event->type() != QEvent::KeyPress || event->isAutoRepeat() ||
      (event->modifiers() & ~Qt::KeypadModifier) != Qt::ControlModifier) {
    return false;
  }

  const Keyboard::KeyPress press(*event);
  const auto candidates = press.candidates();
  const auto digitKey = std::ranges::find_if(
      candidates, [](const Keyboard::Shortcut &c) { return c.key() >= Qt::Key_0 && c.key() <= Qt::Key_9; });
  if (digitKey == candidates.end()) return false;

  const int digit = digitKey->key() - Qt::Key_0;
  return activateQuickAccess(digit == 0 ? 9 : digit - 1);
}

void SectionListModel::refreshDetail() {
  std::optional<ListItemDetail> detail;
  int sourceIdx = 0;
  int itemIdx = 0;
  if (dataItemAt(m_selectedIndex, sourceIdx, itemIdx)) detail = m_sources[sourceIdx]->itemDetail(itemIdx);

  if (!detail && !m_detail) return;
  m_detail = std::move(detail);
  emit detailChanged();
}

void SectionListModel::addSource(SectionSource *source) {
  m_sources.push_back(source);
  source->setScope(m_scope);
  source->setOnDetailChanged([this]() { refreshDetail(); });
  source->setOnChanged([this](bool preserveSelection) {
    // sections declared in QML may get their data before the model belongs to a view
    if (m_declared && !m_attached) return;
    if (preserveSelection && !m_awaitingData) {
      auto saved = m_selectFirstOnReset;
      m_selectFirstOnReset = false;
      rebuild();
      m_selectFirstOnReset = saved;
      refreshActionPanel();
    } else {
      rebuild();
    }
  });
  rebuildCustomRoleDefaults();
}

void SectionListModel::clearSources() {
  for (auto *source : m_sources) {
    source->setOnChanged(nullptr);
    source->setOnDetailChanged(nullptr);
  }
  m_sources.clear();
  m_customRoleDefaults.clear();
}

void SectionListModel::setSelectFirstOnReset(bool value) {
  if (m_selectFirstOnReset != value) {
    m_selectFirstOnReset = value;
    emit selectFirstOnResetChanged();
  }
}

void SectionListModel::rebuild() { rebuildFlatList(); }

void SectionListModel::setFilter(const QString &text) {
  auto query = text.toStdString();
  for (auto *source : m_sources) {
    source->setFilter(query);
  }
  rebuild();
}

int SectionListModel::rowCount(const QModelIndex &parent) const {
  if (parent.isValid()) return 0;
  return static_cast<int>(m_flat.size());
}

QVariant SectionListModel::data(const QModelIndex &index, int role) const {
  if (!index.isValid() || index.row() < 0 || index.row() >= static_cast<int>(m_flat.size())) return {};

  const auto &flat = m_flat[index.row()];

  if (flat.kind == FlatItem::SectionHeader) {
    switch (role) {
    case IsSection:
      return true;
    case IsSelectable:
      return false;
    case SectionName: {
      auto *source = m_sources[flat.sourceIdx];
      auto name = source->sectionName();
      name.replace(QStringLiteral("{count}"), QString::number(source->count()));
      return name;
    }
    case Title:
      return QString();
    case Subtitle:
      return QString();
    case IconSource:
      return QString();
    case Accessory:
      return {};
    case IsDraggable:
      return false;
    case QuickAccessIndex:
      return -1;
    case ShortcutTokens:
      return QVariantList();
    default: {
      auto it = m_customRoleDefaults.find(role);
      return it != m_customRoleDefaults.end() ? it.value() : QVariant{};
    }
    }
  }

  auto *source = m_sources[flat.sourceIdx];

  switch (role) {
  case IsSection:
    return false;
  case IsSelectable:
    return true;
  case SectionName:
    return QString();
  case Title:
    return source->itemTitle(flat.itemIdx);
  case Subtitle:
    return source->itemSubtitle(flat.itemIdx);
  case IconSource:
    if (auto icon = source->itemIcon(flat.itemIdx)) return icon->toString();
    return QString();
  case Accessory:
    return qml::accessoriesToVariantList(source->itemAccessories(flat.itemIdx));
  case IsDraggable:
    return source->isDraggable(flat.itemIdx);
  case QuickAccessIndex:
    return quickAccessIndexForRow(index.row());
  case ShortcutTokens:
    return source->itemShortcut(flat.itemIdx).toDisplayTokens();
  default: {
    auto v = source->customData(flat.itemIdx, role);
    if (v.isValid()) return v;
    auto it = m_customRoleDefaults.find(role);
    return it != m_customRoleDefaults.end() ? it.value() : QVariant{};
  }
  }
}

QHash<int, QByteArray> SectionListModel::roleNames() const {
  QHash<int, QByteArray> roles = {
      {IsSection, "isSection"},
      {IsSelectable, "isSelectable"},
      {SectionName, "sectionName"},
      {Title, "title"},
      {Subtitle, "subtitle"},
      {IconSource, "iconSource"},
      {Accessory, "itemAccessory"},
      {IsDraggable, "isDraggable"},
      {QuickAccessIndex, "quickAccessIndex"},
      {ShortcutTokens, "shortcutTokens"},
  };
  for (auto *source : m_sources)
    roles.insert(source->customRoleNames());
  return roles;
}

void SectionListModel::setSelectedIndex(int index) {
  bool const changed = (m_selectedIndex != index);
  m_selectedIndex = index;
  if (changed) emit selectedIndexChanged();

  if (index < 0 || std::cmp_greater_equal(index, m_flat.size())) {
    m_lastSelectedItemId.clear();
    onSelectionCleared();
    refreshDetail();
    return;
  }

  const auto &flat = m_flat[index];
  if (flat.kind == FlatItem::SectionHeader) {
    m_lastSelectedItemId.clear();
    onSelectionCleared();
    refreshDetail();
    return;
  }

  auto *source = m_sources[flat.sourceIdx];
  auto id = source->itemId(flat.itemIdx);
  bool const sameItem = (id == m_lastSelectedItemId);
  m_lastSelectedItemId = id;

  if (!sameItem) { source->onSelected(flat.itemIdx); }

  auto panel = source->actionPanel(flat.itemIdx);
  if (panel) {
    m_scope.setActions(std::move(panel));
  } else if (!source->actionPanelPending(flat.itemIdx)) {
    m_scope.clearActions();
  }

  refreshDetail();
  emit itemSelected(source, flat.itemIdx);
}

void SectionListModel::startDrag(int index, QObject *dragSource) {
  int sourceIdx;
  int itemIdx;
  if (!dragSource || !dataItemAt(index, sourceIdx, itemIdx)) return;

  auto *source = m_sources[sourceIdx];
  DragUtils::startDrag(dragSource, source->dragMimeData(itemIdx), source->itemIcon(itemIdx));
}

void SectionListModel::refreshActionPanel() { setSelectedIndex(m_selectedIndex); }

void SectionListModel::activateSelected() { m_scope.executePrimaryAction(); }

int SectionListModel::nextSelectableIndex(int from, int direction) const {
  int const count = static_cast<int>(m_flat.size());
  return ListNavigation::nextIndex(from, direction, count,
                                   [&](int idx) { return m_flat[idx].kind != FlatItem::SectionHeader; });
}

int SectionListModel::quickAccessRow(int shortcutIndex) const {
  if (shortcutIndex < 0 || shortcutIndex >= QUICK_ACCESS_COUNT) return -1;

  int currentIndex = 0;
  for (std::size_t row = 0; row < m_flat.size(); ++row) {
    if (m_flat[row].kind == FlatItem::SectionHeader) continue;
    if (currentIndex == shortcutIndex) return static_cast<int>(row);
    ++currentIndex;
  }

  return -1;
}

int SectionListModel::quickAccessIndexForRow(int row) const {
  if (row < 0 || std::cmp_greater_equal(row, m_flat.size()) || m_flat[row].kind == FlatItem::SectionHeader) {
    return -1;
  }

  int shortcutIndex = 0;
  for (int currentRow = 0; currentRow <= row && shortcutIndex < QUICK_ACCESS_COUNT; ++currentRow) {
    if (m_flat[currentRow].kind == FlatItem::SectionHeader) continue;
    if (currentRow == row) return shortcutIndex < QUICK_ACCESS_COUNT ? shortcutIndex : -1;
    ++shortcutIndex;
  }

  return -1;
}

bool SectionListModel::activateQuickAccess(int shortcutIndex) {
  const int row = quickAccessRow(shortcutIndex);
  if (row < 0) return false;

  setSelectedIndex(row);
  activateSelected();
  return true;
}

int SectionListModel::nextSectionIndex(int from, int direction) const {
  int const count = static_cast<int>(m_flat.size());
  if (count == 0) return from;

  int currentSource = -1;
  if (from >= 0 && from < count) { currentSource = m_flat[from].sourceIdx; }

  auto firstDataItemFrom = [&](int idx) -> int {
    while (idx < count && m_flat[idx].kind != FlatItem::DataItem)
      ++idx;
    return (idx < count) ? idx : from;
  };

  if (direction > 0) {
    for (int idx = from + 1; idx < count; ++idx) {
      if (m_flat[idx].kind == FlatItem::DataItem && m_flat[idx].sourceIdx != currentSource) { return idx; }
      if (m_flat[idx].kind == FlatItem::SectionHeader && m_flat[idx].sourceIdx != currentSource) {
        return firstDataItemFrom(idx + 1);
      }
    }
    if (!ListNavigation::wrapEnabled()) return from;
    return nextSelectableIndex(-1, 1);
  }

  int currentStart = from;
  for (int idx = from - 1; idx >= 0; --idx) {
    if (m_flat[idx].kind == FlatItem::DataItem && m_flat[idx].sourceIdx == currentSource) {
      currentStart = idx;
    } else if (m_flat[idx].sourceIdx != currentSource || m_flat[idx].kind == FlatItem::SectionHeader) {
      break;
    }
  }

  if (currentStart < from) { return currentStart; }

  for (int idx = currentStart - 1; idx >= 0; --idx) {
    if (m_flat[idx].kind == FlatItem::SectionHeader || m_flat[idx].sourceIdx != currentSource) {
      int prevSource = -1;
      for (int j = idx; j >= 0; --j) {
        if (m_flat[j].kind == FlatItem::DataItem) {
          prevSource = m_flat[j].sourceIdx;
          break;
        }
      }
      if (prevSource < 0) break;
      for (int j = 0; j < count; ++j) {
        if (m_flat[j].kind == FlatItem::DataItem && m_flat[j].sourceIdx == prevSource) return j;
      }
      break;
    }
  }

  if (!ListNavigation::wrapEnabled()) return from;

  int lastSource = -1;
  for (int i = count - 1; i >= 0; --i) {
    if (m_flat[i].kind == FlatItem::DataItem) {
      lastSource = m_flat[i].sourceIdx;
      break;
    }
  }
  if (lastSource >= 0) {
    for (int i = 0; i < count; ++i) {
      if (m_flat[i].kind == FlatItem::DataItem && m_flat[i].sourceIdx == lastSource) return i;
    }
  }
  return from;
}

int SectionListModel::scrollTargetIndex(int index, int direction) const {
  if (direction < 0 && index > 0 && std::cmp_less(index, m_flat.size())) {
    if (m_flat[index - 1].kind == FlatItem::SectionHeader) return index - 1;
  }
  return index;
}

void SectionListModel::onSelectionCleared() {
  for (auto *source : m_sources)
    source->onSelectionCleared();

  if (auto panel = emptyActionPanel()) {
    m_scope.setActions(std::move(panel));
  } else {
    m_scope.clearActions();
  }
  emit selectionCleared();
}

std::unique_ptr<ActionPanelState> SectionListModel::emptyActionPanel() {
  for (const auto *source : m_sources) {
    if (auto panel = source->emptyActionPanel()) return panel;
  }
  return nullptr;
}

void SectionListModel::beforePop() {}

bool SectionListModel::dataItemAt(int row, int &sourceIdx, int &itemIdx) const {
  if (row < 0 || std::cmp_greater_equal(row, m_flat.size())) return false;
  const auto &flat = m_flat[row];
  if (flat.kind != FlatItem::DataItem) return false;
  sourceIdx = flat.sourceIdx;
  itemIdx = flat.itemIdx;
  return true;
}

void SectionListModel::rebuildCustomRoleDefaults() {
  m_customRoleDefaults.clear();
  for (auto *source : m_sources)
    m_customRoleDefaults.insert(source->customRoleDefaults());
}

void SectionListModel::rebuildFlatList() {
  if (m_awaitingData) {
    m_awaitingData = false;
    emit awaitingDataChanged();
  }

  std::vector<FlatItem> newFlat;

  for (int s = 0; std::cmp_less(s, m_sources.size()); ++s) {
    auto *source = m_sources[s];
    int const itemCount = source->count();
    if (itemCount == 0) continue;

    auto name = source->sectionName();
    if (!name.isEmpty()) {
      newFlat.push_back({.kind = FlatItem::SectionHeader, .sourceIdx = s, .itemIdx = -1});
    }

    for (int i = 0; i < itemCount; ++i) {
      newFlat.push_back({.kind = FlatItem::DataItem, .sourceIdx = s, .itemIdx = i});
    }
  }

  int const oldCount = static_cast<int>(m_flat.size());
  int const newCount = static_cast<int>(newFlat.size());

  if (m_selectFirstOnReset) {
    beginResetModel();
    m_flat = std::move(newFlat);
    m_selectedIndex = -1;
    m_lastSelectedItemId.clear();
    endResetModel();
    if (m_selectedIndex < 0) refreshDetail();
    return;
  }

  if (newCount < oldCount) {
    beginRemoveRows({}, newCount, oldCount - 1);
    m_flat = std::move(newFlat);
    endRemoveRows();
  } else if (newCount > oldCount) {
    beginInsertRows({}, oldCount, newCount - 1);
    m_flat = std::move(newFlat);
    endInsertRows();
  } else {
    m_flat = std::move(newFlat);
  }

  int const overlap = std::min(oldCount, newCount);
  if (overlap > 0) emit dataChanged(index(0), index(overlap - 1));

  int const prevSelected = m_selectedIndex;

  if (newCount == 0) {
    m_selectedIndex = -1;
  } else if (int restored = indexOfItemId(m_lastSelectedItemId); restored >= 0) {
    m_selectedIndex = restored;
  } else if (m_selectedIndex >= newCount) {
    m_selectedIndex = nextSelectableIndex(newCount, -1);
  } else if (m_selectedIndex >= 0 && m_flat[m_selectedIndex].kind == FlatItem::SectionHeader) {
    m_selectedIndex = nextSelectableIndex(m_selectedIndex, 1);
  }

  if (m_selectedIndex != prevSelected) emit selectedIndexChanged();
}

int SectionListModel::indexOfItemId(const QString &id) const {
  if (id.isEmpty()) return -1;

  for (int i = 0; std::cmp_less(i, m_flat.size()); ++i) {
    if (m_flat[i].kind != FlatItem::DataItem) continue;
    auto *source = m_sources[m_flat[i].sourceIdx];
    if (source->itemId(m_flat[i].itemIdx) == id) return i;
  }

  return -1;
}
