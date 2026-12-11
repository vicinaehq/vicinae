#include <catch2/catch_test_macros.hpp>
#include <array>
#include <string>
#include <vector>
#include "config/config.hpp"
#include "widgets/widget-layout.hpp"

using namespace widget_layout;

namespace {

using Slots = std::vector<std::pair<std::string, int>>;

Row row(const Slots &list) {
  Row out;
  out.reserve(list.size());
  for (const auto &[id, size] : list)
    out.emplace_back(config::WidgetSlot{.id = id, .size = size});
  return out;
}

Slots entries(const Row &row) {
  Slots out;
  out.reserve(row.size());
  for (const auto &slot : row)
    out.emplace_back(slot.id, slot.size);
  return out;
}

} // namespace

TEST_CASE("editing the row keeps the widgets that aren't installed", "[widget-row]") {
  // `missing` isn't installed: the row shows `a` and `b` only
  const auto configured = row({{"a", 4}, {"missing", 4}, {"b", 4}});

  CHECK(entries(moveTo(configured, "b", "a")) == Slots{{"b", 4}, {"a", 4}, {"missing", 4}});
  CHECK(entries(withSizes(configured, row({{"a", 8}, {"b", 4}}))) ==
        Slots{{"a", 8}, {"missing", 4}, {"b", 4}});

  const std::array removed{std::string("a")};
  CHECK(entries(remove(configured, removed)) == Slots{{"missing", 6}, {"b", 6}});
}

TEST_CASE("adding a widget shares the row out equally", "[widget-row]") {
  CHECK(entries(add(row({}), "a")) == Slots{{"a", 12}});
  CHECK(entries(add(row({{"a", 8}, {"b", 4}}), "c")) == Slots{{"a", 4}, {"b", 4}, {"c", 4}});
  CHECK(entries(add(row({{"a", 4}, {"b", 4}, {"c", 4}}), "d")) ==
        Slots{{"a", 3}, {"b", 3}, {"c", 3}, {"d", 3}});
  // already there, or no room left
  CHECK(entries(add(row({{"a", 8}, {"b", 4}}), "a")) == Slots{{"a", 8}, {"b", 4}});
  CHECK(entries(add(row({{"a", 3}, {"b", 3}, {"c", 3}, {"d", 3}}), "e")).size() == 4);
}

TEST_CASE("a widget dropped before another takes its place", "[widget-row]") {
  CHECK(entries(add(row({{"a", 6}, {"b", 6}}), "c", "a")) == Slots{{"c", 4}, {"a", 4}, {"b", 4}});
  CHECK(entries(add(row({{"a", 6}, {"b", 6}}), "c", "b")) == Slots{{"a", 4}, {"c", 4}, {"b", 4}});
  // before a widget that isn't there: at the end
  CHECK(entries(add(row({{"a", 6}, {"b", 6}}), "c", "x")) == Slots{{"a", 4}, {"b", 4}, {"c", 4}});
}

TEST_CASE("removing a widget shares the row out equally again", "[widget-row]") {
  const std::array b{std::string("b")};
  CHECK(entries(remove(row({{"a", 3}, {"b", 3}, {"c", 6}}), b)) == Slots{{"a", 6}, {"c", 6}});
  CHECK(entries(remove(row({{"a", 8}, {"b", 4}}), b)) == Slots{{"a", 12}});

  const std::array unknown{std::string("x")};
  CHECK(entries(remove(row({{"a", 8}, {"b", 4}}), unknown)) == Slots{{"a", 8}, {"b", 4}});
}

TEST_CASE("moving a widget shifts the others over and keeps every size", "[widget-row]") {
  const auto configured = row({{"a", 3}, {"b", 3}, {"c", 6}});
  CHECK(entries(moveTo(configured, "a", "c")) == Slots{{"b", 3}, {"c", 6}, {"a", 3}});
  CHECK(entries(moveTo(configured, "c", "a")) == Slots{{"c", 6}, {"a", 3}, {"b", 3}});
  CHECK(entries(moveTo(configured, "a", "b")) == Slots{{"b", 3}, {"a", 3}, {"c", 6}});
  CHECK(entries(moveTo(configured, "a", "x")) == entries(configured));
}

TEST_CASE("saved sizes that don't fill the row show as equal shares", "[widget-row]") {
  CHECK(fitted(std::vector{5, 7}) == std::vector{6, 6});
  CHECK(fitted(std::vector{12, 12}) == std::vector{6, 6});
  CHECK(fitted(std::vector{9, 3}) == std::vector{9, 3});
}

TEST_CASE("a saved row loses its duplicates and the widgets past the fourth", "[widget-row]") {
  CHECK(entries(normalized(row({{"a", 6}, {"a", 6}, {"b", 6}}))) == Slots{{"a", 6}, {"b", 6}});
  CHECK(entries(normalized(row({{"a", 3}, {"b", 3}, {"c", 3}, {"d", 3}, {"e", 3}}))) ==
        Slots{{"a", 3}, {"b", 3}, {"c", 3}, {"d", 3}});
  CHECK(entries(normalized(row({{"a", 3}, {"b", 3}, {"a", 3}, {"c", 3}, {"d", 3}, {"e", 3}}))) ==
        Slots{{"a", 3}, {"b", 3}, {"c", 3}, {"d", 3}});
}
