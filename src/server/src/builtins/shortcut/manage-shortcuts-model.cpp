#include "builtins/shortcut/manage-shortcuts-model.hpp"
#include <QGuiApplication>
#include "actions/shortcut-actions.hpp"
#include "keyboard/keybind.hpp"
#include "ui/views/view-utils.hpp"
#include "service-registry.hpp"
#include "services/shortcut/shortcut-service.hpp"
#include "services/app-service/app-service.hpp"
#include <QClipboard>
#include <QDateTime>
#include <QUuid>

QString ManageShortcutsSection::displayTitle(const std::shared_ptr<Shortcut> &item) const {
  return item->name();
}

std::optional<ImageURL> ManageShortcutsSection::displayIcon(const std::shared_ptr<Shortcut> &item) const {
  return item->icon();
}

std::unique_ptr<ActionPanelState>
ManageShortcutsSection::buildActionPanel(const std::shared_ptr<Shortcut> &item) const {
  auto panel = std::make_unique<ListActionPanelState>();
  auto mainSection = panel->createSection();
  auto manageSection = panel->createSection();
  auto dangerSection = panel->createSection();

  auto open = new OpenCompletedShortcutAction(item);
  auto openWith = new OpenCompletedShortcutWithAction(item);
  auto copy = new CopyShortcutAction(item);
  auto edit = new EditShortcutAction(item);
  auto duplicate = new DuplicateShortcutAction(item);
  auto remove = new RemoveShortcutAction(item);

  duplicate->setShortcut(Keybind::DuplicateAction);
  edit->setShortcut(Keybind::EditAction);
  remove->setShortcut(Keybind::RemoveAction);

  panel->setTitle(item->name());
  mainSection->addAction(open);
  mainSection->addAction(openWith);
  mainSection->addAction(copy);
  manageSection->addAction(edit);
  manageSection->addAction(duplicate);
  dangerSection->addAction(remove);

  return panel;
}

void ManageShortcutsSection::initialize() {
  auto *shortcuts = scope().services()->shortcuts();
  connect(shortcuts, &ShortcutService::shortcutSaved, this, &ManageShortcutsSection::reload);
  connect(shortcuts, &ShortcutService::shortcutUpdated, this, &ManageShortcutsSection::reload);
  connect(shortcuts, &ShortcutService::shortcutRemoved, this, &ManageShortcutsSection::reload);
  connect(scope().appContext()->navigation.get(), &NavigationController::completionValuesChanged, this,
          [this]() { notifyDetailChanged(); });
  reload();
}

void ManageShortcutsSection::reload() { setItems(scope().services()->shortcuts()->shortcuts()); }

void ManageShortcutsSection::onSelected(int i) {
  const auto &shortcut = at(i);
  ArgumentList args;
  args.reserve(shortcut->arguments().size());
  for (const auto &arg : shortcut->arguments()) {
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
    scope().createCompletion(args, shortcut->icon());
  }
}

void ManageShortcutsSection::onSelectionCleared() { scope().destroyCurrentCompletion(); }

std::optional<ListItemDetail>
ManageShortcutsSection::displayDetail(const std::shared_ptr<Shortcut> &shortcut) const {
  QVariantList meta;
  meta.append(QVariantMap{
      {QStringLiteral("label"), tr("Name")},
      {QStringLiteral("value"), shortcut->name()},
  });

  if (auto app =
          ShortcutService::resolveApp(*scope().services()->appDb(), shortcut->app(), shortcut->url())) {
    meta.append(QVariantMap{
        {QStringLiteral("label"), tr("Application")},
        {QStringLiteral("value"),
         shortcut->isDefaultApp() ? tr("%1 (Default)").arg(app->displayName()) : app->displayName()},
        {QStringLiteral("icon"), qml::imageSourceFor(app->iconUrl())},
    });
  }

  meta.append(QVariantMap{
      {QStringLiteral("label"), tr("Opened")},
      {QStringLiteral("value"), QString::number(shortcut->openCount())},
  });
  meta.append(QVariantMap{
      {QStringLiteral("label"), tr("Last Opened")},
      {QStringLiteral("value"), shortcut->lastOpenedAt()
                                    .transform([](const QDateTime &dt) { return dt.toString(); })
                                    .value_or(tr("Never"))},
  });
  meta.append(QVariantMap{
      {QStringLiteral("label"), tr("Created at")},
      {QStringLiteral("value"), shortcut->createdAt().toString()},
  });

  const auto values = scope().completionValues();
  QString expanded;
  std::size_t argumentIndex = 0;

  for (const auto &part : shortcut->parts()) {
    if (const auto *text = std::get_if<QString>(&part)) {
      expanded += *text;
    } else if (const auto *placeholder = std::get_if<Shortcut::ParsedPlaceholder>(&part)) {
      if (placeholder->id == "clipboard") {
        expanded += QGuiApplication::clipboard()->text();
      } else if (placeholder->id == "uuid") {
        expanded += QUuid::createUuid().toString(QUuid::StringFormat::WithoutBraces);
      } else if (placeholder->id != "selected" && argumentIndex < values.size()) {
        expanded += values.at(argumentIndex++).second;
      }
    }
  }

  return ListItemDetail{.metadata = std::move(meta), .text = std::move(expanded)};
}
