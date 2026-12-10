#pragma once
#include <optional>
#include <string>
#include <utility>
#include <vector>

/**
 * Where a widget chart draws its line, in a unit square: x from 0 (left) to 1 (right), y from 0 (bottom)
 * to 1 (top). Raycast's rules: a null reading breaks the line, values are clamped to the chart's range,
 * only the last 120 numbers are drawn and timed readings are thinned out across their time.
 */
namespace widget_chart {

constexpr std::size_t MAX_POINTS = 120;

struct Point {
  double x = 0;
  double y = 0;
};

struct Input {
  std::vector<std::optional<double>> values;
  std::vector<std::pair<double, std::optional<double>>> timed;
  std::optional<double> min;
  std::optional<double> max;
  std::optional<double> referenceLine;
  std::optional<double> start;
  std::optional<double> end;
};

struct Geometry {
  // runs of the line between gaps; a run of a single reading is drawn as a dot
  std::vector<std::vector<Point>> segments;
  std::optional<double> referenceLine;
  // fewer than two readings: the chart shows its text without a line
  bool hasLine = false;
  std::vector<std::string> warnings;
};

Geometry compute(const Input &input);

} // namespace widget_chart
