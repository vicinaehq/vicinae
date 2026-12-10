#pragma once
#include <QString>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>
#include "extension/model/action-model.hpp"
#include "extension/model/image-model.hpp"
#include "theme/colors.hpp"

enum class WidgetTemplate : std::uint8_t { Charts, Gauges, List, Media, Stats, Status, Timer };

struct WidgetTextModel {
  QString value;
  std::optional<ColorLike> color;
};

struct WidgetAccessoryModel {
  std::optional<WidgetTextModel> text;
  std::optional<ImageLikeModel> icon;
  std::optional<QString> tooltip;
};

/**
 * One item of a template: a chart, a gauge, a list item or a stat. Only the fields of its template are set.
 */
struct WidgetItemModel {
  std::optional<QString> id;
  QString title;
  std::optional<WidgetTextModel> subtitle;
  std::optional<ImageLikeModel> icon;
  std::optional<QString> iconTooltip;
  std::vector<WidgetAccessoryModel> accessories;

  // charts: evenly spaced values, or readings at their time (ms since the epoch); nullopt breaks the line
  std::vector<std::optional<double>> points;
  std::vector<std::pair<double, std::optional<double>>> timedPoints;
  std::optional<double> min;
  std::optional<double> max;
  std::optional<double> referenceLine;
  std::optional<double> start;
  std::optional<double> end;

  // gauges and stats
  std::optional<double> fraction;
  std::optional<QString> value;
  bool isStale = false;
  std::optional<QString> tooltip;

  std::optional<ColorLike> color;
  std::optional<ActionPannelModel> actions;
};

struct WidgetEmptyStateModel {
  QString title;
  std::optional<QString> subtitle;
};

struct WidgetMediaModel {
  QString title;
  double position = 0;
  double observedAt = 0;
  bool isPlaying = false;
  std::optional<QString> artist;
  std::optional<ImageLikeModel> artwork;
  std::optional<double> duration;
  std::optional<ImageLikeModel> appIcon;
};

struct WidgetModel {
  static constexpr std::size_t MAX_ITEMS = 12;

  WidgetTemplate kind = WidgetTemplate::Status;
  bool isLoading = true;

  // gauges: "ring" or "dial"; list: "tiles" or "rows"
  QString variant;

  // status and timer
  QString title;
  std::optional<QString> subtitle;

  // timer, all in ms since the epoch but `duration`
  std::optional<double> endsAt;
  std::optional<double> startedAt;
  std::optional<double> duration;
  std::optional<double> pausedAt;
  std::optional<ColorLike> color;

  std::optional<WidgetMediaModel> media;
  std::optional<QString> onTogglePlayback;
  std::optional<QString> onNext;
  std::optional<QString> onPrevious;

  std::vector<WidgetItemModel> items;
  std::optional<WidgetEmptyStateModel> emptyState;
  std::optional<ActionPannelModel> actions;

  // mistakes that were fixed rather than failing the render, for the development console
  std::vector<QString> warnings;
};
