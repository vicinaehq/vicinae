#pragma once
#include <QObject>
#include <QPointer>
#include <QtQml/qqmlregistration.h>
#include <string>
#include "chat-session.hpp"

class BaseView;
class QmlViewHost;
class ServiceRegistry;

/**
 * A conversation held in the launcher (QuickAIView). It owns its view: push `view()`.
 */
class QuickChat : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_UNCREATABLE("")
  Q_PROPERTY(ChatSession *session READ session CONSTANT)
  Q_PROPERTY(bool opening READ opening NOTIFY openingChanged)

public:
  Q_INVOKABLE void openInWindow();

signals:
  void openingChanged();

public:
  static QuickChat *create(ServiceRegistry &services, QString initialQuery = {});
  static QuickChat *forLastConversation(ServiceRegistry &services);
  static void openConversation(BaseView *source, std::string id);

  ~QuickChat() override;

  QmlViewHost *view() const { return m_view; }
  ChatSession *session() const { return m_session; }
  void setInitialQuery(QString query) { m_initialQuery = std::move(query); }
  bool opening() const { return m_opening; }

private:
  QuickChat(QmlViewHost *view, ServiceRegistry &services, QString initialQuery);

  void load();
  void cancelOwnedSession();
  void openLastConversation();
  void setOpening(bool value);
  void leaveWithError(const QString &message);
  bool isCurrentView() const;

  QmlViewHost *m_view;
  QString m_initialQuery;
  QPointer<ChatSession> m_session;
  bool m_opening = false;
};
