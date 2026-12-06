#pragma once
#include <QCoreApplication>
#include "builtins/clipboard/clipboard-preferences.hpp"
#include "command/typed-command.hpp"
#include "vicinae.hpp"

class ClipboardHistoryCommand : public TypedQmlViewCommand<ClipboardHistoryPreferences> {
  QString viewComponent() const override { return QStringLiteral("ClipboardHistoryView"); }

  Q_DECLARE_TR_FUNCTIONS(ClipboardHistoryCommand)
  QString id() const override { return "history"; }
  QString name() const override { return tr("Clipboard History"); }
  QString description() const override {
    return tr("Browse your clipboard's history, pin, edit and remove entries.");
  }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::CopyClipboard).setBackgroundTint(SemanticColor::Red);
  }
};
