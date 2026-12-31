#pragma once
#include "services/calendar/abstract-calendar-provider.hpp"
#include <QTimer>
#include <memory>
#include <vector>

class MacOSCalendarProvider : public AbstractCalendarProvider {
  Q_OBJECT

public:
  explicit MacOSCalendarProvider(QObject *parent = nullptr);
  ~MacOSCalendarProvider() override;

  bool isSupported() const override { return true; }
  bool hasPermission() const override;
  void requestPermissionAndRefresh() override;
  void refresh() override;
  std::vector<CalendarEvent> upcomingEvents(const CalendarQueryOptions &options = {}) const override;
  void openInCalendarApp(const CalendarEvent &event) const override;
  void openPermissionSettings() const override;

private:
  struct SharedState;
  struct Impl;
  std::shared_ptr<SharedState> m_state;
  std::unique_ptr<Impl> m_impl;
  QTimer m_debounceTimer;
};
