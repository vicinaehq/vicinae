#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include "widgets/widget-chart.hpp"

using namespace widget_chart;
using Catch::Approx;

TEST_CASE("numbers are spread evenly from the lowest to the highest", "[widget-chart]") {
  const auto g = compute({.values = {1.0, 3.0, 2.0}});
  REQUIRE(g.segments.size() == 1);
  REQUIRE(g.segments.at(0).size() == 3);
  CHECK(g.segments.at(0).at(0).x == Approx(0));
  CHECK(g.segments.at(0).at(0).y == Approx(0));
  CHECK(g.segments.at(0).at(1).x == Approx(0.5));
  CHECK(g.segments.at(0).at(1).y == Approx(1));
  CHECK(g.segments.at(0).at(2).y == Approx(0.5));
  CHECK(g.hasLine);
}

TEST_CASE("a null reading breaks the line", "[widget-chart]") {
  const auto g = compute({.values = {1.0, 2.0, std::nullopt, 3.0, 4.0}});
  REQUIRE(g.segments.size() == 2);
  CHECK(g.segments.at(0).size() == 2);
  CHECK(g.segments.at(1).size() == 2);
  CHECK(g.segments.at(1).at(0).x == Approx(0.75));
}

TEST_CASE("a fixed range clamps the points to its edges", "[widget-chart]") {
  const auto g = compute({.values = {-5.0, 50.0, 150.0}, .min = 0.0, .max = 100.0});
  REQUIRE(g.segments.size() == 1);
  CHECK(g.segments.at(0).at(0).y == Approx(0));
  CHECK(g.segments.at(0).at(1).y == Approx(0.5));
  CHECK(g.segments.at(0).at(2).y == Approx(1));
}

TEST_CASE("min not below max is left out", "[widget-chart]") {
  const auto g = compute({.values = {1.0, 2.0}, .min = 5.0, .max = 5.0});
  CHECK(g.segments.at(0).at(0).y == Approx(0));
  CHECK(g.segments.at(0).at(1).y == Approx(1));
  CHECK_FALSE(g.warnings.empty());
}

TEST_CASE("without a range the reference line widens it", "[widget-chart]") {
  const auto g = compute({.values = {10.0, 20.0}, .referenceLine = 30.0});
  REQUIRE(g.referenceLine);
  CHECK(g.referenceLine.value() == Approx(1));
  CHECK(g.segments.at(0).at(1).y == Approx(0.5));
}

TEST_CASE("a reference line outside the range is left out", "[widget-chart]") {
  const auto g = compute({.values = {10.0, 20.0}, .min = 0.0, .max = 25.0, .referenceLine = 30.0});
  CHECK_FALSE(g.referenceLine);
}

TEST_CASE("timed points are placed at their time within start and end", "[widget-chart]") {
  const auto g = compute({.timed = {{40.0, 1.0}, {20.0, 2.0}, {5.0, 9.0}}, .start = 10.0, .end = 50.0});
  REQUIRE(g.segments.size() == 1);
  REQUIRE(g.segments.at(0).size() == 2);
  CHECK(g.segments.at(0).at(0).x == Approx(0.25));
  CHECK(g.segments.at(0).at(1).x == Approx(0.75));
}

TEST_CASE("only the last 120 numbers are drawn", "[widget-chart]") {
  Input input;
  for (int i = 0; i < 200; ++i)
    input.values.emplace_back(static_cast<double>(i));
  const auto g = compute(input);
  REQUIRE(g.segments.size() == 1);
  CHECK(g.segments.at(0).size() == 120);
  CHECK_FALSE(g.warnings.empty());
}

TEST_CASE("many timed points are thinned out", "[widget-chart]") {
  Input input;
  for (int i = 0; i < 1000; ++i)
    input.timed.emplace_back(static_cast<double>(i), static_cast<double>(i % 7));
  const auto g = compute(input);
  REQUIRE(g.segments.size() == 1);
  CHECK(g.segments.at(0).size() <= 120);
  CHECK(g.segments.at(0).size() >= 60);
}

TEST_CASE("a single reading has no line", "[widget-chart]") {
  const auto g = compute({.values = {4.0}});
  CHECK_FALSE(g.hasLine);
}
