#pragma once
#include <QVariantMap>
#include "extension/model/widget-model.hpp"

/**
 * What a card shows, for QML: plain values with colors and images resolved, and charts as points in a unit
 * square. It doesn't depend on the card's size, so it can be saved and shown again at any size.
 */
namespace widget_presenter {

// colors in the current theme
QVariantMap present(const WidgetModel &model);

// colors as the extension gave them, so that what is saved shows in any theme once resolved
QVariantMap presentForSaving(const WidgetModel &model);
void resolveColors(QVariantMap &card);

} // namespace widget_presenter
