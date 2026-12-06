#pragma once
#include <QObject>
#include <QtQml/qqmlregistration.h>
#include "common/entrypoint.hpp"
#include "service-registry.hpp"
#include "services/clipboard/clipboard-service.hpp"
#include "services/root-item-manager/root-item-manager.hpp"
#include "ui/qml-engine-scope.hpp"

class ClipboardBridge : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(Clipboard)
  QML_SINGLETON
  Q_PROPERTY(bool canMonitor READ canMonitor CONSTANT)
  Q_PROPERTY(bool monitoring READ monitoring WRITE setMonitoring NOTIFY monitoringChanged)

signals:
  void monitoringChanged();

public:
  static ClipboardBridge *create(QQmlEngine *, QJSEngine *) {
    return QmlEngineScope::global<ClipboardBridge>();
  }

  explicit ClipboardBridge(QObject *parent) : QObject(parent) {
    connect(clipman(), &ClipboardService::monitoringChanged, this, &ClipboardBridge::monitoringChanged);
  }

  bool canMonitor() const { return clipman()->supportsMonitoring(); }
  bool monitoring() const { return clipman()->monitoring(); }

  // monitoring is a preference of the clipboard history command, which applies it to the service
  void setMonitoring(bool value) const {
    ServiceRegistry::instance()->rootItemManager()->setPreferenceValues(EntrypointId{"clipboard", "history"},
                                                                        {{"monitoring", value}});
  }

private:
  static ClipboardService *clipman() { return ServiceRegistry::instance()->clipman(); }
};
