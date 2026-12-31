#pragma once

#include <QFileSystemWatcher>
#include <QThreadPool>
#include <QTimer>
#include <memory>
#include "services/screenshots/abstract-screenshot-provider.hpp"

class ScreenshotMetadataCache;

class MacosScreenshotProvider : public AbstractScreenshotProvider {
  Q_OBJECT

public:
  explicit MacosScreenshotProvider(QObject *parent = nullptr);
  ~MacosScreenshotProvider() override;

  void refresh() override;
  void scanDirectory() override;

private:
  void watchDirectory(const QString &directory);

  QFileSystemWatcher m_watcher;
  QTimer m_rescanDebounce;
  QString m_watchedDirectory;
  // Only touched from m_worker, which runs one task at a time.
  std::unique_ptr<ScreenshotMetadataCache> m_cache;
  QThreadPool m_worker;
};
