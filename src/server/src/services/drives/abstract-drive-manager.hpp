#pragma once
#include <cstdint>
#include <expected>
#include <filesystem>
#include <string>
#include <vector>
#include <QFuture>
#include <QObject>
#include <QString>

enum class DriveConnection : std::uint8_t { Unknown, Internal, Usb, Card, Optical, DiskImage };

struct Volume {
  /// Backend specific handle, stable for as long as the volume stays mounted.
  QString id;
  /// Volumes sharing a drive id live on the same drive and are ejected together.
  QString driveId;
  QString label;
  std::filesystem::path mountPoint;
  QString filesystem;
  QString device;
  QString driveModel;
  DriveConnection connection = DriveConnection::Unknown;
  bool ejectable = false;
  bool readOnly = false;
  std::uint64_t bytesTotal = 0;
  std::uint64_t bytesFree = 0;
};

using EjectResult = std::expected<void, std::string>;

struct EjectAllResult {
  std::vector<Volume> ejected;
  std::vector<std::pair<Volume, std::string>> failed;
};

/**
 * One ejectable volume per drive: ejecting it ejects the whole drive.
 */
std::vector<Volume> ejectTargets(std::vector<Volume> volumes);

class AbstractDriveManager : public QObject {
  Q_OBJECT

signals:
  /**
   * A volume appeared, went away or changed. Emitted on the main thread from native change
   * notifications.
   */
  void volumesChanged() const;

public:
  virtual ~AbstractDriveManager() = default;
  virtual QString id() const = 0;

  /**
   * Mounted local volumes the platform's file manager would show, sorted by mount point, with
   * their space usage filled in.
   */
  std::vector<Volume> volumes() const;

  /**
   * Unmount every volume of the drive holding `volumeId`, then power the drive off or detach the
   * disk image. Never blocks; the result is delivered on the main thread.
   */
  virtual QFuture<EjectResult> eject(const QString &volumeId) = 0;

  QFuture<EjectAllResult> ejectAll();

protected:
  virtual std::vector<Volume> listVolumes() const = 0;
};
