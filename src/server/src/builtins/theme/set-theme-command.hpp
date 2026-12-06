#pragma once
#include "command/single-view-command-context.hpp"
#include "ui/image/url.hpp"
#include <QCoreApplication>

class SetThemeCommand : public BuiltinQmlViewCommand {
  QString viewComponent() const override { return QStringLiteral("SetThemeView"); }

  QString id() const override { return "set"; }
  QString name() const override { return QCoreApplication::translate("SetThemeCommand", "Set Theme"); }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Brush).setBackgroundTint(SemanticColor::Purple);
  }
};
