#pragma once
#include <QString>
#include <functional>
#include "ui/image/url.hpp"
#include "ui/views/qml-view-host.hpp"

/// Ready-made views for C++ code that needs to push one.
namespace views {

/// A centered icon, title and description, with nothing to interact with.
QmlViewHost *empty(const QString &title, const QString &description, const ImageURL &icon = {});

/// A markdown page under its icon, with one action to move on.
QmlViewHost *intro(const QString &markdown, const ImageURL &icon, const QString &actionLabel,
                   std::function<void()> action);

/// A centered icon, title and description for short setup screens, with one action to move on.
QmlViewHost *intro(const QString &title, const QString &description, const ImageURL &icon,
                   const QString &actionLabel, std::function<void()> action);

/// A form editing the keywords an item is indexed by. `save` tells whether they could be stored.
QmlViewHost *editKeywords(const QString &keywords, std::function<bool(const QString &)> save,
                          const QString &infoText);

} // namespace views
