#pragma once
#include <QCoreApplication>
#include "command/command-database.hpp"
#include "builtins/shortcut/manage-shortcuts-view-host.hpp"
#include "ui/image/url.hpp"
#include "command/single-view-command-context.hpp"
#include "builtins/shortcut/shortcut-form-view-host.hpp"
#include "ui/image/command-icon.hpp"

namespace {
class CreateShortcutCommand : public BuiltinViewCommand<ShortcutFormViewHost> {
  QString id() const override { return "create"; }
  QString name() const override {
    return QCoreApplication::translate("CreateShortcutCommand", "Create Shortcut");
  }

  ImageURL iconUrl() const override { return CommandIcon::url("shortcuts-create"); }
};

class ManageShortcutsCommand : public BuiltinViewCommand<ManageShortcutsViewHost> {
  QString id() const override { return "manage"; }
  QString name() const override {
    return QCoreApplication::translate("ManageShortcutsCommand", "Manage Shortcuts");
  }
  ImageURL iconUrl() const override { return CommandIcon::url("shortcuts"); }
};
} // namespace

class ShortcutExtension : public BuiltinCommandRepository {
  QString id() const override { return "manage-shortcuts"; }
  QString displayName() const override {
    return QCoreApplication::translate("ShortcutExtension", "Manage Shortcuts");
  }
  ImageURL iconUrl() const override { return CommandIcon::url("shortcuts"); }

public:
  ShortcutExtension() {
    registerCommand<CreateShortcutCommand>();
    registerCommand<ManageShortcutsCommand>();
  }
};
