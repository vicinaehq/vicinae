#pragma once
#include <QVariantMap>
#include <optional>
#include "extension/model/widget-model.hpp"

/**
 * What a card shows, for QML: plain values with colors and images resolved, and charts as points in a unit
 * square. It doesn't depend on the card's size, so it can be saved and shown again at any size.
 */
namespace widget_presenter {

QVariantMap present(const WidgetModel &model);

QString templateName(WidgetTemplate kind);
std::optional<WidgetTemplate> templateFromName(QStringView name);

// whether the card has nothing to show but its empty state
bool isEmpty(const WidgetModel &model);

// items of each page, for the template and the card's width in units
int itemsPerPage(WidgetTemplate kind, const QString &variant, int units);

} // namespace widget_presenter
