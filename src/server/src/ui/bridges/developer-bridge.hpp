#pragma once
#include <QObject>
#include <QVariantList>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>
#include "ui/qml-engine-scope.hpp"

class DeveloperBridge : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(Developer)
  QML_SINGLETON
  /// The command templates a new extension can start from, as dropdown items.
  Q_PROPERTY(QVariantList extensionTemplates READ extensionTemplates CONSTANT)

public:
  static DeveloperBridge *create(QQmlEngine *, QJSEngine *) {
    return QmlEngineScope::global<DeveloperBridge>();
  }

  explicit DeveloperBridge(QObject *parent) : QObject(parent) {}

  QVariantList extensionTemplates() const;

  /**
   * Generates an extension from `author`, `title`, `description`, `location`, `commandTitle`,
   * `commandDescription` and `templateId`. The result holds `errors`, a message per invalid field,
   * `failed` when the files could not be written, or on success `path` and a `summary` in markdown.
   */
  Q_INVOKABLE QVariantMap createExtension(const QVariantMap &fields) const;
};
