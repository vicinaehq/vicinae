#include "widgets/widget-chart.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include <ranges>

namespace widget_chart {

namespace {

struct Reading {
  double x;
  std::optional<double> value;
};

constexpr std::size_t THIN_BUCKETS = MAX_POINTS / 2;

// keeps the lowest and the highest reading of every stretch of time, and every gap
std::vector<std::pair<double, std::optional<double>>>
thin(std::vector<std::pair<double, std::optional<double>>> timed, double start, double end) {
  if (timed.size() <= MAX_POINTS || end <= start) return timed;

  std::vector<std::pair<double, std::optional<double>>> out;
  out.reserve(MAX_POINTS + 8);
  const double span = (end - start) / THIN_BUCKETS;
  std::size_t i = 0;

  for (std::size_t bucket = 0; bucket < THIN_BUCKETS && i < timed.size(); ++bucket) {
    const double limit = bucket + 1 == THIN_BUCKETS ? std::numeric_limits<double>::infinity()
                                                    : start + span * static_cast<double>(bucket + 1);
    std::optional<std::size_t> low;
    std::optional<std::size_t> high;
    bool gap = false;
    std::size_t gapIndex = 0;

    double lowValue = 0;
    double highValue = 0;

    for (; i < timed.size() && timed.at(i).first < limit; ++i) {
      const auto &value = timed.at(i).second;
      if (!value) {
        if (!gap) gapIndex = i;
        gap = true;
        continue;
      }
      if (!low || *value < lowValue) {
        low = i;
        lowValue = *value;
      }
      if (!high || *value > highValue) {
        high = i;
        highValue = *value;
      }
    }

    std::vector<std::size_t> keep;
    keep.reserve(3);
    if (low) keep.emplace_back(*low);
    if (high && high != low) keep.emplace_back(*high);
    if (gap) keep.emplace_back(gapIndex);
    std::ranges::sort(keep);
    for (const auto index : keep)
      out.emplace_back(timed.at(index));
  }

  return out;
}

} // namespace

Geometry compute(const Input &input) {
  Geometry geometry;
  std::vector<Reading> readings;

  std::optional<double> min = input.min;
  std::optional<double> max = input.max;

  if (min && max && *min >= *max) {
    geometry.warnings.emplace_back("min isn't below max: both are left out");
    min.reset();
    max.reset();
  }

  if (!input.timed.empty()) {
    auto timed = input.timed;
    std::ranges::stable_sort(timed, {}, [](const auto &p) { return p.first; });

    std::optional<double> start = input.start;
    std::optional<double> end = input.end;
    if (start && end && *start >= *end) {
      geometry.warnings.emplace_back("start isn't before end: both are left out");
      start.reset();
      end.reset();
    }

    std::erase_if(timed,
                  [&](const auto &p) { return (start && p.first < *start) || (end && p.first > *end); });
    if (timed.empty()) return geometry;

    const double from = start.value_or(timed.front().first);
    const double to = end.value_or(timed.back().first);
    timed = thin(std::move(timed), from, to);

    readings.reserve(timed.size());
    for (const auto &[time, value] : timed) {
      readings.emplace_back(Reading{.x = to > from ? (time - from) / (to - from) : 0.0, .value = value});
    }
  } else {
    if (input.start || input.end) geometry.warnings.emplace_back("start and end only apply to timed points");

    auto values = input.values;
    std::size_t numbers = 0;
    std::size_t first = values.size();
    // the last 120 numbers, with the gaps between them
    while (first > 0 && numbers < MAX_POINTS) {
      --first;
      if (values.at(first)) ++numbers;
    }
    if (first > 0) {
      geometry.warnings.emplace_back("more than 120 numbers: the last 120 are drawn");
      values.erase(values.begin(), values.begin() + static_cast<std::ptrdiff_t>(first));
    }

    const auto count = values.size();
    readings.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
      const double x = count > 1 ? static_cast<double>(i) / static_cast<double>(count - 1) : 0.5;
      readings.emplace_back(Reading{.x = x, .value = values.at(i)});
    }
  }

  std::size_t count = 0;
  double lowest = std::numeric_limits<double>::infinity();
  double highest = -std::numeric_limits<double>::infinity();
  for (const auto &reading : readings) {
    if (!reading.value) continue;
    const double value = *reading.value;
    ++count;
    lowest = std::min(lowest, value);
    highest = std::max(highest, value);
  }

  geometry.hasLine = count >= 2;
  if (count == 0) return geometry;

  if (input.referenceLine && !min && !max) {
    lowest = std::min(lowest, *input.referenceLine);
    highest = std::max(highest, *input.referenceLine);
  }

  const double bottom = min.value_or(max ? std::min(lowest, *max) : lowest);
  const double top = max.value_or(min ? std::max(highest, *min) : highest);
  const double range = top - bottom;

  const auto project = [&](double value) {
    if (range <= 0) return 0.5;
    return std::clamp((value - bottom) / range, 0.0, 1.0);
  };

  if (input.referenceLine) {
    if (*input.referenceLine < bottom || *input.referenceLine > top) {
      geometry.warnings.emplace_back("referenceLine is outside min and max: it's left out");
    } else {
      geometry.referenceLine = project(*input.referenceLine);
    }
  }

  std::vector<Point> current;
  current.reserve(readings.size());
  for (const auto &reading : readings) {
    if (!reading.value) {
      if (!current.empty()) geometry.segments.emplace_back(std::move(current));
      current.clear();
      continue;
    }
    current.emplace_back(Point{.x = reading.x, .y = project(*reading.value)});
  }
  if (!current.empty()) geometry.segments.emplace_back(std::move(current));

  return geometry;
}

} // namespace widget_chart
