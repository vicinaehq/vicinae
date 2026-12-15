#include "widgets/widget-row-model.hpp"
#include "common/enumerate.hpp"
#include "extension/extension-widget.hpp"
#include "ui/views/view-utils.hpp"
#include "widgets/widget-controller.hpp"
#include "widgets/widget-layout.hpp"
#include "widgets/widget-presenter.hpp"

WidgetRowModel::WidgetRowModel(WidgetController &controller, QObject *parent, bool listsHidden)
    : QAbstractListModel(parent), m_controller(controller), m_listsHidden(listsHidden) {
  connect(&controller, &WidgetController::rowChanged, this, &WidgetRowModel::sync);
  connect(&controller, &WidgetController::cardChanged, this, [this](int card) {
    if (card < 0 || card >= std::ssize(m_controller.cards())) return;
    const auto &id = m_controller.cards().at(card)->id;
    m_content.erase(id);
    const auto it = std::ranges::find(m_ids, id);
    if (it == m_ids.end()) return;
    const auto row = static_cast<int>(std::distance(m_ids.begin(), it));
    emit dataChanged(index(row), index(row));
  });
  connect(&controller, &WidgetController::selectionChanged, this, [this] {
    if (!m_ids.empty()) emit dataChanged(index(0), index(rowCount() - 1), {SelectedRole});
    emit selectionChanged();
  });
  sync();
}

void WidgetRowModel::sync() {
  std::vector<std::string> next;
  if (m_listsHidden || m_controller.isVisible()) {
    next.reserve(m_controller.cards().size());
    for (const auto &card : m_controller.cards())
      next.emplace_back(card->id);
  }
  // a gesture holds indexes into the row: they mean nothing once the cards change
  if (next != m_ids) cancelDrag();

  for (int row = static_cast<int>(m_ids.size()) - 1; row >= 0; --row) {
    if (std::ranges::contains(next, m_ids.at(row))) continue;
    beginRemoveRows({}, row, row);
    m_content.erase(m_ids.at(row));
    m_ids.erase(m_ids.begin() + row);
    endRemoveRows();
  }

  // the cards that stay take their new order: everything before a row is already in place
  const auto kept = next |
                    std::views::filter([this](const auto &id) { return std::ranges::contains(m_ids, id); }) |
                    std::ranges::to<std::vector>();
  for (const auto &[target, id] : vicinae::enumerate(kept)) {
    const auto from = static_cast<int>(std::distance(m_ids.begin(), std::ranges::find(m_ids, id)));
    const auto to = static_cast<int>(target);
    if (from == to) continue;
    beginMoveRows({}, from, from, {}, to);
    std::rotate(m_ids.begin() + to, m_ids.begin() + from, m_ids.begin() + from + 1);
    endMoveRows();
  }

  for (const auto &[position, id] : vicinae::enumerate(next)) {
    const auto row = static_cast<int>(position);
    if (row < std::ssize(m_ids) && m_ids.at(row) == id) continue;
    beginInsertRows({}, row, row);
    m_ids.insert(m_ids.begin() + row, id);
    endInsertRows();
  }

  // sizes, pages and selection may have changed with the row
  if (!m_ids.empty()) emit dataChanged(index(0), index(static_cast<int>(m_ids.size()) - 1));
  emit rowChanged();
}

int WidgetRowModel::rowCount(const QModelIndex &parent) const {
  return parent.isValid() ? 0 : static_cast<int>(m_ids.size());
}

int WidgetRowModel::cardIndex(int row) const {
  if (row < 0 || row >= std::ssize(m_ids)) return -1;
  const auto &cards = m_controller.cards();
  const auto it = std::ranges::find_if(cards, [&](const auto &card) { return card->id == m_ids.at(row); });
  return it != cards.end() ? static_cast<int>(std::distance(cards.begin(), it)) : -1;
}

const QVariantMap &WidgetRowModel::content(int card) const {
  const auto &entry = *m_controller.cards().at(card);
  auto it = m_content.find(entry.id);
  if (it == m_content.end()) {
    it = m_content.emplace(entry.id, entry.shown ? widget_presenter::present(*entry.shown) : entry.saved)
             .first;
  }
  return it->second;
}

QVariant WidgetRowModel::data(const QModelIndex &index, int role) const {
  if (!index.isValid()) return {};
  const int row = cardIndex(index.row());
  if (row < 0) return {};
  const auto &card = *m_controller.cards().at(row);

  switch (role) {
  case UnitsRole:
    return card.size;
  case CardStateRole:
    return WidgetController::stateName(card.state);
  case ContentRole:
    return content(row);
  case PageItemsRole: {
    const auto items = content(row).value(QStringLiteral("items")).toList();
    const auto perPage = m_controller.itemsPerPage(row);
    const auto begin = std::min<qsizetype>(static_cast<qsizetype>(card.page) * perPage, items.size());
    return items.mid(begin, perPage);
  }
  case PageRole:
    return card.page;
  case PageCountRole:
    return m_controller.pageCount(row);
  case PerPageRole:
    return m_controller.itemsPerPage(row);
  case SelectedRole:
    return m_controller.selectedIndex() == row;
  case WidgetTitleRole:
    return card.widget->name();
  case IconRole:
    return qml::imageSourceFor(card.widget->iconUrl());
  default:
    return {};
  }
}

QHash<int, QByteArray> WidgetRowModel::roleNames() const {
  return {
      {UnitsRole, "units"},         {CardStateRole, "cardState"}, {ContentRole, "content"},
      {PageItemsRole, "pageItems"}, {PageRole, "page"},           {PageCountRole, "pageCount"},
      {PerPageRole, "perPage"},     {SelectedRole, "selected"},   {WidgetTitleRole, "widgetTitle"},
      {IconRole, "icon"},
  };
}

void WidgetRowModel::setShown(bool shown) {
  if (m_shown == shown) return;
  m_shown = shown;
  if (!shown) cancelDrag();
  m_controller.setShown(shown);
  emit shownChanged();
}

int WidgetRowModel::selectedIndex() const { return m_controller.selectedIndex(); }

void WidgetRowModel::select(int index) { m_controller.select(cardIndex(index)); }

void WidgetRowModel::clearSelection() { m_controller.clearSelection(); }

void WidgetRowModel::activateItem(int index, int position) {
  const int card = cardIndex(index);
  m_controller.select(card);
  m_controller.activateItem(card, position);
}

void WidgetRowModel::setPage(int index, int page) { m_controller.setPage(cardIndex(index), page); }

void WidgetRowModel::activate(int index) {
  const int card = cardIndex(index);
  m_controller.select(card);
  m_controller.activatePrimary(card);
}

QVariantList WidgetRowModel::sizes() const {
  QVariantList sizes;
  for (int row = 0; row < rowCount(); ++row)
    sizes.append(data(index(row), UnitsRole));
  return sizes;
}

void WidgetRowModel::setDragging(bool dragging) {
  if (m_dragging == dragging) return;
  m_dragging = dragging;
  emit draggingChanged();
}

void WidgetRowModel::cancelDrag() {
  if (!m_dragging) return;
  emit dragCancelled();
  setDragging(false);
}

void WidgetRowModel::moveTo(int from, int to) { m_controller.moveTo(cardIndex(from), cardIndex(to)); }

void WidgetRowModel::insert(const QString &widgetId, int position) {
  m_controller.add(widgetId.toStdString(), cardIndex(position));
}

void WidgetRowModel::remove(int index) {
  const int card = cardIndex(index);
  if (card < 0) return;
  // a copy: removing the card destroys it
  const auto id = m_controller.cards().at(card)->id;
  m_controller.remove(id);
}

QVariantList WidgetRowModel::numbers() {
  std::vector<QVariantList> items(m_ids.size());
  std::vector<int> cards(m_ids.size(), 0);
  for (std::size_t row = 0; row < m_ids.size(); ++row)
    items.at(row) = QVariantList(std::ssize(m_controller.visibleItems(cardIndex(static_cast<int>(row)))), 0);

  int number = 0;
  for (const auto &[card, position] : m_controller.rowNumbers()) {
    ++number;
    const auto it = std::ranges::find(m_ids, m_controller.cards().at(card)->id);
    if (it == m_ids.end()) continue;
    const auto row = std::distance(m_ids.begin(), it);
    if (position < 0)
      cards.at(row) = number;
    else
      items.at(row).replace(position, number);
  }

  QVariantList result;
  result.reserve(std::ssize(m_ids));
  for (std::size_t row = 0; row < m_ids.size(); ++row)
    result.append(
        QVariantMap{{QStringLiteral("card"), cards.at(row)}, {QStringLiteral("items"), items.at(row)}});
  return result;
}

QVariantList WidgetRowModel::nearestSizes(int index, double units) const {
  const int card = cardIndex(index);
  std::optional<std::vector<int>> best;
  double bestDistance = 0;
  for (const int size : widget_layout::CARD_SIZES) {
    const double distance = std::abs(size - units);
    if (best && distance >= bestDistance) continue;
    if (auto sizes = m_controller.sizesWith(card, size)) {
      best = std::move(sizes);
      bestDistance = distance;
    }
  }
  QVariantList result;
  for (const int size : best.value_or(std::vector<int>{}))
    result.append(size);
  return result;
}

void WidgetRowModel::setSize(int index, int size) { m_controller.setSize(cardIndex(index), size); }

void WidgetRowModel::togglePlayback(int index) { m_controller.togglePlayback(cardIndex(index)); }
