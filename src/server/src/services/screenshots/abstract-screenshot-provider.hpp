#pragma once

#include <QObject>
#include <filesystem>
#include <vector>
#include "services/screenshots/screenshot.hpp"

class AbstractScreenshotProvider : public QObject {
  Q_OBJECT

signals:
  // The newest items, delivered ahead of a full refresh. Merged into the known items by path.
  void partial(std::vector<Screenshot> items);
  // Every item currently stored directly in `directory`, replacing what was known there.
  void directoryScanned(std::filesystem::path directory, std::vector<Screenshot> items);
  // The complete set of items, replacing everything known.
  void refreshed(ScreenshotResult result);

public:
  using QObject::QObject;
  virtual void refresh() = 0;
  // Cheap scan of the default screenshot location, used to warm the cache.
  virtual void scanDirectory() {}
};
