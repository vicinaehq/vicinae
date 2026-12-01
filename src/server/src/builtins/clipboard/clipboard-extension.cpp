#include "builtins/clipboard/clipboard-extension.hpp"
#include <QCoreApplication>
#include "services/builtin-icon/builtin-icon.hpp"
#include "command/single-view-command-context.hpp"
#include "services/clipboard/clipboard-service.hpp"
#include "services/toast/toast-service.hpp"
#include "builtins/clipboard/clipboard-history-command.hpp"
#include "builtins/clipboard/clipboard-tools.hpp"
#include "service-registry.hpp"

class ClipboardClearCommand : public BuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(ClipboardClearCommand)
  QString id() const override { return "clear"; }
  QString name() const override { return tr("Clear Current Clipboard Data"); }
  QString description() const override { return tr("Clear the current content of the clipboard"); }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::CopyClipboard)
        .setBackgroundTint(SemanticColor::Red)
        .setBadge(BuiltinIcon::Xmark);
  }
  void execute(CommandController &ctrl) const override {
    auto ctx = ctrl.context();
    auto clipman = ctx->services->clipman();
    auto toast = ctx->services->toastService();

    if (!clipman->clear()) {
      toast->failure(tr("Failed to clear clipboard"));
      return;
    }

    ctx->navigation->showHud(tr("Clipboard cleared"), ImageURL::emoji("🤫"));
  }
};

class ClearClipboardHistoryCommand : public BuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(ClearClipboardHistoryCommand)
  QString id() const override { return "clear-history"; }
  QString name() const override { return tr("Clear Clipboard History"); }
  QString description() const override { return tr("Clear the clipboard history"); }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::CopyClipboard)
        .setBackgroundTint(SemanticColor::Red)
        .setBadge(BuiltinIcon::Xmark);
  }
  void execute(CommandController &ctrl) const override {
    auto ctx = ctrl.context();
    auto clipman = ctx->services->clipman();
    auto toast = ctx->services->toastService();

    ctx->navigation->confirmAlert(tr("Are you sure?"), tr("Your clipboard history will be gone forever :("),
                                  [clipman, toast]() {
                                    if (!clipman->removeAllSelections()) {
                                      toast->failure(tr("Failed to clear clipboard history"));
                                      return;
                                    }

                                    toast->success(tr("Clipboard history cleared"));
                                  });
  }
};

ClipboardExtension::ClipboardExtension() {
  registerCommand<ClipboardHistoryCommand>();
  registerCommand<ClipboardClearCommand>();
  registerCommand<ClearClipboardHistoryCommand>();

  registerTool({.id = "search_history",
                .title = tr("Search Clipboard History"),
                .description = tr("Find entries in your clipboard history."),
                .icon = ImageURL::builtin(BuiltinIcon::CopyClipboard),
                .annotations = {.readOnly = true, .openWorld = false},
                .create = [] {
                  return std::make_unique<SearchClipboardTool>(*ServiceRegistry::instance()->clipman());
                }});
  registerTool({.id = "read_entry",
                .title = tr("Read Clipboard Entry"),
                .description = tr("Read the full text of a clipboard history entry."),
                .icon = ImageURL::builtin(BuiltinIcon::CopyClipboard),
                .annotations = {.readOnly = true, .openWorld = false},
                .create = [] {
                  return std::make_unique<ReadClipboardEntryTool>(*ServiceRegistry::instance()->clipman());
                }});
}

void ClipboardExtension::initialized(const ClipboardPreferences &preferences) const {
  if (preferences.eraseOnStartup) ServiceRegistry::instance()->clipman()->removeAllSelections();
}

void ClipboardExtension::preferencesChanged(const ClipboardPreferences &preferences) const {
  auto clipman = ServiceRegistry::instance()->clipman();

  clipman->setMonitoring(preferences.monitoring);
  clipman->setIgnoredApps(preferences.ignoredApps);
  clipman->setHistoryEvictionThreshold(evictionThreshold(preferences.evictionThreshold),
                                       preferences.preserveTagged);
#ifndef Q_OS_MACOS
  clipman->setIgnorePasswords(preferences.ignorePasswords);
#endif

  clipman->setLinkPreviews(preferences.linkPreviews);
  clipman->setImageTaggingModel(preferences.imageTaggingModel == AI::NO_MODEL
                                    ? std::nullopt
                                    : std::optional(preferences.imageTaggingModel));
}
