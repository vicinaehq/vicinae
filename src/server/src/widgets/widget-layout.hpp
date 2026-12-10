#pragma once
#include <array>
#include <cstddef>
#include <optional>
#include <span>
#include <vector>

/**
 * The widget row: up to four cards sharing twelve units, so that it is always full.
 * Cards keep their size when they move; adding or removing one shares the row out equally again.
 */
namespace widget_layout {

constexpr int ROW_UNITS = 12;
constexpr std::size_t MAX_CARDS = 4;
constexpr auto CARD_SIZES = std::to_array({3, 4, 6, 8, 9, 12});

bool isValid(std::span<const int> sizes);

// the sizes of a row of `count` cards of equal width
std::vector<int> equal(std::size_t count);

// the sizes once the card at `index` takes its next larger (or smaller) size, if it can
std::optional<std::vector<int>> larger(std::span<const int> sizes, std::size_t index);
std::optional<std::vector<int>> smaller(std::span<const int> sizes, std::size_t index);

// the sizes once the card at `index` takes exactly `size`, giving or taking units from the others
std::optional<std::vector<int>> resize(std::span<const int> sizes, std::size_t index, int size);

} // namespace widget_layout
