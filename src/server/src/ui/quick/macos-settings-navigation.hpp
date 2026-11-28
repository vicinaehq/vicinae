#pragma once

#include <QQuickItem>
#include <memory>

class MacOSSettingsNavigation : public QQuickItem {
  Q_OBJECT
  QML_ELEMENT
  Q_PROPERTY(bool canGoBack READ canGoBack WRITE setCanGoBack NOTIFY canGoBackChanged)
  Q_PROPERTY(bool canGoForward READ canGoForward WRITE setCanGoForward NOTIFY canGoForwardChanged)
  Q_PROPERTY(bool dark READ dark WRITE setDark NOTIFY darkChanged)

signals:
  void canGoBackChanged();
  void canGoForwardChanged();
  void darkChanged();
  void backRequested();
  void forwardRequested();

public:
  explicit MacOSSettingsNavigation(QQuickItem *parent = nullptr);
  ~MacOSSettingsNavigation() override;

  bool canGoBack() const { return m_canGoBack; }
  void setCanGoBack(bool value);
  bool canGoForward() const { return m_canGoForward; }
  void setCanGoForward(bool value);
  bool dark() const { return m_dark; }
  void setDark(bool value);
  void advanceFocus(bool backwards);

protected:
  void componentComplete() override;
  void updatePolish() override;
  void focusInEvent(QFocusEvent *event) override;
  bool eventFilter(QObject *object, QEvent *event) override;

private:
  void trackWindow(QQuickWindow *window);
  void synchronize();
  void alignWithContent();
  void detach();

  struct Native;
  std::unique_ptr<Native> m_native;
  bool m_canGoBack = false;
  bool m_canGoForward = false;
  bool m_dark = true;
};
