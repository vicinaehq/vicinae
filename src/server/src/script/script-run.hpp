#pragma once
#include <QtQml/qqmlregistration.h>
#include <QDateTime>
#include <QObject>
#include <QTimer>
#include <optional>

class QmlViewHost;
class ScriptProcess;

/**
 * What ScriptExecutorView shows of a script that prints its output in the launcher.
 */
class ScriptRun : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_UNCREATABLE("")
  Q_PROPERTY(QString outputHtml READ outputHtml NOTIFY outputChanged)
  Q_PROPERTY(bool running READ running NOTIFY runningChanged)
  Q_PROPERTY(QString title READ title NOTIFY runningChanged)

public:
  Q_INVOKABLE void killProcess();
  Q_INVOKABLE void rerun();

signals:
  void outputChanged();
  void runningChanged();

public:
  /// The view of that script running, ready to be pushed. Takes the process over.
  static QmlViewHost *createView(ScriptProcess *process);

  const QString &title() const { return m_title; }

  QString outputHtml() const { return m_html; }
  bool running() const { return !m_exited; }

private:
  ScriptRun(ScriptProcess *process, QmlViewHost *view);

  void startProcess();
  void rebuildHtml();
  void stopWithView();

  ScriptProcess *m_process;
  QString m_rawOutput;
  QString m_html;
  QString m_title;
  QTimer m_toastUpdater;
  std::optional<QDateTime> m_startedAt;
  bool m_exited = false;
};
