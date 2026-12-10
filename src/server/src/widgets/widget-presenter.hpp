#pragma once
#include <QVariantMap>
#include "extension/model/widget-model.hpp"

/**
 * What a card shows, for QML: plain values with colors and images resolved, and charts as points in a unit
 * square. It doesn't depend on the card's size, so it can be saved and shown again at any size.
 */
namespace widget_presenter {

QVariantMap present(const WidgetModel &model);

} // namespace widget_presenter
