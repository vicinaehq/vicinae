#pragma once
#include "command/command-database.hpp"
#include "command/single-view-command-context.hpp"
#include "vicinae.hpp"
#include "markdown-showcase-command.hpp"
#include <QCoreApplication>
#include "ui/image/command-icon.hpp"

class InternalExtension : public BuiltinCommandRepository {
  Q_DECLARE_TR_FUNCTIONS(InternalExtension)

  QString id() const override { return "internal"; }
  QString displayName() const override { return tr("Internal Commands"); }
  QString description() const override { return tr("Internal Commands"); }
  ImageURL iconUrl() const override { return CommandIcon::url("internal"); }

public:
  InternalExtension() { registerCommand<MarkdownShowcase>(); }
};
