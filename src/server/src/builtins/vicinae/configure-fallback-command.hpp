#pragma once
#include "ui/image/url.hpp"
#include "command/single-view-command-context.hpp"
#include "builtins/vicinae/manage-fallback-view-host.hpp"
#include <QCoreApplication>
#include "ui/image/command-icon.hpp"

class ManageFallbackCommand : public BuiltinViewCommand<ManageFallbackViewHost> {
  Q_DECLARE_TR_FUNCTIONS(ManageFallbackCommand)

  QString id() const override { return "manage-fallback"; }
  QString name() const override { return tr("Configure Fallback Commands"); }
  ImageURL iconUrl() const override { return CommandIcon::url("vicinae-fallback"); }
  QString description() const override {
    return tr("Configure what commands are to be presented as fallback options when nothing matches the "
              "search in the root search.");
  }
};
