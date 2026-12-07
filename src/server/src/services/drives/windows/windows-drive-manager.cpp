#include <algorithm>
#include <array>
#include <cstddef>
#include <cstring>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <system_error>
#include <vector>

#include <QCoreApplication>
#include <QDebug>
#include <QtConcurrent/QtConcurrentRun>

#include <windows.h>
#include <initguid.h>
#include <cfgmgr32.h>
#include <dbt.h>
#include <devpkey.h>
#include <virtdisk.h>
#include <winioctl.h>

#include "services/drives/windows/windows-drive-manager.hpp"

namespace {

constexpr wchar_t WINDOW_CLASS_NAME[] = L"VicinaeDriveWatcher";

struct HandleCloser {
  void operator()(HANDLE handle) const { CloseHandle(handle); }
};

using UniqueHandle = std::unique_ptr<void, HandleCloser>;

struct DiskInfo {
  std::optional<STORAGE_DEVICE_NUMBER> number;
  STORAGE_BUS_TYPE bus = BusTypeUnknown;
  bool removableMedia = false;
  std::string vendor;
  std::string product;
};

struct NativeVolume {
  Volume volume;
  DiskInfo disk;
  bool optical = false;
  bool virtualImage = false;
};

std::string translated(const char *text) {
  return QCoreApplication::translate("WindowsDriveManager", text).toStdString();
}

std::string systemMessage(DWORD code) { return std::system_category().message(static_cast<int>(code)); }

UniqueHandle openDevice(const std::wstring &path, DWORD access) {
  HANDLE const handle = CreateFileW(path.c_str(), access, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                                    OPEN_EXISTING, 0, nullptr);

  if (handle == INVALID_HANDLE_VALUE) return {};
  return UniqueHandle{handle};
}

// volume GUID paths end with a backslash, which must be dropped to open the volume device itself
std::wstring volumeDevice(std::wstring guidPath) {
  if (guidPath.ends_with(L'\\')) guidPath.pop_back();
  return guidPath;
}

std::vector<std::wstring> splitMultiString(const std::wstring &buffer) {
  std::vector<std::wstring> result;
  std::size_t start = 0;

  result.reserve(4);
  while (start < buffer.size() && buffer[start] != L'\0') {
    const auto end = buffer.find(L'\0', start);
    result.emplace_back(buffer.substr(start, end - start));
    if (end == std::wstring::npos) break;
    start = end + 1;
  }

  return result;
}

std::string descriptorString(std::span<const std::byte> buffer, DWORD offset) {
  if (offset == 0 || offset >= buffer.size()) return {};

  const auto *begin = reinterpret_cast<const char *>(buffer.data() + offset);
  const std::string value(begin, strnlen(begin, buffer.size() - offset));

  return QString::fromStdString(value).trimmed().toStdString();
}

DiskInfo queryDisk(HANDLE handle) {
  DiskInfo info;
  DWORD bytes = 0;
  STORAGE_DEVICE_NUMBER number{};

  if (DeviceIoControl(handle, IOCTL_STORAGE_GET_DEVICE_NUMBER, nullptr, 0, &number, sizeof(number), &bytes,
                      nullptr)) {
    info.number = number;
  }

  STORAGE_PROPERTY_QUERY query{.PropertyId = StorageDeviceProperty, .QueryType = PropertyStandardQuery};
  alignas(STORAGE_DEVICE_DESCRIPTOR) std::array<std::byte, 1024> buffer{};

  if (DeviceIoControl(handle, IOCTL_STORAGE_QUERY_PROPERTY, &query, sizeof(query), buffer.data(),
                      static_cast<DWORD>(buffer.size()), &bytes, nullptr)) {
    const auto *descriptor = reinterpret_cast<const STORAGE_DEVICE_DESCRIPTOR *>(buffer.data());
    info.bus = descriptor->BusType;
    info.removableMedia = descriptor->RemovableMedia;
    info.vendor = descriptorString(buffer, descriptor->VendorIdOffset);
    info.product = descriptorString(buffer, descriptor->ProductIdOffset);
  }

  return info;
}

std::vector<std::wstring> volumeGuids() {
  std::vector<std::wstring> guids;
  std::array<wchar_t, MAX_PATH> name{};
  HANDLE const find = FindFirstVolumeW(name.data(), static_cast<DWORD>(name.size()));

  if (find == INVALID_HANDLE_VALUE) return guids;

  guids.reserve(16);
  do {
    guids.emplace_back(name.data());
  } while (FindNextVolumeW(find, name.data(), static_cast<DWORD>(name.size())));
  FindVolumeClose(find);

  return guids;
}

std::vector<std::wstring> mountPaths(const std::wstring &guid) {
  DWORD length = MAX_PATH;
  std::wstring buffer(length, L'\0');

  if (!GetVolumePathNamesForVolumeNameW(guid.c_str(), buffer.data(), length, &length)) {
    if (GetLastError() != ERROR_MORE_DATA) return {};
    buffer.assign(length, L'\0');
    if (!GetVolumePathNamesForVolumeNameW(guid.c_str(), buffer.data(), length, &length)) return {};
  }

  return splitMultiString(buffer);
}

bool isElevated() {
  HANDLE token = nullptr;

  if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return false;

  const UniqueHandle owned{token};
  TOKEN_ELEVATION elevation{};
  DWORD size = 0;

  return GetTokenInformation(token, TokenElevation, &elevation, sizeof(elevation), &size) &&
         elevation.TokenIsElevated;
}

std::optional<DWORD> systemDiskNumber() {
  std::array<wchar_t, MAX_PATH> windows{};
  std::array<wchar_t, MAX_PATH> root{};
  std::array<wchar_t, MAX_PATH> guid{};

  if (!GetSystemWindowsDirectoryW(windows.data(), MAX_PATH) ||
      !GetVolumePathNameW(windows.data(), root.data(), MAX_PATH) ||
      !GetVolumeNameForVolumeMountPointW(root.data(), guid.data(), MAX_PATH)) {
    return std::nullopt;
  }

  const auto handle = openDevice(volumeDevice(guid.data()), 0);

  if (!handle) return std::nullopt;
  if (const auto number = queryDisk(handle.get()).number) return number->DeviceNumber;
  return std::nullopt;
}

QString physicalDrivePath(DWORD number) { return QStringLiteral("\\\\.\\PhysicalDrive%1").arg(number); }

DriveConnection connectionOf(const DiskInfo &disk, bool optical, bool system) {
  if (disk.bus == BusTypeFileBackedVirtual) return DriveConnection::DiskImage;
  if (optical) return DriveConnection::Optical;
  if (disk.bus == BusTypeUsb) return DriveConnection::Usb;
  if (disk.bus == BusTypeSd || disk.bus == BusTypeMmc) return DriveConnection::Card;
  if (system || !disk.removableMedia) return DriveConnection::Internal;
  return DriveConnection::Unknown;
}

std::optional<NativeVolume> describe(const std::wstring &guid, std::optional<DWORD> systemDisk,
                                     bool elevated) {
  const auto paths = mountPaths(guid);

  if (paths.empty()) return std::nullopt;

  const auto &root = paths.front();
  const auto type = GetDriveTypeW(root.c_str());

  if (type != DRIVE_FIXED && type != DRIVE_REMOVABLE && type != DRIVE_CDROM) return std::nullopt;

  std::array<wchar_t, MAX_PATH + 1> label{};
  std::array<wchar_t, MAX_PATH + 1> filesystem{};
  DWORD flags = 0;

  // fails for drives without media, such as an empty optical drive
  if (!GetVolumeInformationW(root.c_str(), label.data(), static_cast<DWORD>(label.size()), nullptr, nullptr,
                             &flags, filesystem.data(), static_cast<DWORD>(filesystem.size()))) {
    return std::nullopt;
  }

  NativeVolume result;
  const auto handle = openDevice(volumeDevice(guid), 0);

  if (handle) result.disk = queryDisk(handle.get());
  result.optical = type == DRIVE_CDROM;
  result.virtualImage = result.disk.bus == BusTypeFileBackedVirtual;

  const auto &disk = result.disk;
  const bool system =
      !result.optical && disk.number && systemDisk && disk.number->DeviceNumber == *systemDisk;
  const bool externalBus =
      disk.bus == BusTypeUsb || disk.bus == BusTypeSd || disk.bus == BusTypeMmc || disk.bus == BusType1394;
  // anyone can detach a mounted ISO, but detaching a VHD/VHDX requires administrator rights
  const bool imageDetachable = result.optical || elevated;
  auto &volume = result.volume;

  volume.id = QString::fromStdWString(guid);
  volume.label = QString::fromWCharArray(label.data());
  volume.mountPoint = root;
  volume.filesystem = QString::fromWCharArray(filesystem.data());
  volume.connection = connectionOf(disk, result.optical, system);
  volume.ejectable = !system && (result.virtualImage ? imageDetachable
                                                     : result.optical || externalBus || disk.removableMedia);
  volume.readOnly = (flags & FILE_READ_ONLY_VOLUME) != 0;
  volume.driveModel = QString::fromStdString(disk.vendor + ' ' + disk.product).trimmed();

  if (disk.number) {
    volume.driveId = QStringLiteral("%1:%2").arg(disk.number->DeviceType).arg(disk.number->DeviceNumber);
    volume.device = result.optical ? QStringLiteral("\\\\.\\CdRom%1").arg(disk.number->DeviceNumber)
                                   : physicalDrivePath(disk.number->DeviceNumber);
  } else {
    volume.driveId = volume.id;
    volume.device = volume.id;
  }

  return result;
}

std::vector<std::wstring> diskInterfaces() {
  GUID diskClass = GUID_DEVINTERFACE_DISK;
  ULONG size = 0;

  if (CM_Get_Device_Interface_List_SizeW(&size, &diskClass, nullptr, CM_GET_DEVICE_INTERFACE_LIST_PRESENT) !=
      CR_SUCCESS) {
    return {};
  }

  std::wstring list(size, L'\0');

  if (CM_Get_Device_Interface_ListW(&diskClass, nullptr, list.data(), size,
                                    CM_GET_DEVICE_INTERFACE_LIST_PRESENT) != CR_SUCCESS) {
    return {};
  }

  return splitMultiString(list);
}

// an ejectable disk, listed so that it can be ejected when none of its volumes is mounted
std::optional<Volume> driveEntry(const std::wstring &path, std::optional<DWORD> systemDisk) {
  const auto handle = openDevice(path, 0);

  if (!handle) return std::nullopt;

  const auto disk = queryDisk(handle.get());
  const bool externalBus =
      disk.bus == BusTypeUsb || disk.bus == BusTypeSd || disk.bus == BusTypeMmc || disk.bus == BusType1394;
  GET_LENGTH_INFORMATION length{};
  DWORD bytes = 0;

  if (!disk.number || (systemDisk && disk.number->DeviceNumber == *systemDisk)) return std::nullopt;
  if (!externalBus && !disk.removableMedia) return std::nullopt;
  // fails when there is no media, such as a card reader without a card
  if (!DeviceIoControl(handle.get(), IOCTL_DISK_GET_LENGTH_INFO, nullptr, 0, &length, sizeof(length), &bytes,
                       nullptr)) {
    return std::nullopt;
  }

  return Volume{
      .id = physicalDrivePath(disk.number->DeviceNumber),
      .driveId = QStringLiteral("%1:%2").arg(disk.number->DeviceType).arg(disk.number->DeviceNumber),
      .device = physicalDrivePath(disk.number->DeviceNumber),
      .driveModel = QString::fromStdString(disk.vendor + ' ' + disk.product).trimmed(),
      .connection = connectionOf(disk, false, false),
      .ejectable = true,
      .bytesTotal = static_cast<std::uint64_t>(length.Length.QuadPart),
  };
}

std::optional<DEVINST> diskDevice(DWORD number) {
  for (const auto &path : diskInterfaces()) {
    const auto handle = openDevice(path, 0);

    if (!handle) continue;

    const auto disk = queryDisk(handle.get());

    if (!disk.number || disk.number->DeviceNumber != number) continue;

    std::array<wchar_t, MAX_DEVICE_ID_LEN> instanceId{};
    DEVPROPTYPE type = 0;
    ULONG bytes = sizeof(instanceId);
    DEVINST device = 0;

    if (CM_Get_Device_Interface_PropertyW(path.c_str(), &DEVPKEY_Device_InstanceId, &type,
                                          reinterpret_cast<PBYTE>(instanceId.data()), &bytes,
                                          0) == CR_SUCCESS &&
        CM_Locate_DevNodeW(&device, instanceId.data(), CM_LOCATE_DEVNODE_NORMAL) == CR_SUCCESS) {
      return device;
    }
  }

  return std::nullopt;
}

bool isRemovable(DEVINST device) {
  ULONG capabilities = 0;
  ULONG size = sizeof(capabilities);

  return CM_Get_DevNode_Registry_PropertyW(device, CM_DRP_CAPABILITIES, nullptr, &capabilities, &size, 0) ==
             CR_SUCCESS &&
         (capabilities & CM_DEVCAP_REMOVABLE) != 0;
}

// the device that "Safely Remove Hardware" would eject: the disk or its closest removable ancestor
DEVINST ejectableDevice(DEVINST disk) {
  DEVINST device = disk;

  while (!isRemovable(device)) {
    DEVINST parent = 0;
    if (CM_Get_Parent(&parent, device, 0) != CR_SUCCESS) return disk;
    device = parent;
  }

  return device;
}

EjectResult ejectDisk(DWORD number) {
  const auto disk = diskDevice(number);

  if (!disk)
    return std::unexpected(
        translated(QT_TRANSLATE_NOOP("WindowsDriveManager", "The drive is no longer available")));

  PNP_VETO_TYPE veto = PNP_VetoTypeUnknown;
  std::array<wchar_t, MAX_PATH> vetoName{};
  const auto result = CM_Request_Device_EjectW(ejectableDevice(*disk), &veto, vetoName.data(),
                                               static_cast<ULONG>(vetoName.size()), 0);

  if (result == CR_SUCCESS && veto == PNP_VetoTypeUnknown) return {};
  if (veto == PNP_VetoOutstandingOpen || veto == PNP_VetoDevice || veto == PNP_VetoDriver) {
    return std::unexpected(translated(QT_TRANSLATE_NOOP("WindowsDriveManager", "The drive is in use")));
  }

  return std::unexpected(
      translated(QT_TRANSLATE_NOOP("WindowsDriveManager", "Windows could not eject the drive")));
}

EjectResult ejectOpticalMedia(const std::wstring &guid) {
  const auto handle = openDevice(volumeDevice(guid), GENERIC_READ);
  DWORD bytes = 0;

  if (!handle) return std::unexpected(systemMessage(GetLastError()));

  if (!DeviceIoControl(handle.get(), FSCTL_LOCK_VOLUME, nullptr, 0, nullptr, 0, &bytes, nullptr)) {
    return std::unexpected(translated(QT_TRANSLATE_NOOP("WindowsDriveManager", "The drive is in use")));
  }

  PREVENT_MEDIA_REMOVAL allow{.PreventMediaRemoval = FALSE};

  if (!DeviceIoControl(handle.get(), FSCTL_DISMOUNT_VOLUME, nullptr, 0, nullptr, 0, &bytes, nullptr) ||
      !DeviceIoControl(handle.get(), IOCTL_STORAGE_MEDIA_REMOVAL, &allow, sizeof(allow), nullptr, 0, &bytes,
                       nullptr) ||
      !DeviceIoControl(handle.get(), IOCTL_STORAGE_EJECT_MEDIA, nullptr, 0, nullptr, 0, &bytes, nullptr)) {
    return std::unexpected(systemMessage(GetLastError()));
  }

  return {};
}

std::optional<std::wstring> imageFile(const std::wstring &guid) {
  const auto handle = openDevice(volumeDevice(guid), 0);
  alignas(STORAGE_DEPENDENCY_INFO) std::array<std::byte, 4096> buffer{};
  auto *info = reinterpret_cast<STORAGE_DEPENDENCY_INFO *>(buffer.data());
  ULONG used = 0;

  if (!handle) return std::nullopt;

  info->Version = STORAGE_DEPENDENCY_INFO_VERSION_2;
  if (GetStorageDependencyInformation(handle.get(), GET_STORAGE_DEPENDENCY_FLAG_HOST_VOLUMES,
                                      static_cast<ULONG>(buffer.size()), info, &used) != ERROR_SUCCESS) {
    return std::nullopt;
  }

  const std::span entries{info->Version2Entries, info->NumberEntries};
  // the closest host holds the image file itself; farther ones only matter for nested images
  const auto direct = std::ranges::min_element(entries, {}, &STORAGE_DEPENDENCY_INFO_TYPE_2::AncestorLevel);

  if (direct == entries.end() || !direct->HostVolumeName || !direct->DependentVolumeRelativePath) {
    return std::nullopt;
  }

  const auto &entry = *direct;
  std::wstring host = entry.HostVolumeName;
  std::wstring relative = entry.DependentVolumeRelativePath;

  if (host.ends_with(L'\\')) host.pop_back();
  if (relative.starts_with(L'\\')) relative.erase(0, 1);

  return host + L'\\' + relative;
}

// Lock and dismount every volume of the image first, so that an image in use is reported as such
// instead of being pulled away from the programs using it.
EjectResult detachImage(const std::vector<std::wstring> &guids, bool optical) {
  const auto file = imageFile(guids.front());

  if (!file) {
    return std::unexpected(
        translated(QT_TRANSLATE_NOOP("WindowsDriveManager", "Windows could not eject the drive")));
  }

  std::vector<UniqueHandle> locked;
  DWORD bytes = 0;

  locked.reserve(guids.size());
  for (const auto &guid : guids) {
    auto handle = openDevice(volumeDevice(guid), optical ? GENERIC_READ : GENERIC_READ | GENERIC_WRITE);

    if (!handle) return std::unexpected(systemMessage(GetLastError()));
    if (!DeviceIoControl(handle.get(), FSCTL_LOCK_VOLUME, nullptr, 0, nullptr, 0, &bytes, nullptr)) {
      return std::unexpected(translated(QT_TRANSLATE_NOOP("WindowsDriveManager", "The drive is in use")));
    }
    if (!DeviceIoControl(handle.get(), FSCTL_DISMOUNT_VOLUME, nullptr, 0, nullptr, 0, &bytes, nullptr)) {
      return std::unexpected(systemMessage(GetLastError()));
    }
    locked.emplace_back(std::move(handle));
  }

  VIRTUAL_STORAGE_TYPE type{.DeviceId = VIRTUAL_STORAGE_TYPE_DEVICE_UNKNOWN,
                            .VendorId = VIRTUAL_STORAGE_TYPE_VENDOR_UNKNOWN};
  HANDLE disk = nullptr;

  if (const auto result = OpenVirtualDisk(&type, file->c_str(), VIRTUAL_DISK_ACCESS_DETACH,
                                          OPEN_VIRTUAL_DISK_FLAG_NONE, nullptr, &disk);
      result != ERROR_SUCCESS) {
    return std::unexpected(systemMessage(result));
  }

  const UniqueHandle owned{disk};

  if (const auto result = DetachVirtualDisk(disk, DETACH_VIRTUAL_DISK_FLAG_NONE, 0);
      result != ERROR_SUCCESS) {
    return std::unexpected(systemMessage(result));
  }

  return {};
}

LRESULT CALLBACK windowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
  if (message == WM_NCCREATE) {
    const auto *create = reinterpret_cast<const CREATESTRUCTW *>(lParam);
    SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(create->lpCreateParams));
  }

  if (message == WM_DEVICECHANGE && (wParam == DBT_DEVICEARRIVAL || wParam == DBT_DEVICEREMOVECOMPLETE)) {
    const auto *header = reinterpret_cast<const DEV_BROADCAST_HDR *>(lParam);
    auto *manager = reinterpret_cast<WindowsDriveManager *>(GetWindowLongPtrW(window, GWLP_USERDATA));

    if (manager && header && header->dbch_devicetype == DBT_DEVTYP_VOLUME) {
      QMetaObject::invokeMethod(manager, [manager] { emit manager->volumesChanged(); }, Qt::QueuedConnection);
    }
    return TRUE;
  }

  return DefWindowProcW(window, message, wParam, lParam);
}

} // namespace

WindowsDriveManager::WindowsDriveManager() {
  HINSTANCE const instance = GetModuleHandleW(nullptr);
  const WNDCLASSEXW windowClass{
      .cbSize = sizeof(WNDCLASSEXW),
      .lpfnWndProc = windowProc,
      .hInstance = instance,
      .lpszClassName = WINDOW_CLASS_NAME,
  };

  if (!RegisterClassExW(&windowClass) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
    qWarning() << "failed to register drive watcher window class:" << GetLastError();
    return;
  }

  m_window = CreateWindowExW(0, WINDOW_CLASS_NAME, L"", 0, 0, 0, 0, 0, nullptr, nullptr, instance, this);
  if (!m_window) qWarning() << "failed to create drive watcher window:" << GetLastError();
}

WindowsDriveManager::~WindowsDriveManager() {
  if (m_window) DestroyWindow(static_cast<HWND>(m_window));
}

std::vector<Volume> WindowsDriveManager::listVolumes() const {
  const auto systemDisk = systemDiskNumber();
  const bool elevated = isElevated();
  const auto guids = volumeGuids();
  std::vector<Volume> volumes;

  const auto disks = diskInterfaces();

  volumes.reserve(guids.size() + disks.size());
  for (const auto &guid : guids) {
    if (auto described = describe(guid, systemDisk, elevated)) {
      volumes.emplace_back(std::move(described->volume));
    }
  }
  for (const auto &disk : disks) {
    if (auto entry = driveEntry(disk, systemDisk)) volumes.emplace_back(std::move(*entry));
  }

  return volumes;
}

QFuture<EjectResult> WindowsDriveManager::eject(const QString &volumeId) {
  return QtConcurrent::run([guid = volumeId.toStdWString()]() -> EjectResult {
    const auto systemDisk = systemDiskNumber();

    for (const auto &disk : diskInterfaces()) {
      const auto handle = openDevice(disk, 0);
      const auto number = handle ? queryDisk(handle.get()).number : std::nullopt;

      if (number && physicalDrivePath(number->DeviceNumber).toStdWString() == guid) {
        return ejectDisk(number->DeviceNumber);
      }
    }

    const bool elevated = isElevated();
    const auto described = describe(guid, systemDisk, elevated);

    if (!described) {
      return std::unexpected(
          translated(QT_TRANSLATE_NOOP("WindowsDriveManager", "The drive is no longer available")));
    }
    if (!described->volume.ejectable) {
      return std::unexpected(
          translated(QT_TRANSLATE_NOOP("WindowsDriveManager", "This drive cannot be ejected")));
    }

    if (described->virtualImage) {
      std::vector<std::wstring> imageVolumes;

      for (const auto &other : volumeGuids()) {
        const auto volume = describe(other, systemDisk, elevated);
        if (volume && volume->volume.driveId == described->volume.driveId) imageVolumes.emplace_back(other);
      }

      return detachImage(imageVolumes, described->optical);
    }
    if (described->optical) return ejectOpticalMedia(guid);
    if (!described->disk.number) {
      return std::unexpected(
          translated(QT_TRANSLATE_NOOP("WindowsDriveManager", "Windows could not eject the drive")));
    }

    return ejectDisk(described->disk.number->DeviceNumber);
  });
}
