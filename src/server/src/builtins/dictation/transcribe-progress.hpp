#pragma once
#include <QObject>
#include <QPointer>
#include <QtQml/qqmlregistration.h>
#include "services/dictation/dictation-session.hpp"
#include "ui/image/image-url.hpp"

class QmlViewHost;

/**
 * What TranscribeView shows of a dictation, in the launcher, where the HUD is not available.
 * It ends the dictation when its view goes away, and closes the view when the dictation is over.
 */
class TranscribeProgress : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_UNCREATABLE("")
  Q_PROPERTY(QString title READ title NOTIFY stateChanged)
  Q_PROPERTY(ImageUrl icon READ icon CONSTANT)
  Q_PROPERTY(float audioLevel READ audioLevel NOTIFY audioLevelChanged)
  Q_PROPERTY(QString elapsedTime READ elapsedTime NOTIFY elapsedTimeChanged)
  Q_PROPERTY(bool recording READ recording NOTIFY stateChanged)
  Q_PROPERTY(bool busy READ busy NOTIFY stateChanged)
  Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY stateChanged)

public:
  Q_INVOKABLE void stop();

signals:
  void audioLevelChanged();
  void elapsedTimeChanged();
  void stateChanged();

public:
  /// The view of that dictation, ready to be pushed.
  static QmlViewHost *createView(DictationSession *session);

  const QString &title() const { return m_title; }
  ImageUrl icon() const;
  float audioLevel() const { return m_session ? m_session->audioLevel() : 0.0f; }
  QString elapsedTime() const { return m_session ? m_session->elapsedTime() : QString(); }
  bool recording() const { return m_session && !busy() && m_session->isRecording(); }
  bool busy() const { return !m_session || m_session->transcribing() || m_session->rewriting(); }
  QString errorMessage() const { return m_session ? m_session->message() : QString(); }

private:
  TranscribeProgress(DictationSession *session, QmlViewHost *view);

  void refresh();
  void cancel();
  void leave();

  QPointer<DictationSession> m_session;
  QmlViewHost *m_view;
  QString m_title;
};
