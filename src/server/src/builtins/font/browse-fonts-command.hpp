#pragma once
#include "command/single-view-command-context.hpp"
#include <QCoreApplication>

class BrowseFontsCommand : public BuiltinQmlViewCommand {
  QString viewComponent() const override { return QStringLiteral("BrowseFontsView"); }

  QString id() const override { return "browse"; }
  QString name() const override { return QCoreApplication::translate("BrowseFontsCommand", "Search Fonts"); };
  std::vector<QString> keywords() const override { return {"browse fonts"}; }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Text).setBackgroundTint(SemanticColor::Orange);
  }
};
