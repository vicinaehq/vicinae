#pragma once
#include <memory>
#include <qfilesystemwatcher.h>
#include <qlogging.h>
#include <qobject.h>
#include <qobjectdefs.h>
#include <qtimer.h>
#include <qtmetamacros.h>
#include "abstract-app-db.hpp"
#include "common/types.hpp"
#include "internal/db/omni-database.hpp"

struct AppListOptions {
  bool sortAlphabetically = true;
};

class AppService : public QObject, NonCopyable {
  Q_OBJECT

private:
  QFileSystemWatcher *m_watcher = new QFileSystemWatcher(this);
  QTimer *m_rescanDebounce = new QTimer(this);
  OmniDatabase &m_db;
  std::unique_ptr<AbstractAppDatabase> m_provider;

  static std::unique_ptr<AbstractAppDatabase> createLocalProvider();

  bool reinstallWatches(const std::vector<std::filesystem::path> &paths);
  void handleDirectoryChanged(const QString &path);

public:
  /**
   * Concrete implementation for the underlying system.
   */
  AbstractAppDatabase *provider() const;
  std::vector<std::shared_ptr<AbstractApplication>> list(const AppListOptions &opts = {}) const;

  /**
   * Launch application with the provided set of arguments. If the application
   * runs in a terminal, the default system terminal will be spawned.
   */
  bool launch(const AbstractApplication &app, const std::vector<QString> &args = {}) const;

  std::unique_ptr<QProcess> shellProcess(const QString &code) const;
  bool launchTerminalCommand(const std::vector<QString> &cmdLine,
                             const LaunchTerminalCommandOptions &opts = {});

  /**
   * Launch a new process using arbitrary prog name and args. No expansion of any kind
   * will be performed.
   */
  bool launchRaw(const std::vector<QString> &args);

  /**
   * Returns the default terminal emulator or a null pointer if none is available.
   */
  std::shared_ptr<AbstractApplication> terminalEmulator() const;
  std::shared_ptr<AbstractApplication> textEditor() const;
  std::shared_ptr<AbstractApplication> webBrowser() const;
  bool setWebBrowser(const AbstractApplication &app);
  std::shared_ptr<AbstractApplication> fileBrowser() const;

  std::shared_ptr<AbstractApplication> findById(const QString &id) const;
  std::shared_ptr<AbstractApplication> findByClass(const QString &wmClass) const;

  /**
   * Attempts to find an application from the provided string
   * The following fields are searched, in order:
   * - application id (for non-apple UNIXes, with or without the .desktop extension)
   * - window manager class, if applicable
   */
  std::shared_ptr<AbstractApplication> find(const QString &target) const;

  /**
   * Finds an application by its absolute install path (bundle, manifest, or executable), then by its display
   * name, localized or not. It walks every application and compares paths on disk, so try `find` first.
   */
  std::shared_ptr<AbstractApplication> findByPathOrName(const QString &target) const;
  std::shared_ptr<AbstractApplication> findDefaultOpener(const QString &target) const;
  std::shared_ptr<AbstractApplication> findDefaultOpenerForMime(const QString &mime) const;
  bool showInFileBrowser(const std::filesystem::path &path, bool select) const;
  bool openLocation(const AbstractApplication &app) const;
  bool canUninstall(const AbstractApplication &app) const;
  bool uninstall(const AbstractApplication &app);

  bool openTarget(const QString &target) const;
  bool openTarget(const QUrl &target) const;

  /**
   * Scan application directories synchronously.
   * This is usually very fast.
   */
  bool scanSync();

  std::vector<std::shared_ptr<AbstractApplication>> findOpeners(const QString &target) const;
  std::vector<std::shared_ptr<AbstractApplication>> findOpenersForMime(const QString &mime) const;

  /**
   * Calls findOpeners and applies additonal dedupe logic to the list of results.
   * For instance, it will get rid of entries that have a similar name, although they are different
   * applications on a technical perspective.
   */
  std::vector<std::shared_ptr<AbstractApplication>> findCuratedOpeners(const QString &target) const;

  AppService(OmniDatabase &db);

signals:
  void appsChanged() const;
};
