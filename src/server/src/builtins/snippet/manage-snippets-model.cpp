#include "builtins/snippet/manage-snippets-model.hpp"
#include "services/builtin-icon/builtin-icon.hpp"
#include "keyboard/keybind.hpp"
#include "navigation-controller.hpp"
#include "builtins/snippet/snippet-form-view-host.hpp"
#include "service-registry.hpp"
#include "services/snippet/snippet-copy.hpp"
#include "services/snippet/snippet-service.hpp"
#include "services/toast/toast-service.hpp"
#include "ui/alert/alert.hpp"

QString ManageSnippetsSection::displayTitle(const snippet::SerializedSnippet &item) const {
  return QString::fromStdString(item.name);
}

std::optional<ImageURL> ManageSnippetsSection::displayIcon(const snippet::SerializedSnippet &item) const {
  const auto visitor = overloads{
      [](const snippet::TextSnippet &) { return ImageURL(BuiltinIcon::TextInput); },
      [](const auto &) { return ImageURL(BuiltinIcon::BlankDocument); },
  };
  return std::visit(visitor, item.data);
}

AccessoryList ManageSnippetsSection::displayAccessories(const snippet::SerializedSnippet &item) const {
  if (item.expansion) return {{.text = QString::fromStdString(item.expansion->keyword)}};
  return {};
}

std::unique_ptr<ActionPanelState>
ManageSnippetsSection::buildActionPanel(const snippet::SerializedSnippet &item) const {
  auto panel = std::make_unique<ListActionPanelState>();
  auto section = panel->createSection();

  auto copy =
      new StaticAction(tr("Copy to clipboard"), BuiltinIcon::CopyClipboard, [item](ApplicationContext *ctx) {
        auto clipman = ctx->services->clipman();
        if (SnippetCopy::copyToClipboard(item, ctx->navigation->completionValues(), *ctx->services->appDb(),
                                         *clipman)) {
          ctx->navigation->showHud(tr("Copied to clipboard"));
        } else {
          ctx->services->toastService()->failure(tr("Failed to copy to clipboard"));
        }
      });

  auto edit = new StaticAction(tr("Edit snippet"), BuiltinIcon::Pencil, [item](ApplicationContext *ctx) {
    ctx->navigation->pushView(new SnippetFormViewHost(item, SnippetFormViewHost::Mode::Edit));
  });

  auto duplicate =
      new StaticAction(tr("Duplicate snippet"), BuiltinIcon::Duplicate, [item](ApplicationContext *ctx) {
        ctx->navigation->pushView(new SnippetFormViewHost(item, SnippetFormViewHost::Mode::Duplicate));
      });

  auto remove =
      new StaticAction(tr("Remove snippet"), BuiltinIcon::Trash,
                       [id = item.id, name = QString::fromStdString(item.name)](ApplicationContext *ctx) {
                         auto alert = new CallbackAlertWidget();
                         alert->setTitle(tr("Remove “%1”?").arg(name));
                         alert->setMessage(tr("This snippet will be lost forever."));
                         alert->setConfirmText(tr("Remove"), SemanticColor::Red);
                         alert->setConfirmCallback([ctx, id]() {
                           if (!ctx->services->snippetService()->removeSnippet(id)) {
                             ctx->services->toastService()->failure(tr("Failed to remove snippet"));
                           }
                         });
                         ctx->navigation->setDialog(alert);
                       });

  edit->setShortcut(Keybind::EditAction);
  duplicate->setShortcut(Keybind::DuplicateAction);
  remove->setStyle(AbstractAction::Style::Danger);
  remove->setShortcut(Keybind::RemoveAction);

  section->addAction(copy);
  section->addAction(edit);
  section->addAction(duplicate);
  section->addAction(remove);

  return panel;
}
