#pragma once
#include <QCoreApplication>
#include "command/command-database.hpp"
#include "ui/image/url.hpp"
#include "command/single-view-command-context.hpp"
#include "ui/views/qml-view-host.hpp"

namespace {
class CreateShortcutCommand : public BuiltinQmlViewCommand {
  QString viewComponent() const override { return QStringLiteral("ShortcutFormView"); }

  QString id() const override { return "create"; }
  QString name() const override {
    return QCoreApplication::translate("CreateShortcutCommand", "Create Shortcut");
  }

  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Bolt)
        .setBackgroundTint(SemanticColor::Purple)
        .setBadge(BuiltinIcon::Plus);
  }
};

class ManageShortcutsCommand : public BuiltinQmlViewCommand {
  QString viewComponent() const override { return QStringLiteral("ManageShortcutsView"); }

  QString id() const override { return "manage"; }
  QString name() const override {
    return QCoreApplication::translate("ManageShortcutsCommand", "Manage Shortcuts");
  }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Bolt).setBackgroundTint(SemanticColor::Purple);
  }
};
} // namespace

class ShortcutExtension : public BuiltinCommandRepository {
  QString id() const override { return "manage-shortcuts"; }
  QString displayName() const override {
    return QCoreApplication::translate("ShortcutExtension", "Manage Shortcuts");
  }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Bolt).setBackgroundTint(SemanticColor::Purple);
  }

public:
  ShortcutExtension() {
    registerCommand<CreateShortcutCommand>();
    registerCommand<ManageShortcutsCommand>();
  }
};
