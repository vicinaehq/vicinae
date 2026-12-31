#pragma once

// Precompiled header for vicinae-server (USE_PRECOMPILED_HEADERS).
//
// Only put stable third-party headers here: changing this file, or any header it pulls in,
// rebuilds every translation unit of the target. Project headers do not belong here.
// Everything listed must be available on every platform we build on.

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <expected>
#include <filesystem>
#include <format>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <ranges>
#include <set>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>

#include <QAbstractListModel>
#include <QByteArray>
#include <QCoreApplication>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QFuture>
#include <QFutureWatcher>
#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QMimeData>
#include <QObject>
#include <QPointer>
#include <QProcess>
#include <QString>
#include <QStringList>
#include <QTimer>
#include <QUrl>
#include <QVariant>
#include <QVariantList>
#include <QVariantMap>

#include <QColor>
#include <QGuiApplication>
#include <QImage>
#include <QPainter>

#include <QtQml/qqmlprivate.h>
#include <QtQml/qqmlregistration.h>
#include <QQuickItem>
#include <QQuickWindow>

#include <glaze/glaze.hpp>
