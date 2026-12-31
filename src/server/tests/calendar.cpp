#include <QSignalSpy>
#include <QTest>
#include "services/calendar/calendar-service.hpp"

namespace {

class FakeCalendarProvider : public AbstractCalendarProvider {
  Q_OBJECT

public:
  bool supported = true;
  bool permitted = true;
  int requestCount = 0;
  int refreshCount = 0;
  int openPermissionCount = 0;
  std::vector<CalendarEvent> events;

  bool isSupported() const override { return supported; }
  bool hasPermission() const override { return permitted; }
  void requestPermissionAndRefresh() override { ++requestCount; }
  void refresh() override { ++refreshCount; }
  std::vector<CalendarEvent> upcomingEvents(const CalendarQueryOptions &) const override { return events; }
  void openInCalendarApp(const CalendarEvent &) const override {}
  void openPermissionSettings() const override {
    ++const_cast<FakeCalendarProvider *>(this)->openPermissionCount;
  }

  void notifyChanged() { emit eventsChanged(); }
};

CalendarEvent makeTimedEvent(const QDateTime &start, const QDateTime &end) {
  CalendarEvent ev;
  ev.id = QStringLiteral("evt-1");
  ev.title = QStringLiteral("Standup");
  ev.startTime = start;
  ev.endTime = end;
  ev.isAllDay = false;
  return ev;
}

CalendarEvent makeAllDayEvent(const QDate &date) {
  CalendarEvent ev;
  ev.id = QStringLiteral("evt-allday");
  ev.title = QStringLiteral("Holiday");
  ev.startTime = QDateTime(date, QTime(0, 0, 0));
  ev.endTime = QDateTime(date, QTime(23, 59, 59));
  ev.isAllDay = true;
  return ev;
}

} // namespace

class CalendarServiceTest : public QObject {
  Q_OBJECT

private slots:
  void formatsRelativeTimeForAllDayEvents() {
    const QDateTime now(QDate(2026, 6, 15), QTime(10, 0, 0));

    QCOMPARE(CalendarService::formatRelativeTime(makeAllDayEvent(QDate(2026, 6, 15)), now),
             QStringLiteral("All day"));
    QCOMPARE(CalendarService::formatRelativeTime(makeAllDayEvent(QDate(2026, 6, 14)), now),
             QStringLiteral("All day"));
    QCOMPARE(CalendarService::formatRelativeTime(makeAllDayEvent(QDate(2026, 6, 16)), now),
             QStringLiteral("Tomorrow"));
    QCOMPARE(CalendarService::formatRelativeTime(makeAllDayEvent(QDate(2026, 6, 18)), now),
             QDateTime(QDate(2026, 6, 18), QTime(0, 0, 0)).toString(QStringLiteral("ddd, MMM d")));
  }

  void formatsRelativeTimeForTimedEvents() {
    const QDateTime now(QDate(2026, 6, 15), QTime(10, 0, 0));

    // Ended
    QCOMPARE(CalendarService::formatRelativeTime(makeTimedEvent(now.addSecs(-3600), now.addSecs(-1)), now),
             QStringLiteral("Ended"));

    // In progress (<60m left)
    QCOMPARE(CalendarService::formatRelativeTime(makeTimedEvent(now.addSecs(-600), now.addSecs(1200)), now),
             QStringLiteral("Now (20m left)"));

    // In progress (>=60m left)
    QCOMPARE(CalendarService::formatRelativeTime(makeTimedEvent(now.addSecs(-600), now.addSecs(4200)), now),
             QStringLiteral("Now"));

    // Starting in <1m
    QCOMPARE(CalendarService::formatRelativeTime(makeTimedEvent(now.addSecs(45), now.addSecs(1845)), now),
             QStringLiteral("In <1m"));

    // Starting in minutes
    QCOMPARE(CalendarService::formatRelativeTime(makeTimedEvent(now.addSecs(600), now.addSecs(2400)), now),
             QStringLiteral("In 10m"));

    // Starting in exact hours today
    QCOMPARE(CalendarService::formatRelativeTime(makeTimedEvent(now.addSecs(7200), now.addSecs(9000)), now),
             QStringLiteral("In 2h"));

    // Starting in hours and minutes today
    QCOMPARE(CalendarService::formatRelativeTime(makeTimedEvent(now.addSecs(5400), now.addSecs(7200)), now),
             QStringLiteral("In 1h 30m"));

    // Tomorrow timed event
    const QDateTime tomorrowStart(QDate(2026, 6, 16), QTime(9, 30, 0));
    const QString expectedTomorrow =
        QStringLiteral("Tomorrow %1").arg(QLocale().toString(tomorrowStart.time(), QLocale::ShortFormat));
    QCOMPARE(
        CalendarService::formatRelativeTime(makeTimedEvent(tomorrowStart, tomorrowStart.addSecs(1800)), now),
        expectedTomorrow);
  }

  void formatsTimeRange() {
    const QDateTime start(QDate(2026, 6, 15), QTime(14, 0, 0));
    const QDateTime end(QDate(2026, 6, 15), QTime(15, 0, 0));

    QCOMPARE(CalendarService::formatTimeRange(makeAllDayEvent(QDate(2026, 6, 15))),
             QStringLiteral("All day"));

    const QLocale loc;
    const QString expected = QStringLiteral("%1 – %2")
                                 .arg(loc.toString(start.time(), QLocale::ShortFormat))
                                 .arg(loc.toString(end.time(), QLocale::ShortFormat));
    QCOMPARE(CalendarService::formatTimeRange(makeTimedEvent(start, end)), expected);
  }

  void validatesAllowedMeetingUrls() {
    QCOMPARE(CalendarService::validateMeetingUrl(QStringLiteral("https://meet.google.com/abc-defg-hij")),
             QStringLiteral("https://meet.google.com/abc-defg-hij"));
    QCOMPARE(
        CalendarService::validateMeetingUrl(QStringLiteral("https://us02web.zoom.us/j/1234567890?pwd=abc")),
        QStringLiteral("https://us02web.zoom.us/j/1234567890?pwd=abc"));
    QCOMPARE(CalendarService::validateMeetingUrl(QStringLiteral("https://corp.east.webex.com/meet/alex")),
             QStringLiteral("https://corp.east.webex.com/meet/alex"));
    QCOMPARE(
        CalendarService::validateMeetingUrl(QStringLiteral("https://teams.microsoft.com/l/meetup-join/19")),
        QStringLiteral("https://teams.microsoft.com/l/meetup-join/19"));
    QCOMPARE(CalendarService::validateMeetingUrl(QStringLiteral("https://facetime.apple.com/join#v=1")),
             QStringLiteral("https://facetime.apple.com/join#v=1"));

    // Strips trailing punctuation
    QCOMPARE(CalendarService::validateMeetingUrl(QStringLiteral("https://meet.google.com/abc-defg-hij).")),
             QStringLiteral("https://meet.google.com/abc-defg-hij"));
  }

  void rejectsUnsafeMeetingUrls() {
    // Non-HTTPS schemes
    QVERIFY(
        CalendarService::validateMeetingUrl(QStringLiteral("http://meet.google.com/abc-defg-hij")).isEmpty());
    QVERIFY(CalendarService::validateMeetingUrl(QStringLiteral("javascript:alert(1)")).isEmpty());
    QVERIFY(CalendarService::validateMeetingUrl(QStringLiteral("file:///etc/passwd")).isEmpty());

    // Lookalike / spoofed hosts & userinfo
    QVERIFY(CalendarService::validateMeetingUrl(QStringLiteral("https://evilzoom.us/j/123")).isEmpty());
    QVERIFY(CalendarService::validateMeetingUrl(QStringLiteral("https://evil.com/zoom.us/j/123")).isEmpty());
    QVERIFY(CalendarService::validateMeetingUrl(QStringLiteral("https://zoom.us@evil.com/j/123")).isEmpty());
    QVERIFY(CalendarService::validateMeetingUrl(QStringLiteral("https://zoom.us:8443/j/123")).isEmpty());

    // Control characters
    QVERIFY(
        CalendarService::validateMeetingUrl(QStringLiteral("https://meet.google.com/abc\ndef")).isEmpty());
  }

  void extractsMeetingUrlWithPriorityAndNotesCap() {
    // URL field takes priority over location and notes
    QCOMPARE(CalendarService::extractMeetingUrl(QStringLiteral("https://meet.google.com/url-first"),
                                                QStringLiteral("https://zoom.us/j/loc-second"),
                                                QStringLiteral("https://meet.jit.si/notes-third")),
             QStringLiteral("https://meet.google.com/url-first"));

    // Falls back to location, then notes
    QCOMPARE(CalendarService::extractMeetingUrl(QString(), QStringLiteral("Join: https://zoom.us/j/123456."),
                                                QStringLiteral("https://meet.jit.si/notes")),
             QStringLiteral("https://zoom.us/j/123456"));

    // Respects 16 KB scan cap on notes
    const QString hugePrefix(17 * 1024, QChar('a'));
    QVERIFY(CalendarService::extractMeetingUrl(
                QString(), QString(), hugePrefix + QStringLiteral(" https://meet.google.com/too-far"))
                .isEmpty());
  }

  void serviceLifecycleAndNullProvider() {
    CalendarService unsupported(nullptr, true);
    QVERIFY(!unsupported.isSupported());
    QVERIFY(!unsupported.hasPermission());
    QVERIFY(unsupported.upcomingEvents().empty());

    auto provider = std::make_unique<FakeCalendarProvider>();
    auto *raw = provider.get();
    raw->events.push_back(makeAllDayEvent(QDate(2026, 6, 15)));

    CalendarService service(std::move(provider), false);
    QVERIFY(service.isSupported());
    QVERIFY(!service.isEnabled());
    QCOMPARE(raw->requestCount, 0);
    QVERIFY(service.upcomingEvents().empty());

    QSignalSpy spy(&service, &CalendarService::eventsChanged);
    service.setEnabled(true);
    QVERIFY(service.isEnabled());
    QCOMPARE(raw->requestCount, 1);
    QCOMPARE(service.upcomingEvents().size(), size_t{1});

    raw->notifyChanged();
    QCOMPARE(spy.count(), 1);

    service.openPermissionSettings();
    QCOMPARE(raw->openPermissionCount, 1);

    service.setEnabled(false);
    QVERIFY(!service.isEnabled());
    QVERIFY(service.upcomingEvents().empty());
    QCOMPARE(spy.count(), 2);
  }

  void refreshesImmediatelyWhenPermissionTransitionsToGranted() {
    auto provider = std::make_unique<FakeCalendarProvider>();
    auto *raw = provider.get();
    raw->permitted = false;

    CalendarService service(std::move(provider), true);
    QSignalSpy spy(&service, &CalendarService::eventsChanged);
    QCOMPARE(raw->refreshCount, 0);

    // Tick while still denied does nothing
    service.onTick();
    QCOMPARE(raw->refreshCount, 0);
    QCOMPARE(spy.count(), 0);

    // User grants permission in System Settings: next tick triggers refresh()
    raw->permitted = true;
    service.onTick();
    QCOMPARE(raw->refreshCount, 1);

    // Subsequent tick while already permitted only emits eventsChanged()
    service.onTick();
    QCOMPARE(raw->refreshCount, 1);
    QCOMPARE(spy.count(), 1);
  }
};

QTEST_GUILESS_MAIN(CalendarServiceTest)
#include "calendar.moc"
