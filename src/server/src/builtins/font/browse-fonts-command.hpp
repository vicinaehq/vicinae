#pragma once
#include "builtins/font/font-browser-view-host.hpp"
#include "command/single-view-command-context.hpp"
#include <QCoreApplication>
#include "ui/image/command-icon.hpp"

class BrowseFontsCommand : public BuiltinViewCommand<FontBrowserViewHost> {
  QString id() const override { return "browse"; }
  QString name() const override { return QCoreApplication::translate("BrowseFontsCommand", "Search Fonts"); };
  std::vector<QString> keywords() const override { return {"browse fonts"}; }
  ImageURL iconUrl() const override { return CommandIcon::url("fonts"); }
};
