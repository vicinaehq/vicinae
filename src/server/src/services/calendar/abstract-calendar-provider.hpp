#pragma once
#include <QDateTime>
#include <QObject>
#include <QString>
#include <QStringList>
#include <vector>

struct CalendarEvent {
  QString id;
  QString title;
  QString calendarName;
  QString calendarColor;
  QString location;
  QString meetingUrl;
  QDateTime startTime;
  QDateTime endTime;
  bool isAllDay = false;
};

struct CalendarQueryOptions {
  int maxCount = 3;
  bool hideAllDay = false;
  QStringList excludedCalendars;
};

class AbstractCalendarProvider : public QObject {
  Q_OBJECT

public:
  using QObject::QObject;
  ~AbstractCalendarProvider() override = default;

  virtual bool isSupported() const = 0;
  virtual bool hasPermission() const = 0;
  virtual void requestPermissionAndRefresh() = 0;
  virtual void refresh() = 0;
  virtual std::vector<CalendarEvent> upcomingEvents(const CalendarQueryOptions &options = {}) const = 0;
  virtual void openInCalendarApp(const CalendarEvent &event) const = 0;
  virtual void openPermissionSettings() const {}

signals:
  void eventsChanged();
};
