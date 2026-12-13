#pragma once

#include <QFuture>
#include <QObject>
#include <QTimer>
#include <QVariantList>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>
#include <optional>
#include <string>
#include <string_view>
#include "chat-conversation-model.hpp"
#include "chat-document-model.hpp"
#include "services/ai/agentic-loop.hpp"
#include "services/ai/ai-provider.hpp"
#include "services/ai/conversation-store.hpp"
#include "ui/quick/attachment-model.hpp"

class ServiceRegistry;

namespace AI {
class Service;
};

class ChatSession : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(ChatSession)
  QML_UNCREATABLE("")

  Q_PROPERTY(QString conversationId READ conversationId NOTIFY conversationChanged)
  Q_PROPERTY(QString title READ title NOTIFY conversationChanged)
  Q_PROPERTY(bool loading READ loading NOTIFY loadingChanged)
  Q_PROPERTY(QString draft READ draft WRITE setDraft NOTIFY draftChanged)
  Q_PROPERTY(DocumentModel *documentModel READ documentModel CONSTANT)
  Q_PROPERTY(bool streaming READ streaming NOTIFY streamingChanged)
  Q_PROPERTY(bool awaitingResponse READ awaitingResponse NOTIFY activityChanged)
  Q_PROPERTY(bool thinking READ thinking NOTIFY activityChanged)
  Q_PROPERTY(AttachmentModel *attachments READ attachments CONSTANT)
  Q_PROPERTY(bool canSend READ canSend NOTIFY attachmentStateChanged)
  Q_PROPERTY(QString attachmentMessage READ attachmentMessage NOTIFY attachmentStateChanged)
  Q_PROPERTY(bool needsModel READ needsModel NOTIFY attachmentStateChanged)
  Q_PROPERTY(QString modelLabel READ modelLabel NOTIFY modelChanged)
  Q_PROPERTY(ImageUrl modelIcon READ modelIcon NOTIFY modelChanged)
  Q_PROPERTY(QVariantList modelSelectorItems READ modelSelectorItems NOTIFY modelSelectorItemsChanged)
  Q_PROPERTY(QVariantMap modelSelectorCurrentItem READ modelSelectorCurrentItem NOTIFY
                 modelSelectorCurrentItemChanged)
  Q_PROPERTY(QVariant toolApproval READ toolApproval NOTIFY toolApprovalChanged)
  Q_PROPERTY(QVariantList reasoningItems READ reasoningItems NOTIFY reasoningChanged)
  Q_PROPERTY(QVariantMap currentReasoning READ currentReasoning NOTIFY reasoningChanged)
  Q_PROPERTY(bool supportsFastMode READ supportsFastMode NOTIFY fastModeChanged)
  Q_PROPERTY(bool fastMode READ fastMode NOTIFY fastModeChanged)
  Q_PROPERTY(QString fastModeWarning READ fastModeWarning NOTIFY fastModeChanged)

public:
  Q_INVOKABLE bool send(const QString &text);
  Q_INVOKABLE void cancel();
  Q_INVOKABLE void toggleTool(quint64 id) { m_exchanges.toggleTool(id); }
  Q_INVOKABLE void toggleToolGroup(quint64 id) { m_exchanges.toggleToolGroup(id); }
  Q_INVOKABLE void selectModel(const QString &compositeId);
  Q_INVOKABLE void selectReasoning(const QString &value);
  Q_INVOKABLE void toggleFastMode();
  Q_INVOKABLE void approveTool(bool always);
  Q_INVOKABLE void declineTool();

signals:
  void conversationLoaded();
  void loadFailed(const QString &message);
  void conversationChanged();
  void loadingChanged();
  void draftChanged();
  void attachmentStateChanged();
  void toolApprovalChanged();
  void streamingChanged();
  void activityChanged();
  void modelChanged();
  void modelSelectorItemsChanged();
  void modelSelectorCurrentItemChanged();
  void reasoningChanged();
  void fastModeChanged();

public:
  explicit ChatSession(ServiceRegistry &services, QObject *parent = nullptr);
  ~ChatSession() override;
  void load(std::string id);
  void setInitialModel(std::string_view model, std::optional<std::string> effort, AI::ServiceTier tier);

  QString conversationId() const {
    return m_conversation ? QString::fromStdString(m_conversation->id) : QString{};
  }
  QString title() const {
    return m_conversation ? QString::fromStdString(m_conversation->title) : tr("New chat");
  }
  bool loading() const { return m_loading; }
  QString draft() const { return m_draft; }
  void setDraft(const QString &text) {
    if (m_draft == text) return;
    m_draft = text;
    emit draftChanged();
  }

  DocumentModel *documentModel() { return &m_document; }
  bool streaming() const { return m_agent && m_agent->running(); }
  bool awaitingResponse() const;
  bool thinking() const { return streaming() && m_agent->activity() == AI::ResponseActivity::Thinking; }
  AttachmentModel *attachments() { return &m_attachments; }
  bool canSend() const;
  QString attachmentMessage() const;
  bool needsModel() const;
  QString modelLabel() const { return m_modelLabel; }
  ImageUrl modelIcon() const { return m_modelIcon; }
  QVariantList modelSelectorItems() const { return m_modelSelectorItems; }
  QVariantMap modelSelectorCurrentItem() const { return m_modelSelectorCurrentItem; }

  QVariant toolApproval() const;
  QVariantList reasoningItems() const { return m_reasoningItems; }
  QVariantMap currentReasoning() const { return m_currentReasoning; }
  bool supportsFastMode() const { return m_modelOptions && m_modelOptions->supportsFastMode; }
  bool fastMode() const { return m_serviceTier == AI::ServiceTier::Fast; }
  QString fastModeWarning() const { return m_fastModeWarning; }

private:
  void initialize();
  std::optional<QFuture<AI::Result<void>>> saveTurn();
  void generateTitle();
  ChatConversationModel::Tool toolItem(const AI::Agent::ToolCall &call) const;
  void restoreConversation(AI::Conversation conversation);
  void restoreNextTurn();
  void finishLoading();
  QVariantList attachmentItems(const std::vector<AI::ConversationAttachment> &attachments) const;
  QVariantMap resourceItem(const AI::ResourcePart &resource) const;

  ServiceRegistry &m_services;
  AI::ConversationStore *m_store = nullptr;
  std::optional<AI::ConversationInfo> m_conversation;
  std::optional<AI::ConversationTurn> m_turn;
  std::optional<AI::Conversation> m_restoring;
  std::vector<AI::Agent::Message> m_restoredMessages;
  std::vector<AI::Agent::ToolCall> m_restoredCalls;
  std::size_t m_messageOffset = 0;
  std::size_t m_callOffset = 0;
  std::size_t m_restoreIndex = 0;
  int m_turnCount = 0;
  bool m_loading = false;
  bool m_removed = false;

  void sendQuery(const std::string &query);
  bool needsVision() const;
  bool modelSupports(AI::Capability capability) const;
  void rebuildModelSelectorItems();
  void refreshModelOptions();

  AI::Service *m_aiService = nullptr;
  AI::Agent *m_agent = nullptr;
  AttachmentModel m_attachments;
  ChatConversationModel m_exchanges;
  ChatDocumentModel m_document{&m_exchanges};

  QString m_draft;
  QString m_modelLabel;
  ImageUrl m_modelIcon;

  // A title doesn't need the conversation's model when its provider has a cheaper one to offer.
  std::optional<AI::ModelRef> titleModel() const;

  std::optional<AI::ModelRef> m_selectedModel;
  // Picking a model makes it the default for new chats, unless the session was given a specific one.
  QVariantList m_modelSelectorItems;
  QVariantMap m_modelSelectorCurrentItem;
  QVariantList m_reasoningItems;
  QVariantMap m_currentReasoning;
  std::optional<AI::ModelRef> m_optionsModel;
  std::optional<std::string> m_reasoningEffort;
  AI::ServiceTier m_serviceTier = AI::ServiceTier::Standard;
  bool m_presetModelOptions = false;
  std::optional<AI::ModelOptions> m_modelOptions;
  QString m_fastModeWarning;
};
