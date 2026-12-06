#include "browser-extension.hpp"
#include "actions/app-actions.hpp"
#include "services/builtin-icon/builtin-icon.hpp"
#include "builtins/browser/browser-bookmarks-model.hpp"
#include "builtins/browser/browser-history-model.hpp"
#include "ui/views/standard-views.hpp"
#include "ui/views/qml-view-host.hpp"
#include "navigation-controller.hpp"
#include "services/toast/toast-service.hpp"
#include "services/browser-extension-service.hpp"
#include "command/single-view-command-context.hpp"
#include "theme/colors.hpp"
#include <QCoreApplication>
#include <QFuture>
#include <vector>
#include "ui/views/qml-view-host.hpp"

static bool guard(CommandController &ctrl) {
  const auto browserService = ctrl.context()->services->browserExtension();

  if (browserService->browsers().empty()) {
    auto empty = views::empty(
        QCoreApplication::translate("browser-extension", "No browser connected"),
        QCoreApplication::translate("browser-extension",
                                    "You need to connect at least one browser to vicinae using the browser "
                                    "extension in order to use this command."),
        ImageURL(BuiltinIcon::Link).setFill(SemanticColor::Red));

    ctrl.context()->navigation->pushView(empty);

    auto panel = std::make_unique<ListActionPanelState>();
    auto main = panel->createSection();
    main->addAction(
        new OpenInBrowserAction(QUrl("https://docs.vicinae.com/browser-extension"),
                                QCoreApplication::translate("browser-extension", "Open documentation")));
    empty->setActions(std::move(panel));

    return true;
  }

  return false;
}

class CreateShortcutFromActiveBrowserTabCommand : public GuardedBuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(CreateShortcutFromActiveBrowserTabCommand)

  QString id() const override { return "shortcut-active-tab"; }
  QString name() const override { return tr("Create Shortcut from Active Tab"); }
  QString description() const override {
    return tr("Create a vicinae shortcut from the currently active browser tab. May yield unexpected "
              "results if many browsers are connected at once.");
  }
  ImageURL iconUrl() const override {
    return ImageURL(BuiltinIcon::Link).setBackgroundTint(SemanticColor::Red).setBadge(BuiltinIcon::Plus);
  }

  void execute(CommandController &controller) const override {
    if (guard(controller)) return;

    const auto toast = controller.context()->services->toastService();
    const auto browser = controller.context()->services->browserExtension();
    const auto tab = browser->findActiveTab();

    if (!tab) {
      toast->failure(tr("No active tab!"));
      return;
    }

    auto *view =
        new QmlViewHost(u"ShortcutFormView", {{QStringLiteral("link"), QString::fromStdString(tab->url)},
                                              {QStringLiteral("name"), QString::fromStdString(tab->title)}});
    controller.context()->navigation->pushView(view);
  }
};

class SearchBrowserTabsCommand : public GuardedBuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(SearchBrowserTabsCommand)

  QString id() const override { return "browse-tabs"; }
  QString name() const override { return tr("Search Browser Tabs"); }
  QString description() const override { return tr("Search tabs from all connected browsers"); }
  ImageURL iconUrl() const override {
    return ImageURL(BuiltinIcon::AppWindowSidebarLeft).setBackgroundTint(SemanticColor::Red);
  }

  void execute(CommandController &controller) const override {
    if (guard(controller)) { return; }
    controller.context()->navigation->pushView(new QmlViewHost(u"BrowserTabsView"));
  }
};

class SearchBrowserBookmarksCommand : public GuardedBuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(SearchBrowserBookmarksCommand)

  QString id() const override { return "browse-bookmarks"; }
  QString name() const override { return tr("Search Browser Bookmarks"); }
  QString description() const override { return tr("Search bookmarks from all connected browsers"); }
  ImageURL iconUrl() const override {
    return ImageURL(BuiltinIcon::Bookmark).setBackgroundTint(SemanticColor::Red);
  }

  void execute(CommandController &controller) const override {
    if (guard(controller)) { return; }
    controller.context()->navigation->pushView(new QmlViewHost(u"BrowserBookmarksView"));
  }
};

class SearchBrowserHistoryCommand : public GuardedBuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(SearchBrowserHistoryCommand)

  QString id() const override { return "browse-history"; }
  QString name() const override { return tr("Search Browser History"); }
  QString description() const override { return tr("Search browsing history from all connected browsers"); }
  ImageURL iconUrl() const override {
    return ImageURL(BuiltinIcon::Clock).setBackgroundTint(SemanticColor::Red);
  }

  void execute(CommandController &controller) const override {
    if (guard(controller)) { return; }
    controller.context()->navigation->pushView(new QmlViewHost(u"BrowserHistoryView"));
  }
};

class ClearBrowserHistoryCommand : public BuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(ClearBrowserHistoryCommand)

  QString id() const override { return "clear-history"; }
  QString name() const override { return tr("Clear Browser History"); }
  QString description() const override {
    return tr("Clear the browsing history of all connected browsers that allowed history access");
  }
  ImageURL iconUrl() const override {
    return ImageURL(BuiltinIcon::Clock).setBackgroundTint(SemanticColor::Red).setBadge(BuiltinIcon::Xmark);
  }

  void execute(CommandController &controller) const override {
    const auto ctx = controller.context();
    const auto browserService = ctx->services->browserExtension();
    const auto toast = ctx->services->toastService();

    if (browserService->browsers().empty()) {
      toast->failure(tr("No browser connected"));
      return;
    }

    std::vector<std::string> ids;
    QStringList names;

    for (const auto &browser : browserService->browsers()) {
      if (!browser.hasPermission(BrowserExtensionService::HISTORY_PERMISSION)) continue;
      ids.emplace_back(browser.id);
      names.emplace_back(QString::fromStdString(browser.name));
    }

    if (ids.empty()) {
      toast->failure(tr("No browser allowed history access"));
      return;
    }

    ctx->navigation->confirmAlert(
        tr("Clear browser history?"),
        tr("Your entire browsing history in %1 will be deleted. This cannot be undone.")
            .arg(names.join(", ")),
        [browserService, toast, ids = std::move(ids)]() {
          std::vector<BrowserExtensionService::Future<void>> clears;
          clears.reserve(ids.size());

          for (const auto &id : ids) {
            clears.emplace_back(browserService->clearHistory(id));
          }

          QtFuture::whenAll(clears.begin(), clears.end())
              .then(toast, [toast](const QList<BrowserExtensionService::Future<void>> &results) {
                for (const auto &future : results) {
                  if (const auto result = future.result(); !result) {
                    toast->failure(
                        tr("Failed to clear history: %1").arg(QString::fromStdString(result.error())));
                    return;
                  }
                }
                toast->success(tr("History cleared"));
              });
        });
  }
};

BrowserExtension::BrowserExtension() {
  registerCommand<SearchBrowserTabsCommand>();
  registerCommand<SearchBrowserBookmarksCommand>();
  registerCommand<SearchBrowserHistoryCommand>();
  registerCommand<ClearBrowserHistoryCommand>();
  registerCommand<CreateShortcutFromActiveBrowserTabCommand>();
}
