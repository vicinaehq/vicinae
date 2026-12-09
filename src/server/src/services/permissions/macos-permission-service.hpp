#pragma once
#include <QtQml/qqmlregistration.h>
#include <QObject>
#include <QTimer>
#include <functional>

namespace vicinae::permissions {

bool probeFullDiskAccess();

enum class MicrophoneStatus { NotDetermined, Granted, Denied };

MicrophoneStatus microphoneStatus();
// Shows the system prompt. The callback runs on the main thread once the user answered.
void requestMicrophone(std::function<void(bool granted)> done);
void openMicrophoneSettings();

} // namespace vicinae::permissions

class MacosPermissionService : public QObject {
  Q_OBJECT
  QML_ANONYMOUS
  Q_PROPERTY(bool accessibilityGranted READ accessibilityGranted NOTIFY accessibilityGrantedChanged)
  Q_PROPERTY(bool fullDiskAccessGranted READ fullDiskAccessGranted NOTIFY fullDiskAccessGrantedChanged)
  Q_PROPERTY(bool notificationsGranted READ notificationsGranted NOTIFY notificationsGrantedChanged)
  Q_PROPERTY(bool notificationsSupported READ notificationsSupported CONSTANT)
  Q_PROPERTY(bool supported READ supported CONSTANT)

signals:
  void accessibilityGrantedChanged();
  void fullDiskAccessGrantedChanged();
  void notificationsGrantedChanged();

public:
  explicit MacosPermissionService(QObject *parent = nullptr);

  bool accessibilityGranted() const { return m_accessibilityGranted; }
  bool fullDiskAccessGranted() const { return m_fullDiskAccessGranted; }
  bool notificationsGranted() const { return m_notificationsGranted; }
  bool notificationsSupported() const { return m_notificationsSupported; }
  bool supported() const;

  void setWatching(bool value);

  Q_INVOKABLE void requestAccessibility();
  Q_INVOKABLE void requestFullDiskAccess();
  Q_INVOKABLE void requestNotifications();

private:
  void refresh();
  void refreshNotifications();

  QTimer m_pollTimer;
  bool m_accessibilityGranted = false;
  bool m_fullDiskAccessGranted = false;
  bool m_notificationsGranted = false;
  bool m_notificationsNotDetermined = false;
  bool m_notificationsSupported = false;
};
