#include "transcribe-progress.hpp"
#include "builtins/dictation/dictation.hpp"
#include "navigation-controller.hpp"
#include "ui/views/qml-view-host.hpp"

QmlViewHost *TranscribeProgress::createView(DictationSession *session) {
  auto *view = new QmlViewHost(u"TranscribeView");
  view->setViewProperty(QStringLiteral("transcription"),
                        QVariant::fromValue(new TranscribeProgress(session, view)));
  return view;
}

TranscribeProgress::TranscribeProgress(DictationSession *session, QmlViewHost *view)
    : QObject(view), m_session(session), m_view(view) {
  connect(session, &DictationSession::audioLevelChanged, this, &TranscribeProgress::audioLevelChanged);
  connect(session, &DictationSession::elapsedTimeChanged, this, &TranscribeProgress::elapsedTimeChanged);
  connect(session, &DictationSession::stateChanged, this, &TranscribeProgress::refresh);
  // the launcher has to give focus back for the text to reach the app
  connect(session, &DictationSession::delivering, this, [this] {
    auto *navigation = m_view->context()->navigation.get();
    leave();
    navigation->closeWindow();
  });
  connect(session, &DictationSession::finished, this, &TranscribeProgress::leave, Qt::QueuedConnection);
  connect(view, &QmlViewHost::aboutToPop, this, &TranscribeProgress::cancel);
  refresh();
}

ImageUrl TranscribeProgress::icon() const { return ImageUrl(Dictation::ICON); }

void TranscribeProgress::stop() {
  if (m_session) m_session->accept();
}

void TranscribeProgress::refresh() {
  if (m_session) {
    if (m_session->rewriting()) {
      m_title = tr("Rewriting");
    } else if (m_session->transcribing()) {
      m_title = tr("Transcribing");
    } else {
      m_title = tr("Recording");
    }
  }
  emit stateChanged();
}

void TranscribeProgress::cancel() {
  if (auto *session = m_session.data()) {
    m_session = nullptr;
    disconnect(session, nullptr, this, nullptr);
    session->cancel();
  }
}

void TranscribeProgress::leave() {
  // the session goes on without this view once it is delivering
  if (m_session) disconnect(m_session, nullptr, this, nullptr);
  m_session = nullptr;
  emit stateChanged();

  auto *navigation = m_view->context()->navigation.get();
  const auto *top = navigation->topState();
  if (top && top->sender == m_view) navigation->goBack();
}
