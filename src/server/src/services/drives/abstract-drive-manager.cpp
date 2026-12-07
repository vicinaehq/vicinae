#include <algorithm>
#include <ranges>
#include <tuple>
#include <unordered_set>
#include <QStorageInfo>
#include "services/drives/abstract-drive-manager.hpp"

std::vector<Volume> ejectTargets(std::vector<Volume> volumes) {
  std::unordered_set<QString> drives;
  std::vector<Volume> targets;

  targets.reserve(volumes.size());

  for (auto &volume : volumes) {
    if (volume.ejectable && drives.insert(volume.driveId).second) targets.emplace_back(std::move(volume));
  }

  return targets;
}

std::vector<Volume> AbstractDriveManager::volumes() const {
  auto volumes = listVolumes();
  std::unordered_set<QString> mountedDrives;

  for (auto &volume : volumes) {
    if (!volume.mountPoint) continue;

    const QStorageInfo info(QString::fromStdU16String(volume.mountPoint->u16string()));

    mountedDrives.insert(volume.driveId);
    if (!info.isValid()) continue;
    volume.bytesTotal = static_cast<std::uint64_t>(info.bytesTotal());
    volume.bytesFree = static_cast<std::uint64_t>(info.bytesAvailable());
  }

  std::erase_if(volumes, [&](const Volume &v) { return !v.mountPoint && mountedDrives.contains(v.driveId); });
  std::ranges::sort(volumes, {},
                    [](const Volume &v) { return std::tuple{!v.mountPoint, v.mountPoint, v.label}; });

  return volumes;
}

QFuture<EjectAllResult> AbstractDriveManager::ejectAll() {
  auto targets = ejectTargets(volumes());

  if (targets.empty()) return QtFuture::makeReadyValueFuture(EjectAllResult{});

  QList<QFuture<EjectResult>> futures;

  futures.reserve(static_cast<qsizetype>(targets.size()));
  for (const auto &target : targets) {
    futures.emplace_back(eject(target.id));
  }

  return QtFuture::whenAll(futures.begin(), futures.end())
      .then(this, [targets = std::move(targets)](const QList<QFuture<EjectResult>> &done) {
        EjectAllResult result;

        for (const auto &[target, future] : std::views::zip(targets, done)) {
          const auto outcome = future.result();

          if (outcome) {
            result.ejected.emplace_back(target);
          } else {
            result.failed.emplace_back(target, outcome.error());
          }
        }

        return result;
      });
}
