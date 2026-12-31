#pragma once
#include "services/calendar/abstract-calendar-provider.hpp"
#include <QObject>
#include <QTimer>
#include <memory>
#include <vector>

class CalendarService : public QObject {
  Q_OBJECT

public:
  explicit CalendarService(std::unique_ptr<AbstractCalendarProvider> provider, bool enabled = false,
                           QObject *parent = nullptr);

  bool isSupported() const;
  bool isEnabled() const { return m_enabled; }
  void setEnabled(bool enabled);
  bool hasPermission() const;
  void requestPermissionAndRefresh();
  void refresh();
  std::vector<CalendarEvent> upcomingEvents(const CalendarQueryOptions &options = {}) const;
  void openInCalendarApp(const CalendarEvent &event) const;
  void openPermissionSettings() const;

  static QString formatRelativeTime(const CalendarEvent &event,
                                    const QDateTime &now = QDateTime::currentDateTime());
  static QString formatTimeRange(const CalendarEvent &event);
  static QString validateMeetingUrl(QString candidate);
  static QString extractMeetingUrl(const QString &urlStr, const QString &location, const QString &notes);

signals:
  void eventsChanged();

private:
  friend class CalendarServiceTest;
  void onTick();

  std::unique_ptr<AbstractCalendarProvider> m_provider;
  QTimer m_tickTimer;
  QTimer m_refreshTimer;
  bool m_enabled = false;
  bool m_hadPermission = false;
};
