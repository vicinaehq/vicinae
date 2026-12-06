#pragma once
#include <QObject>
#include <QString>
#include <QtQml/qqmlregistration.h>
#include "service-registry.hpp"
#include "services/toast/toast-service.hpp"
#include "ui/qml-engine-scope.hpp"

class ToastBridge : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(Toast)
  QML_SINGLETON

public:
  static ToastBridge *create(QQmlEngine *, QJSEngine *) { return QmlEngineScope::global<ToastBridge>(); }

  explicit ToastBridge(QObject *parent) : QObject(parent) {}

  Q_INVOKABLE void success(const QString &title, const QString &message = {}) const {
    ServiceRegistry::instance()->toastService()->success(title, message);
  }

  Q_INVOKABLE void failure(const QString &title, const QString &message = {}) const {
    ServiceRegistry::instance()->toastService()->failure(title, message);
  }
};
