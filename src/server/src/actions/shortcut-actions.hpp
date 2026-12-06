#pragma once
#include <QCoreApplication>
#include <QGuiApplication>
#include <QEventLoop>
#include "actions/app-actions.hpp"
#include "services/builtin-icon/builtin-icon.hpp"
#include "command/command-types.hpp"
#include "common/context.hpp"
#include "services/clipboard/clipboard-service.hpp"
#include "navigation-controller.hpp"
#include "services/shortcut/shortcut-service.hpp"
#include "ui/views/qml-view-host.hpp"
#include "../../ui/image/url.hpp"
#include "service-registry.hpp"
#include "ui/action-panel/action.hpp"
#include "services/app-service/app-service.hpp"
#include "services/toast/toast-service.hpp"
#include "theme/colors.hpp"
#include "services/toast/toast.hpp"
#include <memory>
#include <qclipboard.h>
#include <qlogging.h>
#include <ranges>
#include "services/selection/abstract-selection-service.hpp"

namespace {
QString expandShortcut(const Shortcut &sh, std::span<const QString> args) {
  QString expanded;
  size_t argumentIndex = 0;
  auto selectionService = ServiceRegistry::instance()->selectionService();

  for (const auto &part : sh.parts()) {
    if (auto s = std::get_if<QString>(&part)) {
      expanded += *s;
    } else if (auto placeholder = std::get_if<Shortcut::ParsedPlaceholder>(&part)) {
      if (placeholder->id == "clipboard") {
        expanded += QGuiApplication::clipboard()->text();
      } else if (placeholder->id == "selected" || placeholder->id == "selection") {
        if (auto selected = selectionService->selectedTextSync()) {
          expanded += *selected;
        } else {
          qWarning() << "Failed to get text selection" << selected.error();
        }
      } else if (placeholder->id == "uuid") {
        expanded += QUuid::createUuid().toString(QUuid::StringFormat::WithoutBraces);
      } else {
        if (argumentIndex < args.size()) { expanded += args[argumentIndex++]; }
      }
    }
  }

  return expanded;
}
}; // namespace

class OpenShortcutAction : public AbstractAction {
  Q_DECLARE_TR_FUNCTIONS(OpenShortcutAction)

  std::shared_ptr<Shortcut> m_shortcut;
  std::vector<QString> m_arguments;
  std::shared_ptr<AbstractApplication> m_app;
  bool m_clearSearch = false;

public:
  void execute(ApplicationContext *ctx) override {
    auto appDb = ctx->services->appDb();
    auto toast = ctx->services->toastService();
    auto shortcut = ctx->services->shortcuts();
    const auto expanded = expandShortcut(*m_shortcut, m_arguments);

    auto app = m_app ? m_app : ShortcutService::resolveApp(*appDb, m_shortcut->app(), expanded);

    if (!app) {
      auto message = m_shortcut->isDefaultApp() ? tr("No default app to open %1").arg(expanded)
                                                : tr("No app with id %1").arg(m_shortcut->app());
      toast->setToast(message, ToastStyle::Danger);
      return;
    }

    appDb->launch(*app, {expanded});

    shortcut->registerVisit(m_shortcut->id());
    ctx->navigation->closeWindow();
    if (m_clearSearch) ctx->navigation->clearSearchText();
  }

  QString title() const override { return tr("Open shortcut"); }

public:
  void setClearSearch(bool value) { m_clearSearch = value; }

  OpenShortcutAction(const std::shared_ptr<Shortcut> &shortcut, const std::vector<QString> &arguments,
                     const std::shared_ptr<AbstractApplication> &app = nullptr)
      : AbstractAction(tr("Open shortcut"), shortcut->icon()), m_shortcut(shortcut), m_arguments(arguments),
        m_app(app) {}
};

class OpenCompletedShortcutAction : public AbstractAction {
  std::shared_ptr<Shortcut> m_shortcut;
  std::shared_ptr<AbstractApplication> m_app;
  bool m_clearSearch = false;

public:
  void execute(ApplicationContext *ctx) override {
    std::vector<QString> values;

    for (const auto &val : ctx->navigation->completionValues()) {
      values.emplace_back(val.second);
    }

    OpenShortcutAction open(m_shortcut, values, m_app);

    open.setClearSearch(m_clearSearch);
    open.execute(ctx);
  }

  void setClearSearch(bool value) { m_clearSearch = value; }

  OpenCompletedShortcutAction(const std::shared_ptr<Shortcut> &shortcut,
                              const std::shared_ptr<AbstractApplication> &app = nullptr)
      : AbstractAction(QCoreApplication::translate("OpenCompletedShortcutAction", "Open shortcut"),
                       shortcut->icon()),
        m_shortcut(shortcut), m_app(app) {}
};

class OpenShortcutFromSearchText : public AbstractAction {
  std::shared_ptr<Shortcut> m_shortcut;

  void execute(ApplicationContext *ctx) override {
    OpenShortcutAction open(m_shortcut, {ctx->navigation->searchText()});

    open.execute(ctx);
  }

public:
  OpenShortcutFromSearchText(const std::shared_ptr<Shortcut> &shortcut)
      : AbstractAction(QCoreApplication::translate("OpenShortcutFromSearchText", "Open shortcut"),
                       shortcut->icon()),
        m_shortcut(shortcut) {}
};

struct EditShortcutAction : public AbstractAction {
public:
  std::shared_ptr<Shortcut> m_shortcut;

  void execute(ApplicationContext *ctx) override {
    auto *view = new QmlViewHost(u"ShortcutFormView", {{QStringLiteral("shortcutId"), m_shortcut->id()}});

    ctx->navigation->pushView(view);
  }

  EditShortcutAction(const std::shared_ptr<Shortcut> &shortcut, const QList<QString> &args = {})
      : AbstractAction(QCoreApplication::translate("EditShortcutAction", "Edit shortcut"),
                       ImageURL::builtin(BuiltinIcon::Pencil)),
        m_shortcut(shortcut) {}
};

struct RemoveShortcutAction : public AbstractAction {
  Q_DECLARE_TR_FUNCTIONS(RemoveShortcutAction)

  std::shared_ptr<Shortcut> m_shortcut;

public:
  void execute(ApplicationContext *ctx) override {
    auto shortcutDb = ctx->services->shortcuts();
    auto toast = ctx->services->toastService();
    bool removeResult = shortcutDb->removeShortcut(m_shortcut->id());

    if (removeResult) {
      toast->setToast(tr("Removed link"));
    } else {
      toast->setToast(tr("Failed to remove link"), ToastStyle::Danger);
    }
  }

  RemoveShortcutAction(const std::shared_ptr<Shortcut> &link)
      : AbstractAction(tr("Remove link"), ImageURL::builtin(BuiltinIcon::Trash)), m_shortcut(link) {
    setStyle(AbstractAction::Style::Danger);
    setShortcut(Keybind::DangerousRemoveAction);
  }
};

struct DuplicateShortcutAction : public AbstractAction {
public:
  std::shared_ptr<Shortcut> link;

  void execute(ApplicationContext *ctx) override {
    auto *view = new QmlViewHost(u"ShortcutFormView", {{QStringLiteral("shortcutId"), link->id()},
                                                       {QStringLiteral("duplicate"), true}});

    ctx->navigation->pushView(view);
  }

  DuplicateShortcutAction(const std::shared_ptr<Shortcut> &link)
      : AbstractAction(QCoreApplication::translate("DuplicateShortcutAction", "Duplicate link"),
                       ImageURL::builtin(BuiltinIcon::Duplicate)),
        link(link) {}
};

class CreateShortcutAction : public AbstractAction {
  Q_DECLARE_TR_FUNCTIONS(CreateShortcutAction)

public:
  struct Prefill {
    QString link;
    QString name;
    QString app;
    QString icon;
  };

  void execute(ApplicationContext *ctx) override {
    auto *view = new QmlViewHost(u"ShortcutFormView", {{QStringLiteral("link"), m_prefill.link},
                                                       {QStringLiteral("name"), m_prefill.name},
                                                       {QStringLiteral("app"), m_prefill.app},
                                                       {QStringLiteral("shortcutIcon"), m_prefill.icon}});
    ctx->navigation->pushView(view);
    ctx->navigation->setNavigationTitle(title());
    ctx->navigation->setNavigationIcon(
        ImageURL::builtin(BuiltinIcon::Bolt).setBackgroundTint(SemanticColor::Purple));
  }

  CreateShortcutAction(Prefill prefill, const QString &title = tr("Create shortcut"),
                       const ImageURL &icon = ImageURL::builtin(BuiltinIcon::Link))
      : AbstractAction(title, icon), m_prefill(std::move(prefill)) {}

private:
  Prefill m_prefill;
};

/**
 * Submenu action to let the user select which app to open the shortcut
 * with. The list of available apps depends on the shortcut url.
 */
class OpenCompletedShortcutWithAction : public ListSubmenuAction {
public:
  OpenCompletedShortcutWithAction(const std::shared_ptr<Shortcut> &shortcut)
      : ListSubmenuAction(QCoreApplication::translate("OpenCompletedShortcutWithAction", "Open with..."),
                          BuiltinIcon::ArrowUp),
        m_shortcut(shortcut) {
    setShortcut(Keybind::OpenAction);
  }

  std::unique_ptr<ActionPanelState> buildState(ApplicationContext *ctx) const override {
    auto panel = std::make_unique<ActionPanelState>();
    auto section = panel->createSection();
    auto args = ctx->navigation->completionValues() |
                std::views::transform([](auto &&p) { return p.second; }) | std::ranges::to<std::vector>();
    auto expanded = expandShortcut(*m_shortcut, args);

    for (const auto &opener : ctx->services->appDb()->findOpeners(m_shortcut->url())) {
      section->addAction(new OpenAppAction(opener, opener->displayName(), {expanded}));
    }

    return panel;
  }

private:
  std::shared_ptr<Shortcut> m_shortcut;
};

class CopyShortcutAction : public AbstractAction {
  Q_DECLARE_TR_FUNCTIONS(CopyShortcutAction)

public:
  void execute(ApplicationContext *ctx) override {
    auto args = ctx->navigation->completionValues() |
                std::views::transform([](auto &&p) { return p.second; }) | std::ranges::to<std::vector>();
    auto expanded = expandShortcut(*m_shortcut, args);

    ctx->services->clipman()->copyText(expanded);
    ctx->navigation->showHud(tr("Copied to clipboard"));
  }

  CopyShortcutAction(const std::shared_ptr<Shortcut> &shortcut)
      : AbstractAction(tr("Copy shortcut"), BuiltinIcon::CopyClipboard), m_shortcut(shortcut) {}

private:
  std::shared_ptr<Shortcut> m_shortcut;
};
