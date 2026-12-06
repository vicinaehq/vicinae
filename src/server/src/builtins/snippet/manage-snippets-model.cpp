#include "builtins/snippet/manage-snippets-model.hpp"
#include "services/builtin-icon/builtin-icon.hpp"
#include "keyboard/keybind.hpp"
#include "ui/bridges/snippets-bridge.hpp"
#include "ui/views/qml-view-host.hpp"
#include "service-registry.hpp"
#include "services/snippet/snippet-copy.hpp"
#include "services/snippet/snippet-service.hpp"
#include "services/toast/toast-service.hpp"
#include "utils/placeholder.hpp"
#include "services/app-service/app-service.hpp"
#include "ui/views/view-utils.hpp"
#include <QDateTime>
#include <ranges>
#include "services/snippet/snippet-expander.hpp"
#include <QVariantList>

namespace {

QmlViewHost *snippetFormView(const snippet::SerializedSnippet &snippet, SnippetsBridge::FormMode mode) {
  return new QmlViewHost(u"SnippetFormView",
                         {{QStringLiteral("source"), QVariant::fromValue(SnippetsBridge::toValue(snippet))},
                          {QStringLiteral("mode"), mode}});
}

} // namespace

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
    ctx->navigation->pushView(snippetFormView(item, SnippetsBridge::Edit));
  });

  auto duplicate =
      new StaticAction(tr("Duplicate snippet"), BuiltinIcon::Duplicate, [item](ApplicationContext *ctx) {
        ctx->navigation->pushView(snippetFormView(item, SnippetsBridge::Duplicate));
      });

  auto remove = new StaticAction(tr("Remove snippet"), BuiltinIcon::Trash, [item](ApplicationContext *ctx) {
    if (const auto result = ctx->services->snippetService()->removeSnippet(item.id); !result) {
      ctx->services->toastService()->failure(tr("Failed to remove snippet"));
    }
  });

  edit->setShortcut(Keybind::EditAction);
  duplicate->setShortcut(Keybind::DuplicateAction);
  remove->setShortcut(Keybind::RemoveAction);

  section->addAction(copy);
  section->addAction(edit);
  section->addAction(duplicate);
  section->addAction(remove);

  return panel;
}

void ManageSnippetsSection::initialize() {
  connect(scope().services()->snippetService(), &SnippetService::snippetsChanged, this,
          &ManageSnippetsSection::reload);
  connect(scope().appContext()->navigation.get(), &NavigationController::completionValuesChanged, this,
          [this]() { notifyDetailChanged(); });
  reload();
}

void ManageSnippetsSection::reload() {
  setItems(scope().services()->snippetService()->database()->snippets());
}

void ManageSnippetsSection::onSelected(int i) {
  const auto &snippet = at(i);
  const auto *text = std::get_if<snippet::TextSnippet>(&snippet.data);
  if (!text) {
    scope().destroyCurrentCompletion();
    return;
  }

  const auto parsed = PlaceholderString::parseSnippetText(text->text.c_str());
  ArgumentList args;
  for (const auto &arg : parsed.arguments()) {
    args.emplace_back(CommandArgument{
        .name = arg.name,
        .type = CommandArgument::Text,
        .placeholder = arg.name,
        .required = arg.defaultValue.isEmpty(),
    });
  }

  if (args.empty()) {
    scope().destroyCurrentCompletion();
  } else {
    scope().createCompletion(args, ImageURL(BuiltinIcon::TextInput));
  }
}

void ManageSnippetsSection::onSelectionCleared() { scope().destroyCurrentCompletion(); }

std::optional<ListItemDetail>
ManageSnippetsSection::displayDetail(const snippet::SerializedSnippet &snippet) const {
  QVariantList meta;

  const auto type = std::visit(overloads{[](const snippet::TextSnippet &) { return tr("Text"); },
                                         [](const snippet::FileSnippet &) { return tr("File"); }},
                               snippet.data);

  meta.append(QVariantMap{
      {QStringLiteral("label"), tr("Type")},
      {QStringLiteral("value"), type},
  });
  meta.append(QVariantMap{
      {QStringLiteral("label"), tr("Created at")},
      {QStringLiteral("value"), QDateTime::fromSecsSinceEpoch(snippet.createdAt).toString()},
  });

  if (snippet.updatedAt) {
    meta.append(QVariantMap{
        {QStringLiteral("label"), tr("Updated at")},
        {QStringLiteral("value"), QDateTime::fromSecsSinceEpoch(*snippet.updatedAt).toString()},
    });
  }

  if (snippet.expansion) {
    meta.append(QVariantMap{
        {QStringLiteral("label"), tr("Keyword")},
        {QStringLiteral("value"), QString::fromStdString(snippet.expansion->keyword)},
    });
  }

  if (snippet.voicePhrase) {
    meta.append(QVariantMap{
        {QStringLiteral("label"), tr("Voice phrase")},
        {QStringLiteral("value"), QString::fromStdString(*snippet.voicePhrase)},
    });
  }

  if (!snippet.apps.empty()) {
    const auto *appDb = scope().services()->appDb();
    QVariantList icons;
    icons.reserve(static_cast<qsizetype>(snippet.apps.size()));
    for (const auto &appId : snippet.apps) {
      const auto app = appDb->findById(QString::fromStdString(appId));
      icons.append(QVariantMap{
          {QStringLiteral("icon"), app ? qml::imageSourceFor(app->iconUrl()) : QString()},
          {QStringLiteral("tooltip"), app ? app->displayName() : QString::fromStdString(appId)},
      });
    }
    meta.append(QVariantMap{
        {QStringLiteral("type"), QStringLiteral("icons")},
        {QStringLiteral("label"), tr("Apps")},
        {QStringLiteral("icons"), icons},
    });
  }

  QString expanded;
  if (const auto *text = std::get_if<snippet::TextSnippet>(&snippet.data)) {
    const SnippetExpander expander(*scope().services()->appDb());
    const auto result =
        expander.expand(text->text.c_str(), scope().completionValues(), {.executeShell = false});
    expanded = result.parts | std::views::transform([](auto &&part) { return part.text; }) |
               std::views::join | std::ranges::to<QString>();
  }

  return ListItemDetail{.metadata = std::move(meta), .text = std::move(expanded)};
}

std::unique_ptr<ActionPanelState> ManageSnippetsSection::emptyActionPanel() const {
  auto panel = std::make_unique<ListActionPanelState>();
  auto *create = new StaticAction(tr("Create snippet"), BuiltinIcon::Plus, [](ApplicationContext *ctx) {
    ctx->navigation->pushView(new QmlViewHost(u"SnippetFormView"));
  });
  create->setPrimary(true);
  panel->createSection()->addAction(create);
  return panel;
}
