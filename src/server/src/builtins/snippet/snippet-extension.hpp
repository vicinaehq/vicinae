#pragma once
#include <QCoreApplication>
#include <string>
#include "command/preference-schema.hpp"
#include "command/typed-command.hpp"
#include "services/snippet/snippet-service.hpp"
#include "ui/image/url.hpp"
#include "create-snippet-command.hpp"
#include "manage-snippets-command.hpp"

struct SnippetPreferences {
  bool enabled = true;
  bool undo = true;
#ifdef Q_OS_LINUX
  std::string layout;
#endif
#if defined(Q_OS_LINUX) || defined(Q_OS_MACOS)
  int prePasteDelay = SnippetService::DEFAULT_PRE_PASTE_DELAY_MS;
  int keyDelay = SnippetService::DEFAULT_KEY_DELAY_US / 1000;
#endif
};

template <> struct PreferenceSchema<SnippetPreferences> {
  Q_DECLARE_TR_FUNCTIONS(SnippetPreferences)
public:
  PreferenceMeta enabled{
      .title = tr("Expansion"),
      .description = tr("Enable automatic snippet expansion when triggers are typed"),
  };
  PreferenceMeta undo{
      .title = tr("Undo"),
      .description = tr("Press backspace immediately after expansion to undo and restore the trigger text"),
  };
#ifdef Q_OS_LINUX
  PreferenceMeta layout{
      .title = tr("Keyboard layout"),
      .description =
          tr(R"(XKB layout used for trigger detection (e.g. "us", "fr"). Leave empty for system default.)"),
      .required = false,
  };
#endif
#if defined(Q_OS_LINUX) || defined(Q_OS_MACOS)
  PreferenceMeta prePasteDelay{
      .title = tr("Pre-paste delay (ms)"),
      .description = tr("Delay between deleting the trigger and injecting paste. Increase if expansions "
                        "paste empty or out of order in slow apps."),
      .required = false,
  };
  PreferenceMeta keyDelay{
      .title = tr("Key injection delay (ms)"),
      .description = tr("Delay between injected key events. Increase if expansions drop characters "
                        "when deleting triggers or moving the cursor."),
      .required = false,
  };
#endif
};

class SnippetExtension : public TypedCommandRepository<SnippetPreferences> {
  Q_DECLARE_TR_FUNCTIONS(SnippetExtension)
  QString id() const override { return "snippets"; }
  QString displayName() const override { return tr("Snippets"); }
  QString description() const override { return tr("Text expansion and snippet management"); }
  ImageURL iconUrl() const override {
    return ImageURL(BuiltinIcon::Snippets).setBackgroundTint(SemanticColor::Orange);
  }

  void initialized(const SnippetPreferences &preferences) const override;
  void preferencesChanged(const SnippetPreferences &preferences) const override;

public:
  SnippetExtension() {
    registerCommand<CreateSnippetCommand>();
    registerCommand<ManageSnippetsCommand>();
  }
};
