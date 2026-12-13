#pragma once

#include <QQuickItem>
#include <memory>

class MacOSChatToolbar : public QQuickItem {
  Q_OBJECT
  QML_ELEMENT
  Q_PROPERTY(bool dark READ dark WRITE setDark NOTIFY darkChanged)
  Q_PROPERTY(bool sidebarVisible READ sidebarVisible WRITE setSidebarVisible NOTIFY sidebarVisibleChanged)
  Q_PROPERTY(bool conversationEnabled READ conversationEnabled WRITE setConversationEnabled NOTIFY
                 conversationEnabledChanged)
  Q_PROPERTY(QRectF navigationRect READ navigationRect NOTIFY metricsChanged)
  Q_PROPERTY(QRectF actionsRect READ actionsRect NOTIFY metricsChanged)
  Q_PROPERTY(QQuickItem *searchAnchor READ searchAnchor CONSTANT)
  Q_PROPERTY(QQuickItem *actionsAnchor READ actionsAnchor CONSTANT)

signals:
  void darkChanged();
  void sidebarVisibleChanged();
  void conversationEnabledChanged();
  void metricsChanged();
  void toggleSidebarRequested();
  void searchRequested();
  void createRequested();
  void findRequested();
  void actionsRequested();

public:
  explicit MacOSChatToolbar(QQuickItem *parent = nullptr);
  ~MacOSChatToolbar() override;

  bool dark() const { return m_dark; }
  void setDark(bool value);
  bool sidebarVisible() const { return m_sidebarVisible; }
  void setSidebarVisible(bool value);
  bool conversationEnabled() const { return m_conversationEnabled; }
  void setConversationEnabled(bool value);
  QRectF navigationRect() const { return m_navigationRect; }
  QRectF actionsRect() const { return m_actionsRect; }
  QQuickItem *searchAnchor() const { return m_searchAnchor; }
  QQuickItem *actionsAnchor() const { return m_actionsAnchor; }
  void advanceFocus(int index, bool backwards);

protected:
  void componentComplete() override;
  void updatePolish() override;
  void focusInEvent(QFocusEvent *event) override;
  bool eventFilter(QObject *object, QEvent *event) override;

private:
  void trackWindow(QQuickWindow *window);
  void synchronize();
  void updateMetrics();
  void detach();

  struct Native;
  std::unique_ptr<Native> m_native;
  QQuickItem *m_searchAnchor;
  QQuickItem *m_actionsAnchor;
  QRectF m_navigationRect;
  QRectF m_actionsRect;
  bool m_dark = true;
  bool m_sidebarVisible = true;
  bool m_conversationEnabled = false;
};
