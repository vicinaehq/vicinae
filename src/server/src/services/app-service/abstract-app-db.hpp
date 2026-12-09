#pragma once
#include "command/preference-schema.hpp"
#include "keyboard/keyboard.hpp"
#include "services/app-service/app-preferences.hpp"
#include "ui/image/url.hpp"
#include <QProcess>
#include <filesystem>
#include <memory>
#include <QString>
#include <optional>
#include <qmimetype.h>
#include <qobject.h>
#include <qtmetamacros.h>
#include <qurl.h>

class AbstractApplication {
public:
  virtual ~AbstractApplication() = default;

  /**
   * Unique identifier for this app.
   */
  virtual QString id() const = 0;

  virtual QString displayName() const = 0;

  virtual bool displayable() const = 0;

  /**
   * Whether the application should run in a terminal emulator.
   */
  virtual bool isTerminalApp() const = 0;

  /**
   * Whether the application IS a terminal emulator.
   */
  virtual bool isTerminalEmulator() const { return false; }

  /**
   * A longer name than the default one, conveying additional details (if applicable).
   * This would typically make sense for an action that could embed the original application
   * name before the action name, such as: 'firefox: open in private window' instead of simply
   * `open in private window`.
   */
  virtual QString fullyQualifiedName() const { return displayName(); }

  virtual ImageURL iconUrl() const = 0;

  /**
   * Unlocalized name for the app, if available.
   */
  virtual std::optional<QString> unlocalizedName() const { return std::nullopt; }

  /**
   * Whether this application is an alternative action for an existing
   * application.
   */
  virtual bool isAction() const { return false; }

  /**
   * List of additional actions or commands the app can execute.
   * Note that every action is considered as its own app, although they are not displayed in the root
   * search directly.
   * Note that every action should be searchable by its full id using the app service's `findById` method.
   * It is expected that an action can live independently from its owning application.
   * Currently, on the XdgApplicationDatabase supports this.
   */
  virtual std::vector<std::shared_ptr<AbstractApplication>> actions() const { return {}; }

  /**
   * Shortcut for the additional action or command.
   */
  virtual std::optional<Keyboard::Shortcut> shortcut() const { return std::nullopt; }

  /**
   * Additional keywords that can be used to index the application.
   */
  virtual std::vector<QString> keywords() const { return {}; }

  /**
   * Path to the application bundle or manifest.
   * What this actually points to is very implementation dependant: on Linux it points
   * to the .desktop entry, on Mac to the application bundle, etc...
   */
  virtual std::filesystem::path path() const = 0;

  /**
   * The name or path of the program that this application runs.
   */
  virtual QString program() const = 0;

  virtual std::optional<QString> windowClass() const { return std::nullopt; }

  virtual bool matchesWindowClass(const QString &wmClass) const { return false; }

  /**
   * A short multiline description that explains what the app does.
   */
  virtual QString description() const = 0;

  // Type label for the root search; empty means the default "Application".
  virtual QString category() const { return {}; }

  // whether the executable can open url(s) or file(s)
  virtual bool isOpener() { return true; }

  // whether it can be launched with URLs, not only local file paths
  virtual bool acceptsUrls() const { return false; }
};

struct LaunchTerminalCommandOptions {
  bool hold = false;
  std::optional<QString> appId;
  std::optional<QString> workingDirectory;
  std::optional<QString> title;
  // default will be chosen if not specified
  AbstractApplication *emulator = nullptr;
};

class AbstractAppDatabase : public QObject {
  Q_OBJECT

public:
  using AppPtr = std::shared_ptr<AbstractApplication>;

  /**
   * A target is a string that can be an URI, a path to a file or something else entirely.
   * Wherever a target is passed, the method should do its best to find openers for it.
   */
  using Target = QString;

  /**
   * The default system search paths to use.
   * Unlike paths that are manually added from the preferences menu, these cannot be edited.
   */
  virtual std::vector<std::filesystem::path> defaultSearchPaths() const = 0;

  /**
   * The effective list of directories scanned for apps: the default system paths plus any
   * provider-specific additions (such as user-configured directories coming from preferences).
   */
  virtual std::vector<std::filesystem::path> searchPaths() const { return defaultSearchPaths(); }

  /**
   * This method is a request for the service to explicitly update the list of apps installed on the system.
   * Implementations rebuild their database from their own searchPaths(). It is expected that after calling
   * this, we can query the service for the most up-to-date information.
   * Usually, implementers install their own watching logic to detect changes and rebuild their app database
   * internally, but this is called when a higher level operation that could impact apps is performed (such as
   * changing app-related preferences).
   */
  virtual bool scan() = 0;

  /**
   * Launch an instance of the application with the provided set of arguments.
   * How this is done is very implementation dependent but a few things are to be kept in mind:
   * - Make sure the process is running detached, as we don't want the launched processed to be killed if
   * vicinae is.
   * - You should trash stdout and stderr as vicinae should not print application logs.
   */
  virtual bool launch(const AbstractApplication &exec, const std::vector<QString> &args = {}) const = 0;

  /**
   * Launch the specified command in the default terminal.
   */
  virtual bool launchTerminalCommand(const std::vector<QString> &cmdline,
                                     const LaunchTerminalCommandOptions &opts = {}) const = 0;

  // unstarted; create it on the thread that will run it
  virtual std::unique_ptr<QProcess> shellProcess(const QString &code) const {
    auto proc = std::make_unique<QProcess>();
    proc->setProgram(qEnvironmentVariable("SHELL", QStringLiteral("/bin/sh")));
    proc->setArguments({QStringLiteral("-c"), code});
    return proc;
  }

  /**
   * Preferences that are specific to this provider (e.g. launch prefix on XDG).
   * The root provider merges these with its own UI preferences when exposing them to the user.
   */
  PreferenceList preferences() const {
    auto list = describePreferences<AppPreferences>();

    for (auto &pref : list) {
      if (pref.name() != QStringLiteral("paths")) continue;
      auto data = pref.data();
      auto *picker = std::get_if<Preference::DirectoryPickerData>(&data);
      if (!picker) continue;
      picker->lockedPaths.clear();
      for (const auto &path : defaultSearchPaths()) {
#ifdef Q_OS_WIN
        picker->lockedPaths.emplace_back(QString::fromStdWString(path.wstring()));
#else
        picker->lockedPaths.emplace_back(QString::fromStdString(path.string()));
#endif
      }
      pref.setData(*picker);
    }

    return list;
  }

  virtual void applyPreferences(const AppPreferences &preferences) { (void)preferences; }

  /**
   * Find all the possible openers for the given target, from most to least preferred.
   * It is expected that the most preferred opener (the first one in the list) is also the
   * default opener for the target.
   */
  virtual std::vector<AppPtr> findOpeners(const Target &target) const = 0;

  /**
   * Find the default opener for the given target, or a null pointer if none could be found.
   */
  virtual AppPtr findDefaultOpener(const Target &target) const = 0;

  /**
   * Same as `findOpeners`, for content that is only known by its MIME type.
   */
  virtual std::vector<AppPtr> findOpenersForMime(const QString &mime) const = 0;

  /**
   * Same as `findDefaultOpener`, for content that is only known by its MIME type.
   */
  virtual AppPtr findDefaultOpenerForMime(const QString &mime) const = 0;

  /**
   * Make `app` the default opener for the given mime type.
   * Returns false if the platform does not support it or if the change could not be applied.
   */
  virtual bool setDefaultOpener(const QString &mime, const AbstractApplication &app) { return false; }

  /**
   * Make `app` the preferred web browser on this system.
   */
  virtual bool setWebBrowser(const AbstractApplication &app) { return false; }

  virtual AppPtr findById(const QString &id) const = 0;

  /**
   * The list of available applications, including applications that have their `displayable` method return
   * false. It's the responsability of the consumer to ignore the non displayable apps where needed.
   */
  virtual std::vector<AppPtr> list() const = 0;

  virtual AppPtr findByClass(const QString &name) const = 0;

  /**
   * The preferred file browser to use to open directories.
   */
  virtual AppPtr fileBrowser() const = 0;

  /**
   * The preferred text editor to use to open generic plain text files.
   */
  virtual AppPtr genericTextEditor() const = 0;

  /**
   * The preferred web browser to use on this system.
   */
  virtual AppPtr webBrowser() const = 0;

  /**
   * The preferred terminal emulator to use on this system.
   */
  virtual AppPtr terminalEmulator() const = 0;

  /**
   * Open the location where the app is installed at.
   * What this does highly depends on how applications are defined on the target platform.
   * On linux this would open the .desktop file, on macOS open the app bundle directory...
   */
  virtual bool openLocation(const AbstractApplication &app) const = 0;

  /**
   * Application used to open the `app` at its installed location.
   * If this return null, it means that calling `openLocation` will likely return `false`.
   */
  virtual AppPtr locationOpener(const AbstractApplication &app) const = 0;

  virtual bool canUninstall(const AbstractApplication &app) const { return false; }
  virtual bool uninstall(const AbstractApplication &app) { return false; }

  /**
   * Files and folders the app keeps outside its install location (caches, preferences...), offered for
   * removal when it is uninstalled. Called off the UI thread: must not touch shared mutable state.
   */
  virtual std::vector<std::filesystem::path> appData(const AbstractApplication &app) const { return {}; }

  /**
   * Open the system file browser for the provided path.
   * If `select` is true, implementations should try to reveal/select the item and
   * gracefully fall back to opening the containing folder when that is not supported.
   */
  virtual bool showInFileBrowser(const std::filesystem::path &path, bool select) const = 0;

signals:
  // The provider detected an out-of-band change to installed apps (e.g. a package install).
  void changed();
};
