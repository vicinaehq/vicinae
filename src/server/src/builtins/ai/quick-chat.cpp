#include "quick-chat.hpp"
#include <utility>
#include "builtins/ai/ai.hpp"
#include "navigation-controller.hpp"
#include "service-registry.hpp"
#include "services/ai/conversation-store.hpp"
#include "services/toast/toast-service.hpp"
#include "ui/windows/chat-window-controller.hpp"
#include "ui/views/qml-view-host.hpp"
#include "vicinae.hpp"

QuickChat::QuickChat(QmlViewHost *view, ServiceRegistry &services, QString initialQuery)
    : QObject(view), m_view(view), m_initialQuery(std::move(initialQuery)),
      m_session(new ChatSession(services, this)) {
  connect(view, &QmlViewHost::loaded, this, &QuickChat::load);
  connect(view, &QmlViewHost::aboutToPop, this, &QuickChat::cancelOwnedSession);
}

QuickChat::~QuickChat() { cancelOwnedSession(); }

QuickChat *QuickChat::create(ServiceRegistry &services, QString initialQuery) {
  auto *view = new QmlViewHost(u"QuickAIView");
  auto *chat = new QuickChat(view, services, std::move(initialQuery));
  view->setViewProperty(QStringLiteral("chat"), QVariant::fromValue(chat));
  return chat;
}

void QuickChat::cancelOwnedSession() {
  if (m_session && m_session->parent() == this) m_session->cancel();
}

bool QuickChat::isCurrentView() const {
  const auto *top = m_view->context()->navigation->topState();
  return top && top->sender == m_view;
}

void QuickChat::openConversation(BaseView *source, std::string id) {
  if (source->isLoading()) return;
  auto *chat = source->context()->chat.get();
  if (const auto *session = chat->session(); session && session->conversationId().toStdString() == id) {
    chat->show();
    source->context()->navigation->closeWindow();
    return;
  }

  auto *quick = create(*source->context()->services);
  auto *view = quick->view();
  view->setParent(source);
  source->setLoading(true);
  connect(quick->session(), &ChatSession::conversationLoaded, source, [source, view] {
    source->setLoading(false);
    auto *navigation = source->context()->navigation.get();
    const auto *state = navigation->topState();
    if (!state || state->sender != source) {
      view->deleteLater();
      return;
    }
    view->setParent(nullptr);
    navigation->pushView(view);
  });
  connect(quick->session(), &ChatSession::loadFailed, source, [source, view](const QString &message) {
    source->setLoading(false);
    source->context()->services->toastService()->failure(message);
    view->deleteLater();
  });
  quick->session()->load(std::move(id));
}

void QuickChat::load() {
  if (m_opening) {
    openLastConversation();
    return;
  }
  if (!m_initialQuery.isEmpty() && !m_session->send(m_initialQuery)) m_session->setDraft(m_initialQuery);
}

QuickChat *QuickChat::forLastConversation(ServiceRegistry &services) {
  auto *chat = create(services);
  chat->m_opening = true;
  return chat;
}

void QuickChat::openLastConversation() {
  auto *ctx = m_view->context();
  ctx->services->conversations()->list().then(
      this, [this, ctx](AI::Result<std::vector<AI::ConversationInfo>> result) {
        setOpening(false);
        if (!isCurrentView()) return;

        if (!result) {
          leaveWithError(tr("Could not load conversations."));
          return;
        }

        if (result->empty()) {
          ctx->navigation->activateEntrypoint(
              EntrypointId{std::string(QuickAI::REPOSITORY_ID), std::string(QuickAI::COMMAND_ID)});
          return;
        }

        auto id = std::move(result->front().id);
        auto *chat = ctx->chat.get();

        // The chat window may be streaming this conversation, a second copy would diverge from it.
        if (const auto *session = chat->session(); session && session->conversationId().toStdString() == id) {
          chat->show();
          ctx->navigation->popCurrentView();
          ctx->navigation->closeWindow();
          return;
        }

        connect(m_session, &ChatSession::loadFailed, this, &QuickChat::leaveWithError);
        m_session->load(std::move(id));
      });
}

void QuickChat::setOpening(bool value) {
  if (std::exchange(m_opening, value) != value) emit openingChanged();
}

void QuickChat::leaveWithError(const QString &message) {
  auto *ctx = m_view->context();
  ctx->services->toastService()->failure(message);
  if (isCurrentView()) ctx->navigation->popCurrentView();
}

void QuickChat::openInWindow() {
  auto *ctx = m_view->context();
  ctx->chat->show(m_session);
  ctx->navigation->popCurrentView();
  ctx->navigation->closeWindow();
}
