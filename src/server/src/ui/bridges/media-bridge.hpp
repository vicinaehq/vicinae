#pragma once
#include <QObject>
#include <QVariantList>
#include <QtQml/qqmlregistration.h>
#include "service-registry.hpp"
#include "services/app-service/app-service.hpp"
#include "services/builtin-icon/builtin-icon.hpp"
#include "services/media-control/media-control-service.hpp"
#include "ui/image/image-url.hpp"
#include "ui/qml-engine-scope.hpp"

class MediaBridge : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(Media)
  QML_SINGLETON
  /// Each player: id, title, artist, identity, icon, playing, paused, canGoNext, canGoPrevious.
  Q_PROPERTY(QVariantList players READ players NOTIFY playersChanged)

signals:
  void playersChanged();

public:
  static MediaBridge *create(QQmlEngine *, QJSEngine *) { return QmlEngineScope::global<MediaBridge>(); }

  explicit MediaBridge(QObject *parent) : QObject(parent) {
    connect(provider(), &AbstractMediaControl::playersChanged, this, &MediaBridge::playersChanged);
  }

  QVariantList players() const {
    const auto *appDb = ServiceRegistry::instance()->appDb();
    const auto players = provider()->players();
    QVariantList list;
    list.reserve(static_cast<qsizetype>(players.size()));

    for (const auto &player : players) {
      const auto app = player.appId.isEmpty() ? nullptr : appDb->find(player.appId);
      list.emplace_back(QVariantMap{
          {QStringLiteral("id"), player.id},
          {QStringLiteral("title"), player.title},
          {QStringLiteral("artist"), player.artist},
          {QStringLiteral("identity"), app ? app->displayName() : player.identity},
          {QStringLiteral("icon"),
           QVariant::fromValue(ImageUrl(app ? app->iconUrl() : ImageURL::builtin(BuiltinIcon::Music)))},
          {QStringLiteral("playing"), player.status == PlaybackStatus::Playing},
          {QStringLiteral("paused"), player.status == PlaybackStatus::Paused},
          {QStringLiteral("canGoNext"), player.canGoNext},
          {QStringLiteral("canGoPrevious"), player.canGoPrevious},
      });
    }

    return list;
  }

  Q_INVOKABLE void playPause(const QString &id) const { provider()->playPause(id); }
  Q_INVOKABLE void next(const QString &id) const { provider()->next(id); }
  Q_INVOKABLE void previous(const QString &id) const { provider()->previous(id); }

private:
  static AbstractMediaControl *provider() { return ServiceRegistry::instance()->mediaControl()->provider(); }
};
