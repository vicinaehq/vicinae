#pragma once
#include <QCoreApplication>
#include <QFileSystemWatcher>
#include "services/app-service/abstract-app-db.hpp"
#include <xdgpp/desktop-entry/file.hpp>
#include "xdg-app.hpp"
#include <qfileinfo.h>
#include <qlogging.h>
#include <qmimedatabase.h>
#include <qmimetype.h>
#include <qobjectdefs.h>
#include <qprocess.h>
#include <span>
#include <xdgpp/xdgpp.hpp>

class XdgAppDatabase : public AbstractAppDatabase {
  Q_DECLARE_TR_FUNCTIONS(XdgAppDatabase)

public:
  bool scan() override;
  std::vector<std::filesystem::path> defaultSearchPaths() const override;
  AppPtr findByClass(const QString &name) const override;
  AppPtr findDefaultOpener(const QString &target) const override;
  std::vector<AppPtr> findOpeners(const QString &mime) const override;
  AppPtr findDefaultOpenerForMime(const QString &mime) const override;
  std::vector<AppPtr> findOpenersForMime(const QString &mime) const override;
  AppPtr findById(const QString &id) const override;
  std::vector<AppPtr> list() const override;
  std::vector<AppPtr> findOpeners(const QString &mimeName);
  bool launch(const AbstractApplication &exec, const std::vector<QString> &args = {}) const override;

  bool launchTerminalCommand(const std::vector<QString> &cmdline,
                             const LaunchTerminalCommandOptions &opts = {}) const override;

  void applyPreferences(const AppPreferences &preferences) override;

  AppPtr terminalEmulator() const override;
  AppPtr fileBrowser() const override;
  AppPtr genericTextEditor() const override;
  AppPtr webBrowser() const override;
  bool setDefaultOpener(const QString &mime, const AbstractApplication &app) override;
  bool setWebBrowser(const AbstractApplication &app) override;
  bool showInFileBrowser(const std::filesystem::path &path, bool select) const override;
  bool openLocation(const AbstractApplication &app) const override;
  AppPtr locationOpener(const AbstractApplication &app) const override;

  XdgAppDatabase();

private:
  bool launchProcess(const QString &prog, const QStringList &args,
                     const std::optional<std::filesystem::path> &workingDirectory, const QString &appId,
                     bool withLaunchToken) const;

  xdgpp::DesktopEntry::TerminalExec getTermExec(const XdgApplication &app) const;
  xdgpp::DesktopEntry::TerminalExec inferTermExec(const XdgApplication &app) const;

  /**
   * Attempts to find the default terminal by following the xdg-terminal-exec specification
   */
  AppPtr findDefaultTerminalFromSpec() const;

  AppPtr defaultForMime(const QString &mime) const;
  bool setDefaultForMimes(std::span<const std::string_view> mimes, const AbstractApplication &app);
  std::vector<AppPtr> findAssociations(const QString &mime) const;
  QString mimeNameForTarget(const QString &target) const;
  AppPtr findByCategory(const QString &category) const;
  std::vector<std::filesystem::path> resolvedSearchPaths() const;
  void watchSearchPathResolution();

  std::unordered_map<QString, std::shared_ptr<AbstractApplication>> appMap;
  std::vector<xdgpp::MimeAppsListFile> m_mimeAppsLists;
  QMimeDatabase m_mimeDb;
  std::vector<std::shared_ptr<XdgApplication>> m_apps;
  std::optional<QString> m_launchPrefix;
  QFileSystemWatcher m_resolutionWatcher;
  std::vector<std::filesystem::path> m_resolvedSearchPaths;

  // apps segmented by data dir (needed for association resolution)
  std::unordered_map<std::filesystem::path, std::vector<std::shared_ptr<XdgApplication>>> m_dataDirToApps;
};
