#pragma once
#include "ui/image/url.hpp"
#include "command/single-view-command-context.hpp"
#include <QCoreApplication>

class ManageFallbackCommand : public BuiltinQmlViewCommand {
  QString viewComponent() const override { return QStringLiteral("ManageFallbackView"); }

  Q_DECLARE_TR_FUNCTIONS(ManageFallbackCommand)

  QString id() const override { return "manage-fallback"; }
  QString name() const override { return tr("Configure Fallback Commands"); }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Undo).setBackgroundTint(Omnicast::ACCENT_COLOR);
  }
  QString description() const override {
    return tr("Configure what commands are to be presented as fallback options when nothing matches the "
              "search in the root search.");
  }
};
