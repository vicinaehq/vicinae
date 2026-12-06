#include <cerrno>
#include <cstring>
#include <memory>
#include <QCoreApplication>
#include <QPromise>
#include <Foundation/Foundation.h>
#include <IOKit/IOKitLib.h>
#include <IOKit/storage/IOBDMedia.h>
#include <IOKit/storage/IOCDMedia.h>
#include <IOKit/storage/IODVDMedia.h>
#include <IOKit/storage/IOMedia.h>
#include <IOKit/storage/IOStorageProtocolCharacteristics.h>
#include <mach/error.h>
#include "services/drives/macos/diskarbitration-drive-manager.hpp"

namespace {

constexpr int REFRESH_DELAY_MS = 50;

struct EjectJob {
  QPromise<EjectResult> promise;
  id drive;
  NSMutableArray *unmounts;
};

void diskChanged(DADiskRef, void *context) { static_cast<QTimer *>(context)->start(); }

void diskDescriptionChanged(DADiskRef, CFArrayRef, void *context) { static_cast<QTimer *>(context)->start(); }

// the drive Finder ejects: the topmost media, above partitions and synthesized APFS containers
io_registry_entry_t driveMedia(DADiskRef disk) {
  io_registry_entry_t media = DADiskCopyIOMedia(disk);
  io_registry_entry_t entry = media;
  io_registry_entry_t parent = IO_OBJECT_NULL;

  if (media == IO_OBJECT_NULL) return media;

  IOObjectRetain(entry);
  while (IORegistryEntryGetParentEntry(entry, kIOServicePlane, &parent) == KERN_SUCCESS) {
    IOObjectRelease(entry);
    entry = parent;
    if (IOObjectConformsTo(entry, kIOMediaClass)) {
      IOObjectRelease(media);
      media = entry;
      IOObjectRetain(media);
    }
  }
  IOObjectRelease(entry);

  return media;
}

id createDisk(DASessionRef session, io_registry_entry_t media) {
  return CFBridgingRelease(DADiskCreateFromIOMedia(kCFAllocatorDefault, session, media));
}

id physicalDrive(DASessionRef session, DADiskRef disk) {
  const io_registry_entry_t media = driveMedia(disk);

  if (media == IO_OBJECT_NULL) return nil;

  const id drive = createDisk(session, media);

  IOObjectRelease(media);

  return drive;
}

// the drive, then the whole disks stacked on it (APFS containers), to unmount from last to first
NSMutableArray *ejectDisks(DASessionRef session, const char *volume) {
  NSMutableArray *const disks = [NSMutableArray array];
  const id disk = CFBridgingRelease(DADiskCreateFromBSDName(kCFAllocatorDefault, session, volume));
  const io_registry_entry_t drive = disk ? driveMedia((__bridge DADiskRef)disk) : IO_OBJECT_NULL;
  io_iterator_t children = IO_OBJECT_NULL;

  if (drive == IO_OBJECT_NULL) return disks;
  if (const id driveDisk = createDisk(session, drive)) [disks addObject:driveDisk];
  if (IORegistryEntryCreateIterator(drive, kIOServicePlane, kIORegistryIterateRecursively, &children) ==
      KERN_SUCCESS) {
    while (const io_registry_entry_t entry = IOIteratorNext(children)) {
      const id whole = CFBridgingRelease(
          IORegistryEntryCreateCFProperty(entry, CFSTR(kIOMediaWholeKey), kCFAllocatorDefault, 0));

      if (IOObjectConformsTo(entry, kIOMediaClass) && [whole boolValue]) {
        if (const id container = createDisk(session, entry)) [disks addObject:container];
      }
      IOObjectRelease(entry);
    }
    IOObjectRelease(children);
  }
  IOObjectRelease(drive);

  return disks;
}

DriveConnection driveConnection(NSDictionary *drive) {
  NSString *const kind = drive[(__bridge NSString *)kDADiskDescriptionMediaKindKey];
  NSString *const protocol = drive[(__bridge NSString *)kDADiskDescriptionDeviceProtocolKey];

  if ([kind isEqualToString:@kIOCDMediaClass] || [kind isEqualToString:@kIODVDMediaClass] ||
      [kind isEqualToString:@kIOBDMediaClass]) {
    return DriveConnection::Optical;
  }
  if ([protocol isEqualToString:@kIOPropertyPhysicalInterconnectTypeUSB]) return DriveConnection::Usb;
  if ([protocol isEqualToString:@kIOPropertyPhysicalInterconnectTypeSecureDigital]) {
    return DriveConnection::Card;
  }
  if ([protocol isEqualToString:@kIOPropertyPhysicalInterconnectTypeVirtual]) {
    return DriveConnection::DiskImage;
  }
  if ([drive[(__bridge NSString *)kDADiskDescriptionDeviceInternalKey] boolValue]) {
    return DriveConnection::Internal;
  }
  return DriveConnection::Unknown;
}

std::string dissenterMessage(DADissenterRef dissenter) {
  if (NSString *const reason = (__bridge NSString *)DADissenterGetStatusString(dissenter)) {
    return reason.UTF8String;
  }

  const DAReturn status = DADissenterGetStatus(dissenter);

  switch (status) {
  case kDAReturnBusy:
  case kDAReturnExclusiveAccess:
  case unix_err(EBUSY):
    return QCoreApplication::translate("DiskArbitrationDriveManager", "The drive is in use").toStdString();
  case kDAReturnNotFound:
    return QCoreApplication::translate("DiskArbitrationDriveManager", "The drive is no longer available")
        .toStdString();
  default:
    break;
  }

  if (err_get_system(status) == err_get_system(err_kern) && err_get_sub(status) == err_get_sub(unix_err(0))) {
    return std::strerror(err_get_code(status));
  }

  return QCoreApplication::translate("DiskArbitrationDriveManager", "Error %1")
      .arg(static_cast<uint>(status), 0, 16)
      .toStdString();
}

void finish(EjectJob *job, EjectResult result) {
  const std::unique_ptr<EjectJob> owned{job};

  owned->promise.addResult(std::move(result));
  owned->promise.finish();
}

void ejected(DADiskRef, DADissenterRef dissenter, void *context) {
  finish(static_cast<EjectJob *>(context),
         dissenter ? EjectResult{std::unexpected(dissenterMessage(dissenter))} : EjectResult{});
}

void unmountNext(DADiskRef, DADissenterRef dissenter, void *context) {
  auto *job = static_cast<EjectJob *>(context);

  if (dissenter) {
    finish(job, std::unexpected(dissenterMessage(dissenter)));
    return;
  }

  const id disk = job->unmounts.lastObject;

  if (!disk) {
    DADiskEject((__bridge DADiskRef)job->drive, kDADiskEjectOptionDefault, ejected, job);
    return;
  }

  [job->unmounts removeLastObject];
  DADiskUnmount((__bridge DADiskRef)disk, kDADiskUnmountOptionWhole, unmountNext, job);
}

std::vector<Volume> mountedVolumes(DASessionRef session) {
  NSArray<NSURLResourceKey> *const keys = @[
    NSURLVolumeIsLocalKey, NSURLVolumeIsRootFileSystemKey, NSURLVolumeIsReadOnlyKey,
    NSURLVolumeLocalizedNameKey
  ];
  NSArray<NSURL *> *const urls = [NSFileManager.defaultManager
      mountedVolumeURLsIncludingResourceValuesForKeys:keys
                                              options:NSVolumeEnumerationSkipHiddenVolumes];
  std::vector<Volume> volumes;

  volumes.reserve(urls.count);
  for (NSURL *url in urls) {
    NSDictionary<NSURLResourceKey, id> *const values = [url resourceValuesForKeys:keys error:nil];

    if (![values[NSURLVolumeIsLocalKey] boolValue]) continue;

    const id disk =
        CFBridgingRelease(DADiskCreateFromVolumePath(kCFAllocatorDefault, session, (__bridge CFURLRef)url));
    const id drive = disk ? physicalDrive(session, (__bridge DADiskRef)disk) : nil;

    if (!drive) continue;

    NSDictionary *const description = CFBridgingRelease(DADiskCopyDescription((__bridge DADiskRef)disk));
    NSDictionary *const driveDescription =
        CFBridgingRelease(DADiskCopyDescription((__bridge DADiskRef)drive));
    const auto flag = [driveDescription](CFStringRef key) {
      return [driveDescription[(__bridge NSString *)key] boolValue];
    };
    const auto string = [](NSDictionary *dict, CFStringRef key) {
      return QString::fromNSString(dict[(__bridge NSString *)key]).trimmed();
    };
    const QString bsdName = QString::fromUtf8(DADiskGetBSDName((__bridge DADiskRef)disk));

    volumes.emplace_back(Volume{
        .id = bsdName,
        .driveId = QString::fromUtf8(DADiskGetBSDName((__bridge DADiskRef)drive)),
        .label = QString::fromNSString(values[NSURLVolumeLocalizedNameKey]),
        .mountPoint = url.fileSystemRepresentation,
        .filesystem = string(description, kDADiskDescriptionVolumeKindKey),
        .device = QStringLiteral("/dev/") + bsdName,
        .driveModel = QStringList{string(driveDescription, kDADiskDescriptionDeviceVendorKey),
                                  string(driveDescription, kDADiskDescriptionDeviceModelKey)}
                          .join(' ')
                          .trimmed(),
        .connection = driveConnection(driveDescription),
        .ejectable = ![values[NSURLVolumeIsRootFileSystemKey] boolValue] &&
                     (!flag(kDADiskDescriptionDeviceInternalKey) ||
                      flag(kDADiskDescriptionMediaEjectableKey) || flag(kDADiskDescriptionMediaRemovableKey)),
        .readOnly = [values[NSURLVolumeIsReadOnlyKey] boolValue],
    });
  }

  return volumes;
}

} // namespace

DiskArbitrationDriveManager::DiskArbitrationDriveManager() : m_session(DASessionCreate(kCFAllocatorDefault)) {
  m_refreshTimer.setSingleShot(true);
  m_refreshTimer.setInterval(REFRESH_DELAY_MS);
  connect(&m_refreshTimer, &QTimer::timeout, this, [this] { emit volumesChanged(); });

  DARegisterDiskAppearedCallback(m_session, nullptr, diskChanged, &m_refreshTimer);
  DARegisterDiskDisappearedCallback(m_session, nullptr, diskChanged, &m_refreshTimer);
  DARegisterDiskDescriptionChangedCallback(m_session, nullptr, kDADiskDescriptionWatchVolumePath,
                                           diskDescriptionChanged, &m_refreshTimer);
  DASessionScheduleWithRunLoop(m_session, CFRunLoopGetMain(), kCFRunLoopCommonModes);
}

DiskArbitrationDriveManager::~DiskArbitrationDriveManager() {
  DASessionUnscheduleFromRunLoop(m_session, CFRunLoopGetMain(), kCFRunLoopCommonModes);
  CFRelease(m_session);
}

std::vector<Volume> DiskArbitrationDriveManager::listVolumes() const { return mountedVolumes(m_session); }

QFuture<EjectResult> DiskArbitrationDriveManager::eject(const QString &volumeId) {
  auto job = std::make_unique<EjectJob>();
  auto future = job->promise.future();

  job->promise.start();

  job->unmounts = ejectDisks(m_session, volumeId.toUtf8().constData());
  job->drive = job->unmounts.firstObject;

  if (!job->drive) {
    finish(job.release(), std::unexpected(QCoreApplication::translate("DiskArbitrationDriveManager",
                                                                      "The drive is no longer available")
                                              .toStdString()));
    return future;
  }

  unmountNext(nullptr, nullptr, job.release());

  return future;
}
