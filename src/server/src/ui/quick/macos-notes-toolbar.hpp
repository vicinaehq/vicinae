#pragma once

#include <QQuickItem>
#include <memory>

class MacOSNotesToolbar : public QQuickItem {
  Q_OBJECT
  QML_ELEMENT
  Q_PROPERTY(bool dark READ dark WRITE setDark NOTIFY darkChanged)
  Q_PROPERTY(int viewMode READ viewMode WRITE setViewMode NOTIFY viewModeChanged)
  Q_PROPERTY(bool actionsEnabled READ actionsEnabled WRITE setActionsEnabled NOTIFY actionsEnabledChanged)

signals:
  void darkChanged();
  void viewModeChanged();
  void actionsEnabledChanged();
  void findRequested();
  void createRequested();
  void viewModeRequested(int mode);
  void actionsRequested();

public:
  explicit MacOSNotesToolbar(QQuickItem *parent = nullptr);
  ~MacOSNotesToolbar() override;

  bool dark() const { return m_dark; }
  void setDark(bool value);
  int viewMode() const { return m_viewMode; }
  void setViewMode(int value);
  bool actionsEnabled() const { return m_actionsEnabled; }
  void setActionsEnabled(bool value);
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
  bool m_dark = true;
  int m_viewMode = 0;
  bool m_actionsEnabled = true;
};
