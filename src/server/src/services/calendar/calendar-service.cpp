#include "services/calendar/calendar-service.hpp"
#include <QLocale>
#include <QRegularExpression>
#include <QUrl>
#include <algorithm>
#include <chrono>

namespace {

constexpr qsizetype kMaxNotesScanLength = 16 * 1024;

bool isAllowedMeetingHost(const QString &host) {
  static const QStringList kAllowedDomains = {
      QStringLiteral("meet.google.com"),     QStringLiteral("zoom.us"),
      QStringLiteral("teams.microsoft.com"), QStringLiteral("teams.live.com"),
      QStringLiteral("webex.com"),           QStringLiteral("whereby.com"),
      QStringLiteral("meet.jit.si"),         QStringLiteral("facetime.apple.com"),
  };

  const QString lower = host.toLower();
  for (const auto &domain : kAllowedDomains) {
    if (lower == domain || lower.endsWith(QChar('.') + domain)) return true;
  }
  return false;
}

} // namespace

CalendarService::CalendarService(std::unique_ptr<AbstractCalendarProvider> provider, bool enabled,
                                 QObject *parent)
    : QObject(parent), m_provider(std::move(provider)) {
  if (m_provider) {
    connect(m_provider.get(), &AbstractCalendarProvider::eventsChanged, this, [this]() {
      m_hadPermission = hasPermission();
      emit eventsChanged();
    });
  }

  using namespace std::chrono_literals;
  m_tickTimer.setInterval(60s);
  connect(&m_tickTimer, &QTimer::timeout, this, &CalendarService::onTick);

  m_refreshTimer.setInterval(15min);
  connect(&m_refreshTimer, &QTimer::timeout, this, [this]() {
    if (m_enabled && m_provider && m_provider->hasPermission()) { m_provider->refresh(); }
  });

  setEnabled(enabled);
}

void CalendarService::onTick() {
  if (!m_enabled || !m_provider) return;
  const bool permitted = m_provider->hasPermission();
  if (permitted) {
    if (!m_hadPermission) {
      m_hadPermission = true;
      m_provider->refresh();
    } else {
      emit eventsChanged();
    }
  } else {
    m_hadPermission = false;
  }
}

bool CalendarService::isSupported() const { return m_provider && m_provider->isSupported(); }

void CalendarService::setEnabled(bool enabled) {
  if (m_enabled == enabled) return;
  m_enabled = enabled;

  if (!isSupported()) return;

  if (m_enabled) {
    m_hadPermission = m_provider->hasPermission();
    m_tickTimer.start();
    m_refreshTimer.start();
    m_provider->requestPermissionAndRefresh();
  } else {
    m_hadPermission = false;
    m_tickTimer.stop();
    m_refreshTimer.stop();
    emit eventsChanged();
  }
}

bool CalendarService::hasPermission() const { return m_provider && m_provider->hasPermission(); }

void CalendarService::requestPermissionAndRefresh() {
  if (m_provider) m_provider->requestPermissionAndRefresh();
}

void CalendarService::refresh() {
  if (m_provider) m_provider->refresh();
}

std::vector<CalendarEvent> CalendarService::upcomingEvents(const CalendarQueryOptions &options) const {
  if (!m_enabled || !m_provider) return {};
  return m_provider->upcomingEvents(options);
}

void CalendarService::openInCalendarApp(const CalendarEvent &event) const {
  if (m_provider) m_provider->openInCalendarApp(event);
}

void CalendarService::openPermissionSettings() const {
  if (m_provider) m_provider->openPermissionSettings();
}

QString CalendarService::validateMeetingUrl(QString candidate) {
  while (!candidate.isEmpty()) {
    const QChar last = candidate.back();
    if (last == '.' || last == ',' || last == ';' || last == ':' || last == '!' || last == '?' ||
        last == ']' || last == '}' || last == '>' || last == ')') {
      candidate.chop(1);
    } else {
      break;
    }
  }

  for (const QChar c : candidate) {
    if (c.unicode() < 0x20 || c.unicode() == 0x7f) return {};
  }

  const QUrl url(candidate, QUrl::StrictMode);
  if (!url.isValid()) return {};
  if (url.scheme().compare(QStringLiteral("https"), Qt::CaseInsensitive) != 0) return {};
  if (!url.userInfo().isEmpty()) return {};
  if (const int port = url.port(); port != -1 && port != 443) return {};
  if (!isAllowedMeetingHost(url.host())) return {};
  return url.toString(QUrl::FullyEncoded);
}

QString CalendarService::extractMeetingUrl(const QString &urlStr, const QString &location,
                                           const QString &notes) {
  static const QRegularExpression kMeetingRe(
      QStringLiteral(
          R"(https://(?:[\w-]+\.)*(?:meet\.google\.com|zoom\.us|teams\.microsoft\.com|teams\.live\.com|webex\.com|whereby\.com|meet\.jit\.si|facetime\.apple\.com)/[^\s<>"'()]+)"),
      QRegularExpression::CaseInsensitiveOption);

  const QString clippedNotes = notes.size() > kMaxNotesScanLength ? notes.left(kMaxNotesScanLength) : notes;
  for (const auto &haystack : {urlStr, location, clippedNotes}) {
    if (haystack.isEmpty()) continue;
    auto it = kMeetingRe.globalMatch(haystack);
    while (it.hasNext()) {
      auto match = it.next();
      if (auto valid = validateMeetingUrl(match.captured(0)); !valid.isEmpty()) { return valid; }
    }
  }
  return {};
}

QString CalendarService::formatRelativeTime(const CalendarEvent &event, const QDateTime &now) {
  if (event.isAllDay) {
    auto days = now.date().daysTo(event.startTime.date());
    if (days <= 0) return QStringLiteral("All day");
    if (days == 1) return QStringLiteral("Tomorrow");
    return event.startTime.toString(QStringLiteral("ddd, MMM d"));
  }

  const qint64 secsUntilStart = now.secsTo(event.startTime);
  const qint64 secsUntilEnd = now.secsTo(event.endTime);

  if (secsUntilEnd <= 0) return QStringLiteral("Ended");

  if (secsUntilStart <= 0) {
    const qint64 minsLeft = std::max<qint64>(1, (secsUntilEnd + 59) / 60);
    if (minsLeft < 60) return QStringLiteral("Now (%1m left)").arg(minsLeft);
    return QStringLiteral("Now");
  }

  if (secsUntilStart < 60) return QStringLiteral("In <1m");

  const qint64 mins = (secsUntilStart + 30) / 60;
  if (mins < 60) return QStringLiteral("In %1m").arg(mins);

  const qint64 hours = mins / 60;
  const qint64 remMins = mins % 60;
  if (hours < 24 && event.startTime.date() == now.date()) {
    if (remMins == 0) return QStringLiteral("In %1h").arg(hours);
    return QStringLiteral("In %1h %2m").arg(hours).arg(remMins);
  }

  const auto timeStr = QLocale().toString(event.startTime.time(), QLocale::ShortFormat);
  if (now.date().daysTo(event.startTime.date()) == 1) { return QStringLiteral("Tomorrow %1").arg(timeStr); }

  return QStringLiteral("%1 %2").arg(event.startTime.toString(QStringLiteral("ddd")), timeStr);
}

QString CalendarService::formatTimeRange(const CalendarEvent &event) {
  if (event.isAllDay) return QStringLiteral("All day");
  QLocale loc;
  return QStringLiteral("%1 – %2")
      .arg(loc.toString(event.startTime.time(), QLocale::ShortFormat))
      .arg(loc.toString(event.endTime.time(), QLocale::ShortFormat));
}
