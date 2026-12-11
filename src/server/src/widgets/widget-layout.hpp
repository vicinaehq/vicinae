#pragma once
#include <QStringView>
#include <array>
#include <cstddef>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>
#include "config/config.hpp"
#include "extension/model/widget-model.hpp"

/**
 * The widget row: up to four cards sharing twelve units, so that it is always full.
 * Cards keep their size when they move; adding or removing one shares the row out equally again.
 */
namespace widget_layout {

constexpr int ROW_UNITS = 12;
constexpr std::size_t MAX_CARDS = 4;
constexpr auto CARD_SIZES = std::to_array({3, 4, 6, 8, 9, 12});
constexpr int MAX_PAGES = 4;

bool isValid(std::span<const int> sizes);

// the sizes of a row of `count` cards of equal width
std::vector<int> equal(std::size_t count);

// the sizes once the card at `index` takes its next larger (or smaller) size, if it can
std::optional<std::vector<int>> larger(std::span<const int> sizes, std::size_t index);
std::optional<std::vector<int>> smaller(std::span<const int> sizes, std::size_t index);

// the sizes once the card at `index` takes exactly `size`, giving or taking units from the others
std::optional<std::vector<int>> resize(std::span<const int> sizes, std::size_t index, int size);

// the sizes themselves when they fill the row, an equal share otherwise
std::vector<int> fitted(std::span<const int> sizes);

// items of each page, for the template and the card's width in units
int itemsPerPage(WidgetTemplate kind, QStringView variant, int units);
int pageCount(std::size_t items, int perPage);

/**
 * Editing the row as configured. It may name widgets that aren't installed at the moment: they keep their
 * place, and the row is shown without them.
 */
using Row = std::vector<config::WidgetSlot>;

// without duplicates, and without the widgets past the fourth
Row normalized(Row row);
// adding or removing widgets shares the row out equally; a widget added `before` another takes its place
Row add(Row row, const std::string &id, std::string_view before = {});
Row remove(Row row, std::span<const std::string> ids);
// `from` takes the place of `to`, the widgets in between shift over, sizes go with their widgets
Row moveTo(Row row, std::string_view from, std::string_view to);
// the widgets of `sized` take their size from there
Row withSizes(Row row, std::span<const config::WidgetSlot> sized);

} // namespace widget_layout
