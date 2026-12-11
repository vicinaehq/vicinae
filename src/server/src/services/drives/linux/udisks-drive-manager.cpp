#include <limits>
#include <memory>
#include <QCoreApplication>
#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusMetaType>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusServiceWatcher>
#include <QPromise>
#include "services/drives/linux/udisks-drive-manager.hpp"

namespace {

constexpr auto SERVICE = "org.freedesktop.UDisks2";
constexpr auto ROOT_PATH = "/org/freedesktop/UDisks2";
constexpr auto DRIVES_PATH = "/org/freedesktop/UDisks2/drives/";
constexpr auto BLOCK = "org.freedesktop.UDisks2.Block";
constexpr auto FILESYSTEM = "org.freedesktop.UDisks2.Filesystem";
constexpr auto PARTITION = "org.freedesktop.UDisks2.Partition";
constexpr auto LOOP = "org.freedesktop.UDisks2.Loop";
constexpr auto ENCRYPTED = "org.freedesktop.UDisks2.Encrypted";
constexpr auto DRIVE = "org.freedesktop.UDisks2.Drive";
constexpr auto OBJECT_MANAGER = "org.freedesktop.DBus.ObjectManager";
constexpr auto PROPERTIES = "org.freedesktop.DBus.Properties";
constexpr auto NO_PATH = "/";
constexpr int REFRESH_DELAY_MS = 50;
// unmounting flushes pending writes and may wait for a polkit prompt: never time out on our side
constexpr int NO_TIMEOUT = std::numeric_limits<int>::max();

QString objectPath(const QVariant &value) { return qdbus_cast<QDBusObjectPath>(value).path(); }

QString bytesToString(const QByteArray &bytes) {
  return QString::fromUtf8(bytes.endsWith('\0') ? bytes.chopped(1) : bytes);
}

QStringList mountPoints(const QVariantMap &filesystem) {
  QStringList result;
  for (const auto &point : qdbus_cast<QByteArrayList>(filesystem.value("MountPoints"))) {
    result.append(bytesToString(point));
  }
  return result;
}

QString blockDevice(const QVariantMap &block) {
  const auto preferred = bytesToString(qdbus_cast<QByteArray>(block.value("PreferredDevice")));
  return preferred.isEmpty() ? bytesToString(qdbus_cast<QByteArray>(block.value("Device"))) : preferred;
}

QString driveModel(const QVariantMap &drive) {
  return QStringList{drive.value("Vendor").toString(), drive.value("Model").toString()}.join(' ').trimmed();
}

DriveConnection driveConnection(const QVariantMap &drive, bool system) {
  if (drive.value("Optical").toBool()) return DriveConnection::Optical;

  const auto bus = drive.value("ConnectionBus").toString();

  if (bus == "usb") return DriveConnection::Usb;
  if (bus == "sdio") return DriveConnection::Card;
  if (system) return DriveConnection::Internal;
  return DriveConnection::Unknown;
}

} // namespace

UDisksDriveManager::UDisksDriveManager() {
  qDBusRegisterMetaType<Interfaces>();
  qDBusRegisterMetaType<ManagedObjects>();

  auto bus = QDBusConnection::systemBus();

  m_refreshTimer.setSingleShot(true);
  m_refreshTimer.setInterval(REFRESH_DELAY_MS);
  connect(&m_refreshTimer, &QTimer::timeout, this, &UDisksDriveManager::refresh);

  bus.connect(SERVICE, ROOT_PATH, OBJECT_MANAGER, "InterfacesAdded", this, SLOT(scheduleRefresh()));
  bus.connect(SERVICE, ROOT_PATH, OBJECT_MANAGER, "InterfacesRemoved", this, SLOT(scheduleRefresh()));
  bus.connect(SERVICE, {}, PROPERTIES, "PropertiesChanged", this, SLOT(scheduleRefresh()));

  m_watcher = new QDBusServiceWatcher(SERVICE, bus, QDBusServiceWatcher::WatchForOwnerChange, this);
  connect(m_watcher, &QDBusServiceWatcher::serviceOwnerChanged, this, &UDisksDriveManager::scheduleRefresh);

  refresh();
}

void UDisksDriveManager::scheduleRefresh() { m_refreshTimer.start(); }

void UDisksDriveManager::refresh() {
  const auto message =
      QDBusMessage::createMethodCall(SERVICE, ROOT_PATH, OBJECT_MANAGER, "GetManagedObjects");
  auto const *watcher = new QDBusPendingCallWatcher(QDBusConnection::systemBus().asyncCall(message), this);

  connect(watcher, &QDBusPendingCallWatcher::finished, this, [this](QDBusPendingCallWatcher *call) {
    call->deleteLater();

    const QDBusPendingReply<ManagedObjects> reply = *call;

    m_objects.clear();
    if (reply.isError()) {
      qWarning() << "UDisks2 is not available:" << reply.error().message();
    } else {
      const auto objects = reply.value();
      for (const auto &[path, interfaces] : objects.asKeyValueRange()) {
        m_objects.emplace(path.path(), interfaces);
      }
    }

    emit volumesChanged();
  });
}

const UDisksDriveManager::Interfaces *UDisksDriveManager::object(const QString &path) const {
  const auto it = m_objects.find(path);
  return it == m_objects.end() ? nullptr : &it->second;
}

QString UDisksDriveManager::driveKey(const QString &path) const {
  const auto *obj = object(path);

  if (!obj || obj->contains(DRIVE)) return path;

  const auto block = obj->value(BLOCK);

  if (const auto backing = objectPath(block.value("CryptoBackingDevice")); backing != NO_PATH) {
    return driveKey(backing);
  }
  if (obj->contains(PARTITION)) return driveKey(objectPath(obj->value(PARTITION).value("Table")));
  if (obj->contains(LOOP)) return path;
  if (const auto drive = objectPath(block.value("Drive")); drive != NO_PATH) return drive;

  return path;
}

bool UDisksDriveManager::isUserLoop(const QString &key) const {
  const auto *obj = object(key);

  return obj && obj->contains(LOOP) && obj->value(LOOP).value("SetupByUID").toUInt() != 0;
}

std::optional<Volume> UDisksDriveManager::toVolume(const QString &path, const Interfaces &interfaces) const {
  const auto block = interfaces.value(BLOCK);
  const auto points = mountPoints(interfaces.value(FILESYSTEM));

  if (points.isEmpty() || block.value("HintIgnore").toBool()) return std::nullopt;

  const auto key = driveKey(path);
  const auto *keyObject = object(key);
  const bool loop = keyObject && keyObject->contains(LOOP);

  // loop devices set up by root are system mounts, such as snaps
  if (loop && !isUserLoop(key)) return std::nullopt;

  const bool system = block.value("HintSystem").toBool();

  Volume volume{
      .id = path,
      .driveId = key,
      .label = block.value("IdLabel").toString(),
      .mountPoint = points.front().toStdU16String(),
      .filesystem = block.value("IdType").toString(),
      .device = blockDevice(block),
      .connection = system ? DriveConnection::Internal : DriveConnection::Unknown,
      .readOnly = block.value("ReadOnly").toBool(),
  };

  if (loop) {
    volume.connection = DriveConnection::DiskImage;
    volume.ejectable = true;
  } else if (keyObject && keyObject->contains(DRIVE)) {
    const auto drive = keyObject->value(DRIVE);

    volume.connection = driveConnection(drive, system);
    volume.driveModel = driveModel(drive);
    volume.ejectable = !system && (drive.value("CanPowerOff").toBool() || drive.value("Ejectable").toBool());
  }

  return volume;
}

std::optional<Volume> UDisksDriveManager::toDriveEntry(const QString &path, const QVariantMap &block) const {
  const auto key = driveKey(path);
  const auto *keyObject = object(key);

  if (!keyObject || block.value("HintIgnore").toBool()) return std::nullopt;

  Volume entry{
      .id = key,
      .driveId = key,
      .label = block.value("IdLabel").toString(),
      .filesystem = block.value("IdType").toString(),
      .device = blockDevice(block),
      .ejectable = true,
      .readOnly = block.value("ReadOnly").toBool(),
      .bytesTotal = block.value("Size").toULongLong(),
  };

  if (keyObject->contains(LOOP)) {
    if (!isUserLoop(key)) return std::nullopt;
    entry.connection = DriveConnection::DiskImage;
    return entry;
  }

  // loop devices are always hinted as system, so this only applies to real drives
  if (block.value("HintSystem").toBool()) return std::nullopt;

  const auto drive = keyObject->value(DRIVE);

  if (!drive.value("MediaAvailable").toBool()) return std::nullopt;
  if (!drive.value("CanPowerOff").toBool() && !drive.value("Ejectable").toBool()) return std::nullopt;

  entry.connection = driveConnection(drive, false);
  entry.driveModel = driveModel(drive);

  return entry;
}

std::vector<Volume> UDisksDriveManager::listVolumes() const {
  std::vector<Volume> volumes;

  volumes.reserve(m_objects.size());
  for (const auto &[path, interfaces] : m_objects) {
    if (interfaces.contains(FILESYSTEM)) {
      if (auto volume = toVolume(path, interfaces)) volumes.emplace_back(std::move(*volume));
    }

    // the whole device of each drive or loop device, used when none of its volumes is mounted
    const auto block = interfaces.value(BLOCK);
    const bool whole = interfaces.contains(BLOCK) && !interfaces.contains(PARTITION) &&
                       objectPath(block.value("CryptoBackingDevice")) == NO_PATH;

    if (whole && (interfaces.contains(LOOP) || objectPath(block.value("Drive")) != NO_PATH)) {
      if (auto entry = toDriveEntry(path, block)) volumes.emplace_back(std::move(*entry));
    }
  }

  return volumes;
}

std::vector<UDisksDriveManager::Step> UDisksDriveManager::ejectSteps(const QString &volumeId) const {
  const auto key = driveKey(volumeId);
  std::vector<Step> unmounts;
  std::vector<Step> locks;

  for (const auto &[path, interfaces] : m_objects) {
    if (!interfaces.contains(BLOCK) || driveKey(path) != key) continue;

    if (interfaces.contains(FILESYSTEM) && !mountPoints(interfaces.value(FILESYSTEM)).isEmpty()) {
      unmounts.push_back({path, FILESYSTEM, "Unmount"});
    }
    if (interfaces.contains(ENCRYPTED) &&
        objectPath(interfaces.value(ENCRYPTED).value("CleartextDevice")) != NO_PATH) {
      locks.push_back({path, ENCRYPTED, "Lock"});
    }
  }

  auto steps = std::move(unmounts);

  steps.reserve(steps.size() + locks.size() + 1);
  steps.insert(steps.end(), locks.begin(), locks.end());

  const auto *keyObject = object(key);

  if (!keyObject) return steps;

  if (keyObject->contains(LOOP)) {
    steps.push_back({key, LOOP, "Delete"});
  } else if (const auto drive = keyObject->value(DRIVE); drive.value("CanPowerOff").toBool()) {
    steps.push_back({key, DRIVE, "PowerOff"});
  } else if (drive.value("Ejectable").toBool()) {
    steps.push_back({key, DRIVE, "Eject"});
  }

  return steps;
}

QFuture<EjectResult> UDisksDriveManager::eject(const QString &volumeId) {
  auto const job = std::make_shared<EjectJob>();
  auto future = job->promise.future();

  job->promise.start();

  if (!object(volumeId)) {
    job->promise.addResult(std::unexpected(
        QCoreApplication::translate("UDisksDriveManager", "The drive is no longer available").toStdString()));
    job->promise.finish();
    return future;
  }

  job->steps = ejectSteps(volumeId);
  runEjectStep(job);

  return future;
}

void UDisksDriveManager::runEjectStep(const std::shared_ptr<EjectJob> &job) {
  if (job->next == job->steps.size()) {
    job->promise.addResult(EjectResult{});
    job->promise.finish();
    return;
  }

  const auto &step = job->steps.at(job->next++);
  auto message = QDBusMessage::createMethodCall(SERVICE, step.path, step.interface, step.method);

  message << QVariantMap{};

  auto const *watcher =
      new QDBusPendingCallWatcher(QDBusConnection::systemBus().asyncCall(message, NO_TIMEOUT), this);

  connect(watcher, &QDBusPendingCallWatcher::finished, this,
          [this, job, deleteLoop = step.interface == LOOP](QDBusPendingCallWatcher *call) {
            call->deleteLater();

            const auto error = call->error();
            // an auto-clearing loop device goes away by itself once its filesystems are unmounted
            const bool alreadyGone = deleteLoop && (error.type() == QDBusError::UnknownObject ||
                                                    error.type() == QDBusError::UnknownMethod);

            if (call->isError() && !alreadyGone) {
              job->promise.addResult(std::unexpected(error.message().toStdString()));
              job->promise.finish();
              return;
            }

            runEjectStep(job);
          });
}
