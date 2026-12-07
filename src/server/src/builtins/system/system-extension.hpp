#pragma once
#include "command/command-database.hpp"
#include "common/context.hpp"
#include "builtins/system/browse-apps-preferences.hpp"
#include "builtins/system/browse-apps-view-host.hpp"
#include "command/single-view-command-context.hpp"
#include "command/typed-command.hpp"
#include "builtins/system/system-run-model.hpp"
#include "builtins/system/system-run-view-host.hpp"
#include "builtins/system/bash-tool.hpp"
#include "builtins/system/manage-drives-view-host.hpp"
#include "builtins/system/open-tool.hpp"
#include "theme/colors.hpp"
#include "utils.hpp"
#include "services/app-service/app-service.hpp"
#include "services/drives/drive-service.hpp"
#include "services/toast/toast-service.hpp"
#include "services/trash/abstract-trash.hpp"
#include "ui/alert/alert.hpp"
#include <QCoreApplication>
#include <QtConcurrent/QtConcurrent>

#ifndef Q_OS_WIN
#include "xdgpp/desktop-entry/exec.hpp"
#include "builtins/system/set-default-browser-view-host.hpp"
#include "builtins/system/set-default-terminal-view-host.hpp"
#endif

namespace {

const QColor SYSTEM_COMMAND_TINT = QColor(128, 132, 138);

class SystemRunCommand : public TypedCallbackCommand<SystemRunPreferences> {
  Q_DECLARE_TR_FUNCTIONS(SystemRunCommand)

  QString id() const override { return "run"; }
  QString name() const override { return tr("Run Terminal Program"); }
  QString description() const override { return tr("Run a program in a terminal window"); }
  std::vector<QString> keywords() const override { return {"shell command", "run program"}; }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Terminal).setBackgroundTint(SemanticColor::Cyan);
  }
  CommandMode mode() const override { return CommandMode::CommandModeView; }
  virtual std::vector<CommandArgument> arguments() const override {
    return {CommandArgument{.name = "command", .placeholder = tr("command"), .required = false}};
  }

  void execute(const Controller &ctrl) const override {
    auto ctx = ctrl.context();
    auto toast = ctx->services->toastService();
    auto args = ctrl.launchProps().arguments;

    if (args.empty() || args.front().second.isEmpty()) {
      ctrl.context()->navigation->pushView(new SystemRunViewHost);
      return;
    }

    auto command = args.front().second;
#ifdef Q_OS_WIN
    std::vector<std::string> parsedArgs;
    {
      std::istringstream iss(command.toStdString());
      for (std::string tok; iss >> tok;)
        parsedArgs.emplace_back(std::move(tok));
    }
#else
    auto parsedArgs = xdgpp::ExecParser("").parse(command.toStdString());
#endif

    if (parsedArgs.empty() || !ProgramDb::programPath(parsedArgs.front())) {
      toast->failure(tr("Not a valid executable"));
      return;
    }

    auto appDb = ctx->services->appDb();
    auto argv = Utils::toQStringVec(parsedArgs);

    using DA = SystemRunDefaultAction;

    switch (ctrl.preferences().defaultAction) {
    case DA::Run:
      appDb->launchRaw(argv);
      break;
    case DA::RunInTerminal:
      appDb->launchTerminalCommand(argv);
      break;
    case DA::RunInTerminalHold:
      appDb->launchTerminalCommand(argv, {.hold = true});
      break;
    }

    ctx->navigation->closeWindow({.clearRootSearch = true});
  }
};

class SystemBrowseApps : public TypedViewCommand<BrowseAppsViewHost, BrowseAppsPreferences> {
  Q_DECLARE_TR_FUNCTIONS(SystemBrowseApps)

  QString id() const override { return "browse-apps"; }
  QString name() const override { return tr("Browse Apps"); }
  QString description() const override {
    return tr("Browse all applications that are installed on the system");
  }
  std::vector<QString> keywords() const override { return {}; }
  bool isDefaultDisabled() const override { return true; }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Box).setBackgroundTint(SemanticColor::Cyan);
  }
};

class EmptyTrashCommand : public BuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(EmptyTrashCommand)

  QString id() const override { return "empty-trash"; }
  QString name() const override { return tr("Empty Trash"); }
  QString description() const override { return tr("Permanently delete everything in the Trash"); }
  std::vector<QString> keywords() const override { return {"trash", "recycle bin", "bin"}; }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Trash)
        .setBackgroundTint(SYSTEM_COMMAND_TINT)
        .setBadge(BuiltinIcon::Xmark);
  }

  void execute(CommandController &ctrl) const override {
    auto *ctx = ctrl.context();
    const auto &trash = *ctx->services->trash();

    QtConcurrent::run([&trash] {
      return trash.itemCount();
    }).then(ctx->navigation.get(), [ctx, &trash](std::optional<std::size_t> count) {
      // A permission prompt (macOS asking to control Finder) can have closed the window while counting.
      if (!ctx->navigation->isWindowOpened()) ctx->navigation->showWindow();

      if (count == 0) {
        ctx->services->toastService()->setToast(tr("Trash is already empty"), ToastStyle::Info);
        return;
      }

      auto *alert = new CallbackAlertWidget;
      alert->setTitle(tr("Empty Trash?"));
      alert->setMessage(count
                            ? tr("%n item(s) will be permanently deleted.", nullptr, static_cast<int>(*count))
                            : tr("Everything in the Trash will be permanently deleted."));
      alert->setConfirmText(tr("Empty Trash"), SemanticColor::Red);
      alert->setConfirmCallback([ctx, &trash] {
        auto *toast = ctx->services->toastService();
        toast->dynamic(tr("Emptying Trash…"));
        QtConcurrent::run([&trash] { return trash.empty(); }).then(ctx->navigation.get(), [toast](bool ok) {
          if (ok) {
            toast->success(tr("Trash emptied"));
          } else {
            toast->failure(tr("Could not empty the Trash"));
          }
        });
      });
      ctx->navigation->setDialog(alert);
    });
  }
};

class OpenTrashCommand : public BuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(OpenTrashCommand)

  QString id() const override { return "open-trash"; }
  QString name() const override { return tr("Open Trash"); }
  QString description() const override { return tr("Open the Trash in the file manager"); }
  std::vector<QString> keywords() const override { return {"trash", "recycle bin", "bin"}; }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Trash)
        .setBackgroundTint(SYSTEM_COMMAND_TINT)
        .setBadge(BuiltinIcon::ArrowNe);
  }

  void execute(CommandController &ctrl) const override {
    auto *ctx = ctrl.context();

    if (!ctx->services->trash()->open()) {
      ctx->services->toastService()->failure(tr("Could not open the Trash"));
      return;
    }

    ctx->navigation->closeWindow({.clearRootSearch = true});
  }
};

class ManageDrivesCommand : public BuiltinViewCommand<ManageDrivesViewHost> {
  Q_DECLARE_TR_FUNCTIONS(ManageDrivesCommand)

  QString id() const override { return "manage-drives"; }
  QString name() const override { return tr("Manage Drives"); }
  QString description() const override { return tr("List connected drives, open or eject them"); }
  std::vector<QString> keywords() const override { return {"disk", "volume", "usb", "eject", "mount"}; }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::HardDrive).setBackgroundTint(SYSTEM_COMMAND_TINT);
  }
};

class EjectAllDrivesCommand : public BuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(EjectAllDrivesCommand)

  QString id() const override { return "eject-all-drives"; }
  QString name() const override { return tr("Eject All Drives"); }
  QString description() const override { return tr("Eject every removable drive and disk image"); }
  std::vector<QString> keywords() const override { return {"disk", "volume", "usb", "unmount"}; }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Eject).setBackgroundTint(SYSTEM_COMMAND_TINT);
  }

  void execute(CommandController &controller) const override {
    auto *ctx = controller.context();
    auto *toast = ctx->services->toastService();

    ctx->services->drives()->provider()->ejectAll().then(toast, [ctx, toast](const EjectAllResult &result) {
      const auto icon = ImageURL::builtin(BuiltinIcon::Eject);

      if (result.failed.empty()) {
        const auto count = static_cast<int>(result.ejected.size());
        ctx->navigation->showHud(count ? tr("Ejected %n drive(s)", nullptr, count) : tr("No drives to eject"),
                                 icon);
        return;
      }

      QStringList names;
      names.reserve(static_cast<qsizetype>(result.failed.size()));
      for (const auto &[volume, error] : result.failed) {
        names.append(Drives::displayName(volume));
      }
      toast->failure(tr("Failed to eject %1").arg(names.join(QStringLiteral(", "))),
                     QString::fromStdString(result.failed.front().second));
    });
  }
};

#ifdef Q_OS_LINUX
class SetDefaultTerminal : public BuiltinViewCommand<SetDefaultTerminalViewHost> {
  Q_DECLARE_TR_FUNCTIONS(SetDefaultTerminal)

  QString id() const override { return "set-default-terminal"; }
  QString name() const override { return tr("Set Default Terminal"); }
  QString description() const override { return tr("Change the default system terminal"); }
  std::vector<QString> keywords() const override { return {}; }
  ImageURL iconUrl() const override { return ImageURL::symbol("$").setBackgroundTint(SYSTEM_COMMAND_TINT); }
};

class SetDefaultBrowser : public BuiltinViewCommand<SetDefaultBrowserViewHost> {
  Q_DECLARE_TR_FUNCTIONS(SetDefaultBrowser)

  QString id() const override { return "set-default-browser"; }
  QString name() const override { return tr("Set Default Browser"); }
  QString description() const override { return tr("Change the default system web browser"); }
  std::vector<QString> keywords() const override { return {}; }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Globe01).setBackgroundTint(SYSTEM_COMMAND_TINT);
  }
};
#endif

} // namespace

class SystemExtension : public BuiltinCommandRepository {
  Q_DECLARE_TR_FUNCTIONS(SystemExtension)

  QString id() const override { return "system"; }
  QString displayName() const override { return tr("System"); }
  QString description() const override { return tr("System-related commands"); }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Cog).setBackgroundTint(SemanticColor::Cyan);
  }

public:
  SystemExtension() {
    registerCommand<ManageDrivesCommand>();
    registerCommand<EjectAllDrivesCommand>();

#ifdef Q_OS_UNIX
    registerCommand<SystemRunCommand>();
    registerCommand<SystemBrowseApps>();
    registerCommand<EmptyTrashCommand>();
    registerCommand<OpenTrashCommand>();
    if (const auto executable = BashTool::executablePath()) {
      registerTool({.id = "bash",
                    .title = tr("Bash"),
                    .description = tr("Run shell commands on your computer."),
                    .icon = ImageURL::builtin(BuiltinIcon::Terminal),
                    .deferred = false,
                    .mcp = false,
                    .create = [path = *executable] { return std::make_unique<BashTool>(path); }});
    }
    registerTool(
        {.id = "open",
         .title = tr("Open"),
         .description = tr("Open files, folders and links with their default application."),
         .icon = ImageURL::builtin(BuiltinIcon::ArrowNe),
         .annotations = {.destructive = false, .openWorld = true},
         .create = [] { return std::make_unique<OpenTool>(*ServiceRegistry::instance()->appDb()); }});
#endif

#ifdef Q_OS_LINUX
    // set default terminal using xdg-terminal-exec
    registerCommand<SetDefaultTerminal>();
    registerCommand<SetDefaultBrowser>();
#endif
  }
};
