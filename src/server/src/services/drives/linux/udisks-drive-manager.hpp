#pragma once
#include <map>
#include <memory>
#include <QPromise>
#include <QDBusObjectPath>
#include <QTimer>
#include <QVariantMap>
#include "services/drives/abstract-drive-manager.hpp"

class QDBusServiceWatcher;

class UDisksDriveManager : public AbstractDriveManager {
  Q_OBJECT

public:
  using Interfaces = QMap<QString, QVariantMap>;
  using ManagedObjects = QMap<QDBusObjectPath, Interfaces>;

  UDisksDriveManager();

  QString id() const override { return "udisks"; }
  QFuture<EjectResult> eject(const QString &volumeId) override;

protected:
  std::vector<Volume> listVolumes() const override;

private slots:
  void scheduleRefresh();

private:
  struct Step {
    QString path;
    QString interface;
    QString method;
  };

  struct EjectJob {
    QPromise<EjectResult> promise;
    std::vector<Step> steps;
    std::size_t next = 0;
  };

  void refresh();
  const Interfaces *object(const QString &path) const;
  QString driveKey(const QString &path) const;
  bool isUserLoop(const QString &key) const;
  std::optional<Volume> toVolume(const QString &path, const Interfaces &interfaces) const;
  std::optional<Volume> toDriveEntry(const QString &path, const QVariantMap &block) const;
  std::vector<Step> ejectSteps(const QString &volumeId) const;
  void runEjectStep(const std::shared_ptr<EjectJob> &job);

  std::map<QString, Interfaces> m_objects;
  QTimer m_refreshTimer;
  QDBusServiceWatcher *m_watcher = nullptr;
};
