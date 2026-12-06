#pragma once
#include <qcoreapplication.h>
#include "builtins/ai/ai.hpp"
#include "builtins/ai/ai-commands.hpp"
#include "builtins/ai/ai-commands-section.hpp"
#include "conversation-history-section.hpp"
#include "command/command-database.hpp"
#include "command/single-view-command-context.hpp"
#include "command/typed-command.hpp"
#include "services/ai/ai-preferences.hpp"
#include "services/builtin-icon/builtin-icon.hpp"
#include "theme/colors.hpp"
#include "ui/image/url.hpp"
#include "vicinae.hpp"

class QuickAICommand : public GuardedBuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(QuickAICommand)

  QString id() const override { return QuickAI::qs(QuickAI::COMMAND_ID); }
  QString name() const override { return tr("Quick AI"); }
  ImageURL iconUrl() const override { return QuickAI::ICON; }
  std::vector<QString> keywords() const override { return {"ask", "chat"}; }
  bool isFallback() const override { return true; }
  void execute(CommandController &controller) const override;
};

class AIChatCommand : public BuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(AIChatCommand)
  QString id() const override { return QStringLiteral("chat"); }
  QString name() const override { return tr("AI Chat"); }
  QString description() const override { return tr("Open your AI conversations in a dedicated window."); }
  std::vector<QString> keywords() const override { return {"chat", "conversation", "window"}; }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::SpeechBubbleActive).setBackgroundTint(QuickAI::COLOR);
  }
  void execute(CommandController &controller) const override;
};

class OpenLastChatCommand : public GuardedBuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(OpenLastChatCommand)
  QString id() const override { return QStringLiteral("last-chat"); }
  QString name() const override { return tr("Open Last AI Chat"); }
  QString description() const override { return tr("Pick up your most recent AI conversation."); }
  std::vector<QString> keywords() const override { return {"resume", "continue", "recent", "conversation"}; }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::SpeechBubbleActive)
        .setBackgroundTint(QuickAI::COLOR)
        .setBadge(BuiltinIcon::RotateAntiClockwise);
  }
  void execute(CommandController &controller) const override;
};

class ConversationHistoryCommand : public BuiltinQmlViewCommand {
  QString viewComponent() const override { return QStringLiteral("ConversationHistoryView"); }

  Q_DECLARE_TR_FUNCTIONS(ConversationHistoryCommand)
  QString id() const override { return QStringLiteral("conversations"); }
  QString name() const override { return tr("Browse AI Conversations"); }
  std::vector<QString> keywords() const override { return {"chat", "history"}; }
  QString description() const override { return tr("Reopen and continue previous AI conversations."); }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::SpeechBubble)
        .setBackgroundTint(QuickAI::COLOR)
        .setBadge(BuiltinIcon::MagnifyingGlass);
  }
};

class ManageAiCommandsCommand : public BuiltinQmlViewCommand {
  QString viewComponent() const override { return QStringLiteral("AiCommandsView"); }

  Q_DECLARE_TR_FUNCTIONS(ManageAiCommandsCommand)
  QString id() const override { return QStringLiteral("manage-commands"); }
  QString name() const override { return tr("Manage AI Commands"); }
  QString description() const override {
    return tr("Rewrite the selected text in any app with your own AI instructions.");
  }
  std::vector<QString> keywords() const override { return {"rewrite", "prompt", "selection"}; }
  ImageURL iconUrl() const override { return AiCommands::defaultIconUrl(); }
};

class CreateAiCommandCommand : public GuardedBuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(CreateAiCommandCommand)
  QString id() const override { return QStringLiteral("create-command"); }
  QString name() const override { return tr("Create AI Command"); }
  std::vector<QString> keywords() const override { return {"rewrite", "prompt", "selection"}; }
  ImageURL iconUrl() const override { return AiCommands::defaultIconUrl().setBadge(BuiltinIcon::Plus); }
  void execute(CommandController &controller) const override {
    AiCommands::openCreateForm(controller.context());
  }
};

class AiExtension : public TypedCommandRepository<AiPreferences> {
  Q_DECLARE_TR_FUNCTIONS(AiExtension)

  QString id() const override { return QuickAI::qs(QuickAI::REPOSITORY_ID); }
  QString displayName() const override { return tr("AI"); }
  ImageURL iconUrl() const override { return QuickAI::ICON; }
  void preferencesChanged(const AiPreferences &preferences) const override;

public:
  AiExtension() {
    registerCommand<QuickAICommand>();
    registerCommand<AIChatCommand>();
    registerCommand<OpenLastChatCommand>();
    registerCommand<ConversationHistoryCommand>();
    registerCommand<ManageAiCommandsCommand>();
    registerCommand<CreateAiCommandCommand>();
  }
};
