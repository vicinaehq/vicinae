#pragma once
#include <QCoreApplication>
#include <QObject>
#include <QStringList>
#include <QVariantList>
#include <QtQml/qqmlregistration.h>
#include <ranges>
#include "service-registry.hpp"
#include "services/app-service/app-service.hpp"
#include "services/toast/toast-service.hpp"
#include "ui/image/image-url.hpp"
#include "ui/qml-engine-scope.hpp"

class AppsBridge : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(Apps)
  QML_SINGLETON

public:
  static AppsBridge *create(QQmlEngine *, QJSEngine *) { return QmlEngineScope::global<AppsBridge>(); }

  explicit AppsBridge(QObject *parent) : QObject(parent) {}

  /// The apps that can open a file, a URL or a mime type. Each app: id, name, icon.
  Q_INVOKABLE QVariantList openers(const QString &target) const {
    const auto apps = ServiceRegistry::instance()->appDb()->findOpeners(target);
    QVariantList list;
    list.reserve(static_cast<qsizetype>(apps.size()));

    for (const auto &app : apps) {
      list.emplace_back(QVariantMap{
          {QStringLiteral("id"), app->id()},
          {QStringLiteral("name"), app->displayName()},
          {QStringLiteral("icon"), QVariant::fromValue(ImageUrl(app->iconUrl()))},
      });
    }

    return list;
  }

  /// Starts the app with these arguments, and tells the user when it could not.
  Q_INVOKABLE bool open(const QString &appId, const QStringList &arguments = {}) const {
    const auto *appDb = ServiceRegistry::instance()->appDb();
    const auto app = appDb->findById(appId);

    if (!app || !appDb->launch(*app, arguments | std::ranges::to<std::vector>())) {
      ServiceRegistry::instance()->toastService()->failure(
          QCoreApplication::translate("OpenAppAction", "Failed to start app"));
      return false;
    }

    return true;
  }
};
