#pragma once
#include "builtins/vicinae/menu-bar-search-model.hpp"
#include "command/single-view-command-context.hpp"
#include "theme/colors.hpp"
#include <QCoreApplication>

class SearchMenuBarCommand : public BuiltinQmlViewCommand {
  QString viewComponent() const override { return QStringLiteral("SearchMenuBarView"); }

  Q_DECLARE_TR_FUNCTIONS(SearchMenuBarCommand)

  QString id() const override { return "search-menu-bar"; }
  QString name() const override { return tr("Search Menu Bar Items"); }
  QString description() const override {
    return tr("Search and run menu bar items of the frontmost application");
  }
  std::vector<QString> keywords() const override { return {"menu", "bar", "items"}; }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::AppWindowList).setBackgroundTint(Omnicast::ACCENT_COLOR);
  }
};
