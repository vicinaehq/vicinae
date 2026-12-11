#include <QLocale>
#include "builtins/system/manage-drives-view-host.hpp"
#include "actions/clipboard-actions.hpp"
#include "keyboard/keybind.hpp"
#include "keyboard/keyboard.hpp"
#include "navigation-controller.hpp"
#include "service-registry.hpp"
#include "services/app-service/app-service.hpp"
#include "services/builtin-icon/builtin-icon.hpp"
#include "services/drives/drive-service.hpp"
#include "services/toast/toast-service.hpp"
#include "ui/action-panel/action-panel-state.hpp"
#include "ui/action-panel/action.hpp"

namespace {

QString nativePath(const std::filesystem::path &path) { return QString::fromStdU16String(path.u16string()); }

QString connectionName(DriveConnection connection) {
  switch (connection) {
  case DriveConnection::Internal:
    return QCoreApplication::translate("ManageDrivesViewHost", "Internal");
  case DriveConnection::Usb:
    return QStringLiteral("USB");
  case DriveConnection::Card:
    return QCoreApplication::translate("ManageDrivesViewHost", "Memory card");
  case DriveConnection::Optical:
    return QCoreApplication::translate("ManageDrivesViewHost", "Optical disc");
  case DriveConnection::DiskImage:
    return QCoreApplication::translate("ManageDrivesViewHost", "Disk image");
  case DriveConnection::Unknown:
    break;
  }
  return QCoreApplication::translate("ManageDrivesViewHost", "Unknown");
}

QString dataSize(std::uint64_t bytes) { return QLocale().formattedDataSize(static_cast<qint64>(bytes)); }

void ejectVolume(const ApplicationContext *ctx, const Volume &volume) {
  auto *toast = ctx->services->toastService();
  const auto name = Drives::displayName(volume);

  toast->dynamic(QCoreApplication::translate("ManageDrivesViewHost", "Ejecting %1…").arg(name));
  ctx->services->drives()->provider()->eject(volume.id).then(toast, [toast, name](const EjectResult &result) {
    if (result) {
      toast->success(QCoreApplication::translate("ManageDrivesViewHost", "Ejected %1").arg(name));
    } else {
      toast->failure(QCoreApplication::translate("ManageDrivesViewHost", "Failed to eject"),
                     QString::fromStdString(result.error()));
    }
  });
}

} // namespace

QString Drives::displayName(const Volume &volume) {
  if (!volume.label.isEmpty()) return volume.label;
  if (volume.mountPoint) {
    if (const auto name = volume.mountPoint->filename(); !name.empty()) return nativePath(name);
    return nativePath(*volume.mountPoint);
  }
  return volume.driveModel.isEmpty() ? volume.device : volume.driveModel;
}

void ManageDrivesViewHost::onMount() {
  const auto *drives = context()->services->drives();

  setSearchPlaceholderText(tr("Search drives..."));
  m_emptyTitle = drives->available() ? tr("No drives") : tr("Drives are not supported on this platform");
  m_emptyIcon = ImageUrl{ImageURL::builtin(BuiltinIcon::HardDrive)};

  connect(drives->provider(), &AbstractDriveManager::volumesChanged, this, [this] { reload(); });
  reload();
}

void ManageDrivesViewHost::reload() { setItems(context()->services->drives()->provider()->volumes()); }

QString ManageDrivesViewHost::displaySubtitle(const ItemType &v) const {
  if (!v.mountPoint) return tr("Not mounted");

  const auto mountPoint = nativePath(*v.mountPoint);
  return mountPoint == displayTitle(v) ? QString() : mountPoint;
}

std::optional<ImageURL> ManageDrivesViewHost::displayIcon(const ItemType &v) const {
  return ImageURL::builtin(v.connection == DriveConnection::Optical ? BuiltinIcon::Cd
                                                                    : BuiltinIcon::HardDrive);
}

AccessoryList ManageDrivesViewHost::displayAccessories(const ItemType &v) const {
  if (!v.ejectable) return {};
  return {{.tooltip = tr("Ejectable"), .icon = ImageURL::builtin(BuiltinIcon::Eject)}};
}

std::unique_ptr<ActionPanelState> ManageDrivesViewHost::buildActionPanel(const ItemType &v) const {
  auto panel = std::make_unique<ListActionPanelState>();
  auto *main = panel->createSection();

  if (v.mountPoint) {
    auto *open = new StaticAction(tr("Open"), ImageURL::builtin(BuiltinIcon::Folder),
                                  [path = *v.mountPoint](ApplicationContext *ctx) {
                                    if (!ctx->services->appDb()->showInFileBrowser(path, false)) {
                                      ctx->services->toastService()->failure(tr("Failed to open folder"));
                                      return;
                                    }
                                    ctx->navigation->closeWindow();
                                  });
    main->addAction(open);
  }

  if (v.ejectable) {
    auto *eject = new StaticAction(tr("Eject"), ImageURL::builtin(BuiltinIcon::Eject),
                                   [volume = v](ApplicationContext *ctx) { ejectVolume(ctx, volume); });
    eject->setShortcut(Keyboard::Shortcut(Qt::Key_E, Qt::ControlModifier));
    main->addAction(eject);
  }

  if (v.mountPoint) {
    auto *copy =
        new CopyToClipboardAction(Clipboard::Text(nativePath(*v.mountPoint)), tr("Copy Mount Point"));
    copy->setShortcut(Keybind::CopyAction);
    main->addAction(copy);
  }

  return panel;
}

std::optional<ListItemDetail> ManageDrivesViewHost::displayDetail(const ItemType &v) const {
  QVariantList meta;
  const auto add = [&meta](const QString &label, const QString &value) {
    if (value.isEmpty()) return;
    meta.append(QVariantMap{{QStringLiteral("label"), label}, {QStringLiteral("value"), value}});
  };

  add(tr("Mount Point"), v.mountPoint ? nativePath(*v.mountPoint) : tr("Not mounted"));
  add(tr("Filesystem"), v.filesystem);
  if (v.bytesTotal > 0) add(tr("Capacity"), dataSize(v.bytesTotal));
  if (v.bytesTotal > 0 && v.mountPoint) {
    add(tr("Used"), dataSize(v.bytesTotal - std::min(v.bytesFree, v.bytesTotal)));
    add(tr("Free"), dataSize(v.bytesFree));
  }
  add(tr("Device"), v.device);
  add(tr("Connection"), connectionName(v.connection));
  add(tr("Model"), v.driveModel);
  add(tr("Read-only"), v.readOnly ? tr("Yes") : tr("No"));
  add(tr("Ejectable"), v.ejectable ? tr("Yes") : tr("No"));

  return ListItemDetail{.metadata = std::move(meta)};
}
