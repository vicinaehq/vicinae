#include "script/script-run.hpp"
#include "ui/views/view-utils.hpp"
#include "services/builtin-icon/builtin-icon.hpp"
#include "navigation-controller.hpp"
#include "script/script-output-tokenizer.hpp"
#include "script/script-process.hpp"
#include "service-registry.hpp"
#include "services/font-service/font-service.hpp"
#include "services/toast/toast-service.hpp"
#include "ui/views/qml-view-host.hpp"

static QString tokenToHtml(const QString &rawOutput) {
  ScriptOutputTokenizer tokenizer(rawOutput);
  const QString monoFamily = ServiceRegistry::instance()->fontService()->builtinMonoFontFamily();
  QString html;
  html.reserve(rawOutput.size() * 2);
  html += QStringLiteral(
              "<pre style=\"font-family:'%1',monospace; font-size:10.5pt; white-space:pre-wrap; margin:0;\">")
              .arg(monoFamily);

  bool inSpan = false;

  while (auto tok = tokenizer.next()) {
    if (tok->fmt) {
      if (inSpan) html += QStringLiteral("</span>");
      inSpan = false;

      if (!tok->fmt->reset) {
        QStringList styles;
        if (tok->fmt->fg) styles << QStringLiteral("color:%1").arg(tok->fmt->fg->name());
        if (tok->fmt->bg) styles << QStringLiteral("background:%1").arg(tok->fmt->bg->name());
        if (tok->fmt->italic) styles << QStringLiteral("font-style:italic");
        if (tok->fmt->underline) styles << QStringLiteral("text-decoration:underline");
        if (!styles.isEmpty()) {
          html += QStringLiteral("<span style=\"%1\">").arg(styles.join(';'));
          inSpan = true;
        }
      }
    }

    QString const escaped = tok->text.toHtmlEscaped();

    if (tok->url && QUrl(tok->text).isValid()) {
      html += QStringLiteral("<a href=\"%1\">%2</a>").arg(tok->text.toHtmlEscaped(), escaped);
    } else {
      html += escaped;
    }
  }

  if (inSpan) html += QStringLiteral("</span>");
  html += QStringLiteral("</pre>");
  return html;
}

QmlViewHost *ScriptRun::createView(ScriptProcess *process) {
  auto *view = new QmlViewHost(u"ScriptExecutorView");
  view->setViewProperty(QStringLiteral("run"), QVariant::fromValue(new ScriptRun(process, view)));
  return view;
}

ScriptRun::ScriptRun(ScriptProcess *process, QmlViewHost *view) : QObject(view), m_process(process) {
  process->setParent(this);
  connect(view, &QmlViewHost::aboutToPop, this, &ScriptRun::stopWithView);

  auto toastService = ServiceRegistry::instance()->toastService();

  connect(m_process, &QProcess::readyReadStandardOutput, this, [this]() {
    m_rawOutput.append(m_process->readAllStandardOutput());
    rebuildHtml();
  });
  connect(m_process, &QProcess::readyReadStandardError, this, [this]() {
    m_rawOutput.append(m_process->readAllStandardError());
    rebuildHtml();
  });
  connect(m_process, &QProcess::errorOccurred, this, [this, toastService]() {
    toastService->failure(tr("Script execution failed: %1").arg(m_process->errorString()));
  });
  connect(m_process, &QProcess::started, this,
          [this, toastService]() { m_startedAt = QDateTime::currentDateTime(); });
  connect(&m_toastUpdater, &QTimer::timeout, this, [this, toastService]() {
    if (!m_startedAt || m_exited) return;
    auto secs = m_startedAt->secsTo(QDateTime::currentDateTime());
    if (secs < 1) return;
    toastService->dynamic(tr("Running... (%1s ago)").arg(secs));
  });
  connect(m_process, &QProcess::finished, this, [this, toastService](int code) {
    auto ms = m_startedAt->msecsTo(QDateTime::currentDateTime());
    m_exited = true;
    m_toastUpdater.stop();
    toastService->clear();
    m_title = tr("Done in %1s (exit=%2)").arg(ms / 1e3).arg(code);
    emit runningChanged();
  });

  startProcess();
}

void ScriptRun::stopWithView() {
  auto toastService = ServiceRegistry::instance()->toastService();
  if (!m_exited && m_process->state() == QProcess::Running) {
    m_process->kill();
    toastService->failure(tr("Script process killed"));
  } else {
    toastService->clear();
  }
}

void ScriptRun::killProcess() {
  if (!m_exited && m_process->state() == QProcess::Running) {
    m_process->kill();
    ServiceRegistry::instance()->toastService()->failure(tr("Script process killed"));
  }
}

void ScriptRun::rerun() { startProcess(); }

void ScriptRun::startProcess() {
  auto toastService = ServiceRegistry::instance()->toastService();
  auto env = QProcessEnvironment::systemEnvironment();

  m_rawOutput.clear();
  m_html.clear();
  m_exited = false;
  m_startedAt.reset();
  emit outputChanged();
  emit runningChanged();

  env.insert("FORCE_COLOR", "1");
  m_process->setEnvironment(env.toStringList());
  m_process->start();
  toastService->dynamic(tr("Running..."));
  m_toastUpdater.setInterval(1000);
  m_toastUpdater.start();
}

void ScriptRun::rebuildHtml() {
  m_html = tokenToHtml(m_rawOutput);
  emit outputChanged();
}
