#pragma once
#include "builtins/theme/theme-view-host.hpp"
#include "command/single-view-command-context.hpp"
#include "ui/image/url.hpp"
#include <QCoreApplication>
#include "ui/image/command-icon.hpp"

class SetThemeCommand : public BuiltinViewCommand<ThemeViewHost> {
  QString id() const override { return "set"; }
  QString name() const override { return QCoreApplication::translate("SetThemeCommand", "Set Theme"); }
  ImageURL iconUrl() const override { return CommandIcon::url("theme"); }
};
