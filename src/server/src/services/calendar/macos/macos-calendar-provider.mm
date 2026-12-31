#include "services/calendar/macos/macos-calendar-provider.hpp"
#include "services/calendar/calendar-service.hpp"
#include <AppKit/AppKit.h>
#include <EventKit/EventKit.h>
#include <Foundation/Foundation.h>
#include <QColor>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <dispatch/dispatch.h>
#include <mutex>

namespace {

QString nsToQString(NSString *str) {
  if (!str) return {};
  return QString::fromUtf8(str.UTF8String);
}

QString cgColorToHex(CGColorRef cgColor) {
  if (!cgColor) return {};
  NSColor *nsColor = [[NSColor colorWithCGColor:cgColor] colorUsingColorSpace:NSColorSpace.sRGBColorSpace];
  if (!nsColor) return {};
  const int r = static_cast<int>(std::lround(nsColor.redComponent * 255.0));
  const int g = static_cast<int>(std::lround(nsColor.greenComponent * 255.0));
  const int b = static_cast<int>(std::lround(nsColor.blueComponent * 255.0));
  return QColor(r, g, b).name(QColor::HexRgb);
}

bool isAuthorizedStatus(EKAuthorizationStatus status) { return status == EKAuthorizationStatusFullAccess; }

NSCharacterSet *rfc3986UnreservedCharacterSet() {
  static NSCharacterSet *set =
      [NSCharacterSet characterSetWithCharactersInString:
                          @"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~"];
  return set;
}

} // namespace

struct MacOSCalendarProvider::SharedState {
  std::atomic<bool> alive{true};
  mutable std::mutex mutex;
  std::vector<CalendarEvent> cachedEvents;
};

struct MacOSCalendarProvider::Impl {
  EKEventStore *store = nil;
  id observer = nil;
  dispatch_queue_t queue = nullptr;
};

MacOSCalendarProvider::MacOSCalendarProvider(QObject *parent)
    : AbstractCalendarProvider(parent), m_state(std::make_shared<SharedState>()),
      m_impl(std::make_unique<Impl>()) {
  m_impl->store = [[EKEventStore alloc] init];
  m_impl->queue = dispatch_queue_create("com.vicinae.calendar.eventkit", DISPATCH_QUEUE_SERIAL);

  using namespace std::chrono_literals;
  m_debounceTimer.setSingleShot(true);
  m_debounceTimer.setInterval(400ms);
  connect(&m_debounceTimer, &QTimer::timeout, this, &MacOSCalendarProvider::refresh);

  auto state = m_state;
  MacOSCalendarProvider *selfPtr = this;
  m_impl->observer =
      [[NSNotificationCenter defaultCenter] addObserverForName:EKEventStoreChangedNotification
                                                        object:m_impl->store
                                                         queue:NSOperationQueue.mainQueue
                                                    usingBlock:^(NSNotification *) {
                                                      if (!state->alive.load(std::memory_order_acquire))
                                                        return;
                                                      selfPtr->m_debounceTimer.start();
                                                    }];
}

MacOSCalendarProvider::~MacOSCalendarProvider() {
  m_state->alive.store(false, std::memory_order_release);
  m_debounceTimer.stop();
  if (m_impl && m_impl->observer) {
    [[NSNotificationCenter defaultCenter] removeObserver:m_impl->observer];
    m_impl->observer = nil;
  }
}

bool MacOSCalendarProvider::hasPermission() const {
  return isAuthorizedStatus([EKEventStore authorizationStatusForEntityType:EKEntityTypeEvent]);
}

void MacOSCalendarProvider::requestPermissionAndRefresh() {
  const auto status = [EKEventStore authorizationStatusForEntityType:EKEntityTypeEvent];
  if (isAuthorizedStatus(status)) {
    refresh();
    return;
  }
  if (status != EKAuthorizationStatusNotDetermined) {
    refresh(); // ensures any stale cache is cleared if permission was revoked
    return;
  }

  auto state = m_state;
  MacOSCalendarProvider *selfPtr = this;
  [m_impl->store requestFullAccessToEventsWithCompletion:^(BOOL granted, NSError *) {
    dispatch_async(dispatch_get_main_queue(), ^{
      if (!state->alive.load(std::memory_order_acquire)) return;
      if (granted) {
        selfPtr->refresh();
      } else {
        emit selfPtr->eventsChanged();
      }
    });
  }];
}

void MacOSCalendarProvider::refresh() {
  if (!m_impl || !m_impl->store) return;

  if (!hasPermission()) {
    bool hadEvents = false;
    {
      std::lock_guard lock(m_state->mutex);
      hadEvents = !m_state->cachedEvents.empty();
      m_state->cachedEvents.clear();
    }
    if (hadEvents) emit eventsChanged();
    return;
  }

  EKEventStore *store = m_impl->store;
  auto state = m_state;
  MacOSCalendarProvider *selfPtr = this;

  dispatch_async(m_impl->queue, ^{
    @autoreleasepool {
      if (!state->alive.load(std::memory_order_acquire)) return;

      NSDate *now = [NSDate date];
      NSDate *startDate = [now dateByAddingTimeInterval:-60 * 10];       // include recently started
      NSDate *endDate = [now dateByAddingTimeInterval:60 * 60 * 24 * 3]; // next 72 hours

      NSPredicate *pred = [store predicateForEventsWithStartDate:startDate endDate:endDate calendars:nil];
      NSArray<EKEvent *> *ekEvents = [store eventsMatchingPredicate:pred];

      std::vector<CalendarEvent> results;
      results.reserve(ekEvents.count);

      for (EKEvent *ev in ekEvents) {
        if (!ev.startDate || !ev.endDate) continue;
        if (ev.status == EKEventStatusCanceled) continue;

        BOOL declined = NO;
        for (EKParticipant *attendee in ev.attendees) {
          if (attendee.isCurrentUser && attendee.participantStatus == EKParticipantStatusDeclined) {
            declined = YES;
            break;
          }
        }
        if (declined) continue;
        if ([ev.endDate compare:now] == NSOrderedAscending) continue;

        CalendarEvent item;
        item.id = nsToQString(ev.eventIdentifier);
        item.title = nsToQString(ev.title);
        if (item.title.isEmpty()) item.title = QStringLiteral("(No title)");
        item.calendarName = ev.calendar ? nsToQString(ev.calendar.title) : QString();
        item.calendarColor = ev.calendar ? cgColorToHex(ev.calendar.CGColor) : QString();
        item.location = nsToQString(ev.location);
        item.isAllDay = ev.allDay;
        item.startTime =
            QDateTime::fromSecsSinceEpoch(static_cast<qint64>(ev.startDate.timeIntervalSince1970));
        item.endTime = QDateTime::fromSecsSinceEpoch(static_cast<qint64>(ev.endDate.timeIntervalSince1970));
        item.meetingUrl = CalendarService::extractMeetingUrl(
            ev.URL ? nsToQString(ev.URL.absoluteString) : QString(), item.location, nsToQString(ev.notes));
        results.push_back(std::move(item));
      }

      // Chronological by calendar date first; within the same date, timed meetings before all-day events
      std::sort(results.begin(), results.end(), [](const CalendarEvent &a, const CalendarEvent &b) {
        const auto dateA = a.startTime.date();
        const auto dateB = b.startTime.date();
        if (dateA != dateB) return dateA < dateB;
        if (a.isAllDay != b.isAllDay) return !a.isAllDay;
        if (a.startTime != b.startTime) return a.startTime < b.startTime;
        return a.title.compare(b.title, Qt::CaseInsensitive) < 0;
      });

      if (!state->alive.load(std::memory_order_acquire)) return;
      {
        std::lock_guard lock(state->mutex);
        state->cachedEvents = std::move(results);
      }

      dispatch_async(dispatch_get_main_queue(), ^{
        if (!state->alive.load(std::memory_order_acquire)) return;
        emit selfPtr->eventsChanged();
      });
    }
  });
}

std::vector<CalendarEvent> MacOSCalendarProvider::upcomingEvents(const CalendarQueryOptions &options) const {
  if (!hasPermission()) return {};
  const int maxCount = std::clamp(options.maxCount, 0, 20);
  if (maxCount == 0) return {};

  std::lock_guard lock(m_state->mutex);
  const auto now = QDateTime::currentDateTime();
  std::vector<CalendarEvent> out;
  out.reserve(static_cast<size_t>(maxCount));

  for (const auto &ev : m_state->cachedEvents) {
    if (ev.endTime <= now) continue;
    if (options.hideAllDay && ev.isAllDay) continue;
    bool excluded = false;
    for (const auto &ex : options.excludedCalendars) {
      if (ev.calendarName.compare(ex, Qt::CaseInsensitive) == 0) {
        excluded = true;
        break;
      }
    }
    if (excluded) continue;

    out.push_back(ev);
    if (static_cast<int>(out.size()) >= maxCount) break;
  }
  return out;
}

void MacOSCalendarProvider::openInCalendarApp(const CalendarEvent &event) const {
  @autoreleasepool {
    if (!event.id.isEmpty()) {
      const QByteArray utf8 = event.id.toUtf8();
      NSString *nsId = [[NSString alloc] initWithBytes:utf8.constData()
                                                length:static_cast<NSUInteger>(utf8.size())
                                              encoding:NSUTF8StringEncoding];
      if (nsId && nsId.length > 0) {
        NSString *encoded =
            [nsId stringByAddingPercentEncodingWithAllowedCharacters:rfc3986UnreservedCharacterSet()];
        if (encoded && encoded.length > 0) {
          if (event.startTime.isValid()) {
            const QByteArray dateUtf8 =
                event.startTime.toUTC().toString(QStringLiteral("yyyyMMdd'T'HHmmss'Z'")).toUtf8();
            NSString *nsDate = [[NSString alloc] initWithBytes:dateUtf8.constData()
                                                        length:static_cast<NSUInteger>(dateUtf8.size())
                                                      encoding:NSUTF8StringEncoding];
            if (nsDate && nsDate.length > 0) {
              NSURL *occUrl = [NSURL
                  URLWithString:[NSString stringWithFormat:@"ical://ekevent/%@/%@?method=show&options=more",
                                                           nsDate, encoded]];
              if (occUrl && [[NSWorkspace sharedWorkspace] openURL:occUrl]) { return; }
            }
          }
          NSURL *url = [NSURL URLWithString:[NSString stringWithFormat:@"ical://ekevent/%@", encoded]];
          if (url && [[NSWorkspace sharedWorkspace] openURL:url]) { return; }
        }
      }
    }
    NSURL *appUrl = [NSURL fileURLWithPath:@"/System/Applications/Calendar.app"];
    [[NSWorkspace sharedWorkspace] openURL:appUrl];
  }
}

void MacOSCalendarProvider::openPermissionSettings() const {
  @autoreleasepool {
    NSURL *url =
        [NSURL URLWithString:@"x-apple.systempreferences:com.apple.preference.security?Privacy_Calendars"];
    if (url) { [[NSWorkspace sharedWorkspace] openURL:url]; }
  }
}
