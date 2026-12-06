#pragma once
#include "command/single-view-command-context.hpp"

class RootCommand : public BuiltinQmlViewCommand {
  QString viewComponent() const override { return QStringLiteral("RootSearchView"); }

  QString id() const override { return "root"; }
  QString name() const override { return ""; }
  ImageURL iconUrl() const override { return ImageURL::builtin(BuiltinIcon::Vicinae); }
  QString navigationTitle() const override { return QString(); }
};
