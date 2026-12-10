#include "widgets/widget-presenter.hpp"
#include <QColor>
#include <algorithm>
#include <cmath>
#include "theme/theme.hpp"
#include "theme/theme-file.hpp"
#include "ui/image/url.hpp"
#include "ui/views/view-utils.hpp"
#include "widgets/widget-chart.hpp"

namespace widget_presenter {

namespace {

QString colorName(const ColorLike &color) {
  return ThemeService::instance().theme().resolve(color).name(QColor::HexArgb);
}

QVariant optionalColor(const std::optional<ColorLike> &color) {
  return color ? QVariant(colorName(*color)) : QVariant();
}

QVariant image(const std::optional<ImageLikeModel> &model, const std::filesystem::path &assets) {
  if (!model) return {};
  ImageURL url(*model, assets);
  return qml::imageSourceFor(url);
}

QVariant number(const std::optional<double> &value) {
  if (!value || !std::isfinite(*value)) return {};
  return *value;
}

QVariantMap text(const std::optional<WidgetTextModel> &model) {
  QVariantMap m;
  if (!model) return m;
  m.insert(QStringLiteral("value"), model->value);
  m.insert(QStringLiteral("color"), optionalColor(model->color));
  return m;
}

QVariantList accessories(const std::vector<WidgetAccessoryModel> &list, const std::filesystem::path &assets) {
  QVariantList out;
  out.reserve(static_cast<qsizetype>(list.size()));
  for (const auto &accessory : list) {
    QVariantMap m;
    if (accessory.text) {
      m.insert(QStringLiteral("text"), accessory.text->value);
      m.insert(QStringLiteral("color"), optionalColor(accessory.text->color));
    }
    m.insert(QStringLiteral("icon"), image(accessory.icon, assets));
    m.insert(QStringLiteral("tooltip"), accessory.tooltip.value_or(QString()));
    out.append(m);
  }
  return out;
}

QVariantMap chart(const WidgetItemModel &item) {
  const auto geometry = widget_chart::compute({
      .values = item.points,
      .timed = item.timedPoints,
      .min = item.min,
      .max = item.max,
      .referenceLine = item.referenceLine,
      .start = item.start,
      .end = item.end,
  });

  QVariantList segments;
  segments.reserve(static_cast<qsizetype>(geometry.segments.size()));
  for (const auto &segment : geometry.segments) {
    QVariantList points;
    points.reserve(static_cast<qsizetype>(segment.size()) * 2);
    // flat x, y pairs keep the list small for QML
    for (const auto &point : segment) {
      points.append(point.x);
      points.append(point.y);
    }
    segments.append(QVariant(points));
  }

  for (const auto &warning : geometry.warnings)
    qWarning().noquote() << "Widget chart" << item.title << ":" << QString::fromStdString(warning);

  return {
      {QStringLiteral("segments"), segments},
      {QStringLiteral("referenceLine"), number(geometry.referenceLine)},
      {QStringLiteral("hasLine"), geometry.hasLine},
  };
}

QVariant fraction(const std::optional<double> &value) {
  if (!value || std::isnan(*value)) return {};
  return std::clamp(*value, 0.0, 1.0);
}

QVariantMap item(const WidgetModel &model, const WidgetItemModel &item) {
  QVariantMap m;
  m.insert(QStringLiteral("id"), item.id.value_or(QString()));
  m.insert(QStringLiteral("title"), item.title);
  m.insert(QStringLiteral("subtitle"), text(item.subtitle));
  m.insert(QStringLiteral("icon"), image(item.icon, model.assets));
  m.insert(QStringLiteral("iconTooltip"), item.iconTooltip.value_or(QString()));
  m.insert(QStringLiteral("accessories"), accessories(item.accessories, model.assets));
  m.insert(QStringLiteral("value"), item.value.value_or(QString()));
  m.insert(QStringLiteral("hasValue"), item.value.has_value());
  m.insert(QStringLiteral("fraction"), fraction(item.fraction));
  m.insert(QStringLiteral("color"), optionalColor(item.color));
  m.insert(QStringLiteral("isStale"), item.isStale);
  m.insert(QStringLiteral("tooltip"), item.tooltip.value_or(QString()));
  m.insert(QStringLiteral("hasActions"), item.actions.has_value());
  if (model.kind == WidgetTemplate::Charts) m.insert(QStringLiteral("chart"), chart(item));
  return m;
}

} // namespace

QVariantMap present(const WidgetModel &model) {
  QVariantMap m;
  m.insert(QStringLiteral("kind"), QString::fromLatin1(widgetTemplateName(model.kind)));
  m.insert(QStringLiteral("variant"), model.variant);
  m.insert(QStringLiteral("isEmpty"), model.isEmpty());
  m.insert(QStringLiteral("isLoading"), model.isLoading);
  m.insert(QStringLiteral("canTogglePlayback"), model.onTogglePlayback.has_value());
  m.insert(QStringLiteral("title"), model.title);
  m.insert(QStringLiteral("subtitle"), model.subtitle.value_or(QString()));
  m.insert(QStringLiteral("color"), optionalColor(model.color));
  m.insert(QStringLiteral("endsAt"), number(model.endsAt));
  m.insert(QStringLiteral("startedAt"), number(model.startedAt));
  m.insert(QStringLiteral("duration"), number(model.duration));
  m.insert(QStringLiteral("pausedAt"), number(model.pausedAt));

  if (model.emptyState) {
    m.insert(QStringLiteral("emptyTitle"), model.emptyState->title);
    m.insert(QStringLiteral("emptySubtitle"), model.emptyState->subtitle.value_or(QString()));
  }

  if (model.media) {
    const auto &media = *model.media;
    m.insert(
        QStringLiteral("media"),
        QVariantMap{
            {QStringLiteral("title"), media.title},
            {QStringLiteral("artist"), media.artist.value_or(QString())},
            {QStringLiteral("artwork"), image(media.artwork, model.assets)},
            {QStringLiteral("appIcon"), image(media.appIcon, model.assets)},
            {QStringLiteral("duration"), number(media.duration)},
            {QStringLiteral("position"), media.position},
            {QStringLiteral("observedAt"), media.observedAt},
            {QStringLiteral("isPlaying"), media.isPlaying},
            {
                QStringLiteral("playIcon"),
                qml::imageSourceFor(
                    ImageURL::builtin(BuiltinIcon::PlayFilled).setFill(SemanticColor::Foreground)),
            },
            {
                QStringLiteral("pauseIcon"),
                qml::imageSourceFor(
                    ImageURL::builtin(BuiltinIcon::PauseFilled).setFill(SemanticColor::Foreground)),
            },
            {
                QStringLiteral("placeholder"),
                qml::imageSourceFor(ImageURL::builtin(BuiltinIcon::Music).setFill(SemanticColor::TextMuted)),
            },
        });
  }

  // stats rings without a color of their own, from the outside in
  if (model.kind == WidgetTemplate::Stats) {
    m.insert(QStringLiteral("palette"), QVariantList{
                                            colorName(SemanticColor::Red),
                                            colorName(SemanticColor::Green),
                                            colorName(SemanticColor::Blue),
                                            colorName(SemanticColor::Purple),
                                        });
    m.insert(QStringLiteral("staleIcon"),
             qml::imageSourceFor(ImageURL::builtin(BuiltinIcon::Clock).setFill(SemanticColor::TextMuted)));
  }

  QVariantList items;
  items.reserve(static_cast<qsizetype>(model.items.size()));
  for (const auto &entry : model.items)
    items.append(item(model, entry));
  m.insert(QStringLiteral("items"), items);

  return m;
}

} // namespace widget_presenter
