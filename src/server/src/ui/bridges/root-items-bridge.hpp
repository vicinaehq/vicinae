#pragma once
#include <QObject>
#include <QString>
#include <QVariant>
#include <QtQml/qqmlregistration.h>
#include "common/entrypoint.hpp"
#include "service-registry.hpp"
#include "services/root-item-manager/root-item-manager.hpp"
#include "ui/image/image-url.hpp"
#include "ui/qml-engine-scope.hpp"

struct RootItemInfo {
  Q_GADGET
  QML_VALUE_TYPE(rootItemInfo)
  Q_PROPERTY(QString title MEMBER title)
  Q_PROPERTY(ImageUrl icon MEMBER icon)
  Q_PROPERTY(QString alias MEMBER alias)
  Q_PROPERTY(bool aliasSpaceShortcut MEMBER aliasSpaceShortcut)

public:
  QString title;
  ImageUrl icon;
  QString alias;
  // typing the alias then a space activates the item
  bool aliasSpaceShortcut = false;
};

/**
 * Root items are addressed from QML by their serialized entrypoint id.
 */
class RootItemsBridge : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(RootItems)
  QML_SINGLETON

public:
  static RootItemsBridge *create(QQmlEngine *, QJSEngine *) {
    return QmlEngineScope::global<RootItemsBridge>();
  }

  explicit RootItemsBridge(QObject *parent) : QObject(parent) {}

  Q_INVOKABLE RootItemInfo item(const QString &id) const {
    const auto meta = manager()->itemMetadata(EntrypointId::fromSerialized(id.toStdString()));
    RootItemInfo info{.alias = QString::fromStdString(meta.alias.value_or(""))};

    if (meta.item) {
      info.title = meta.item->title();
      info.icon = ImageUrl(meta.item->iconUrl());
      info.aliasSpaceShortcut = meta.item->supportsAliasSpaceShortcut();
    }

    return info;
  }

  Q_INVOKABLE bool setAlias(const QString &id, const QString &alias) const {
    return manager()->setAlias(EntrypointId::fromSerialized(id.toStdString()), alias.toStdString());
  }

  /**
   * The search that led to an activation, `offset` activations ago. Undefined past the oldest one.
   */
  Q_INVOKABLE QVariant pastSearch(int offset) const {
    const auto entry = manager()->searchHistory().at(offset);
    return entry ? QVariant(QString::fromStdString(entry->q)) : QVariant();
  }

  Q_INVOKABLE void recordActivation(const QString &search, const QString &id) const {
    manager()->searchHistory().add(search.toStdString());
    if (!id.isEmpty()) manager()->registerVisit(EntrypointId::fromSerialized(id.toStdString()));
  }

private:
  static RootItemManager *manager() { return ServiceRegistry::instance()->rootItemManager(); }
};
