#include <QDir>
#include <QTest>
#include <map>
#include "services/drives/abstract-drive-manager.hpp"

class FakeDriveManager : public AbstractDriveManager {
public:
  QString id() const override { return "fake"; }

  QFuture<EjectResult> eject(const QString &volumeId) override {
    ejected.emplace_back(volumeId);
    if (auto const it = failures.find(volumeId); it != failures.end()) {
      return QtFuture::makeReadyValueFuture(EjectResult{std::unexpected(it->second)});
    }
    return QtFuture::makeReadyValueFuture(EjectResult{});
  }

  std::vector<Volume> volumes_;
  std::map<QString, std::string> failures;
  std::vector<QString> ejected;

protected:
  std::vector<Volume> listVolumes() const override { return volumes_; }
};

namespace {

Volume volume(const QString &id, const QString &drive, const std::filesystem::path &mountPoint,
              bool ejectable) {
  return {.id = id, .driveId = drive, .mountPoint = mountPoint, .ejectable = ejectable};
}

Volume unmountedDrive(const QString &id, const QString &label) {
  return {.id = id, .driveId = id, .label = label, .ejectable = true};
}

std::vector<QString> ids(const std::vector<Volume> &volumes) {
  std::vector<QString> result;
  result.reserve(volumes.size());
  for (const auto &v : volumes) {
    result.emplace_back(v.id);
  }
  return result;
}

EjectAllResult waitFor(QFuture<EjectAllResult> future) {
  [[maybe_unused]] const bool done = QTest::qWaitFor([&] { return future.isFinished(); });
  return future.result();
}

} // namespace

class DrivesTest : public QObject {
  Q_OBJECT

private slots:
  void volumesAreSortedByMountPoint() {
    FakeDriveManager drives;
    drives.volumes_ = {
        volume("b", "d1", "/media/b", true),
        volume("root", "d0", "/", false),
        volume("a", "d2", "/media/a", true),
    };

    QCOMPARE(ids(drives.volumes()), (std::vector<QString>{"root", "a", "b"}));
  }

  void volumesHaveTheirSpaceFilledIn() {
    FakeDriveManager drives;
    drives.volumes_ = {
        volume("home", "d0", QDir::homePath().toStdU16String(), false),
        volume("gone", "d1", "/this/does/not/exist", true),
    };

    const auto volumes = drives.volumes();
    const auto &gone = volumes.at(0).id == "gone" ? volumes.at(0) : volumes.at(1);
    const auto &home = volumes.at(0).id == "home" ? volumes.at(0) : volumes.at(1);

    QVERIFY(home.bytesTotal > 0);
    QVERIFY(home.bytesFree <= home.bytesTotal);
    QCOMPARE(gone.bytesTotal, std::uint64_t(0));
  }

  void driveEntriesOnlyShowForDrivesWithNothingMounted() {
    FakeDriveManager drives;
    drives.volumes_ = {
        unmountedDrive("usb", "Cruzer"),
        volume("usb1", "usb", "/media/p1", true),
        unmountedDrive("stick", "ISOIMAGE"),
        volume("root", "d0", "/", false),
    };

    QCOMPARE(ids(drives.volumes()), (std::vector<QString>{"root", "usb1", "stick"}));
  }

  void driveEntriesComeAfterVolumesSortedByLabel() {
    FakeDriveManager drives;
    drives.volumes_ = {
        unmountedDrive("b", "Zeta"),
        unmountedDrive("a", "Alpha"),
        volume("root", "d0", "/", false),
    };

    QCOMPARE(ids(drives.volumes()), (std::vector<QString>{"root", "a", "b"}));
  }

  void ejectAllIncludesUnmountedDrives() {
    FakeDriveManager drives;
    drives.volumes_ = {volume("root", "d0", "/", false), unmountedDrive("stick", "ISOIMAGE")};

    const auto result = waitFor(drives.ejectAll());

    QCOMPARE(ids(result.ejected), (std::vector<QString>{"stick"}));
  }

  void ejectTargetsKeepOneEjectableVolumePerDrive() {
    const auto targets = ejectTargets({
        volume("root", "d0", "/", false),
        volume("usb1", "usb", "/media/p1", true),
        volume("usb2", "usb", "/media/p2", true),
        volume("img", "loop0", "/media/img", true),
    });

    QCOMPARE(ids(targets), (std::vector<QString>{"usb1", "img"}));
  }

  void ejectAllWithNothingEjectable() {
    FakeDriveManager drives;
    drives.volumes_ = {volume("root", "d0", "/", false)};

    const auto result = waitFor(drives.ejectAll());

    QVERIFY(result.ejected.empty());
    QVERIFY(result.failed.empty());
    QVERIFY(drives.ejected.empty());
  }

  void ejectAllReportsEachDriveOnce() {
    FakeDriveManager drives;
    drives.volumes_ = {
        volume("root", "d0", "/", false),
        volume("usb1", "usb", "/media/p1", true),
        volume("usb2", "usb", "/media/p2", true),
        volume("img", "loop0", "/media/img", true),
    };
    drives.failures["img"] = "Device is busy";

    const auto result = waitFor(drives.ejectAll());

    QCOMPARE(drives.ejected.size(), std::size_t(2));
    QCOMPARE(ids(result.ejected), (std::vector<QString>{"usb1"}));
    QCOMPARE(result.failed.size(), std::size_t(1));
    QCOMPARE(result.failed.front().first.id, QString("img"));
    QCOMPARE(result.failed.front().second, std::string("Device is busy"));
  }
};

QTEST_GUILESS_MAIN(DrivesTest)
#include "drives.moc"
