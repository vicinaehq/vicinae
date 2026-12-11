#include "widgets/widget-layout.hpp"
#include <algorithm>
#include <cstdlib>
#include <limits>
#include <numeric>
#include <ranges>

namespace widget_layout {

namespace {

bool isCardSize(int size) { return std::ranges::contains(CARD_SIZES, size); }

// every way to fill the row with `count` cards
void compositions(std::size_t count, int remaining, std::vector<int> &current,
                  std::vector<std::vector<int>> &out) {
  if (current.size() == count) {
    if (remaining == 0) out.emplace_back(current);
    return;
  }
  for (const int size : CARD_SIZES) {
    if (size > remaining) break;
    current.emplace_back(size);
    compositions(count, remaining - size, current, out);
    current.pop_back();
  }
}

/**
 * How much a layout moves the other cards: the units they change by, nearest neighbours first so that
 * a card grows into the card next to it rather than one further away, and the right one before the left.
 */
long long cost(std::span<const int> from, std::span<const int> to, std::size_t index) {
  constexpr long long WEIGHT = 32;
  long long total = 0;
  for (const auto [i, a, b] : std::views::zip(std::views::iota(std::size_t{0}), from, to)) {
    if (i == index || a == b) continue;
    const auto distance = static_cast<long long>(i > index ? i - index : index - i);
    const long long side = i > index ? 0 : 1;
    total += static_cast<long long>(std::abs(a - b)) * (distance * 2 + side) * WEIGHT;
  }
  return total;
}

Row shared(Row row) {
  for (const auto &[slot, size] : std::views::zip(row, equal(row.size())))
    slot.size = size;
  return row;
}

} // namespace

bool isValid(std::span<const int> sizes) {
  if (sizes.empty() || sizes.size() > MAX_CARDS) return false;
  return std::ranges::all_of(sizes, isCardSize) &&
         std::accumulate(sizes.begin(), sizes.end(), 0) == ROW_UNITS;
}

std::vector<int> equal(std::size_t count) {
  if (count == 0 || count > MAX_CARDS) return {};
  return std::vector<int>(count, ROW_UNITS / static_cast<int>(count));
}

std::optional<std::vector<int>> resize(std::span<const int> sizes, std::size_t index, int size) {
  if (index >= sizes.size() || !isCardSize(size)) return std::nullopt;
  if (sizes.subspan(index).front() == size) return std::vector<int>(sizes.begin(), sizes.end());

  std::vector<std::vector<int>> candidates;
  std::vector<int> current;
  current.reserve(sizes.size());
  compositions(sizes.size(), ROW_UNITS, current, candidates);

  std::optional<std::vector<int>> best;
  long long bestCost = std::numeric_limits<long long>::max();

  for (auto &candidate : candidates) {
    if (candidate.at(index) != size) continue;
    const auto c = cost(sizes, candidate, index);
    if (c < bestCost) {
      bestCost = c;
      best = std::move(candidate);
    }
  }

  return best;
}

std::optional<std::vector<int>> larger(std::span<const int> sizes, std::size_t index) {
  if (index >= sizes.size()) return std::nullopt;
  for (const int size : CARD_SIZES) {
    if (size <= sizes.subspan(index).front()) continue;
    if (auto result = resize(sizes, index, size)) return result;
  }
  return std::nullopt;
}

std::optional<std::vector<int>> smaller(std::span<const int> sizes, std::size_t index) {
  if (index >= sizes.size()) return std::nullopt;
  for (const int size : CARD_SIZES | std::views::reverse) {
    if (size >= sizes.subspan(index).front()) continue;
    if (auto result = resize(sizes, index, size)) return result;
  }
  return std::nullopt;
}

std::vector<int> fitted(std::span<const int> sizes) {
  if (isValid(sizes)) return {sizes.begin(), sizes.end()};
  return equal(sizes.size());
}

int itemsPerPage(WidgetTemplate kind, QStringView variant, int units) {
  switch (kind) {
  case WidgetTemplate::Charts:
  case WidgetTemplate::Stats:
    if (kind == WidgetTemplate::Stats && units == 8) return 3;
    if (units <= 4) return 1;
    if (units <= 8) return 2;
    if (units <= 9) return 3;
    return 4;
  case WidgetTemplate::Gauges:
    if (units <= 3) return 1;
    if (units <= 4) return 2;
    if (units <= 6) return 3;
    return 4;
  case WidgetTemplate::List:
    if (variant == u"rows") {
      if (units <= 4) return 3;
      if (units <= 8) return 6;
      return 9;
    }
    if (units <= 4) return 1;
    if (units <= 8) return 2;
    if (units <= 9) return 3;
    return 4;
  default:
    return 1;
  }
}

int pageCount(std::size_t items, int perPage) {
  const auto per = static_cast<std::size_t>(std::max(perPage, 1));
  return std::clamp(static_cast<int>((items + per - 1) / per), 1, MAX_PAGES);
}

Row normalized(Row row) {
  Row out;
  out.reserve(std::min(row.size(), MAX_CARDS));
  for (auto &slot : row) {
    if (out.size() == MAX_CARDS) break;
    if (std::ranges::contains(out, slot.id, &config::WidgetSlot::id)) continue;
    out.emplace_back(std::move(slot));
  }
  return out;
}

Row add(Row row, const std::string &id, std::string_view before) {
  if (row.size() >= MAX_CARDS || std::ranges::contains(row, id, &config::WidgetSlot::id)) return row;
  row.emplace(std::ranges::find(row, before, &config::WidgetSlot::id),
              config::WidgetSlot{.id = id, .size = ROW_UNITS});
  return shared(std::move(row));
}

Row remove(Row row, std::span<const std::string> ids) {
  if (!std::erase_if(row, [&](const auto &slot) { return std::ranges::contains(ids, slot.id); })) return row;
  return shared(std::move(row));
}

Row moveTo(Row row, std::string_view from, std::string_view to) {
  const auto source = std::ranges::find(row, from, &config::WidgetSlot::id);
  const auto target = std::ranges::find(row, to, &config::WidgetSlot::id);
  if (source == row.end() || target == row.end()) return row;
  if (source < target) {
    std::rotate(source, source + 1, target + 1);
  } else {
    std::rotate(target, source, source + 1);
  }
  return row;
}

Row withSizes(Row row, std::span<const config::WidgetSlot> sized) {
  for (auto &slot : row) {
    if (const auto it = std::ranges::find(sized, slot.id, &config::WidgetSlot::id); it != sized.end())
      slot.size = it->size;
  }
  return row;
}

} // namespace widget_layout
