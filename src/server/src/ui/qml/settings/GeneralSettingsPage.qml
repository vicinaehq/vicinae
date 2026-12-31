pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Vicinae

Flickable {
    id: root
    contentWidth: width
    contentHeight: outer.implicitHeight
    clip: true
    boundsBehavior: Flickable.StopAtBounds
    topMargin: Style.contentTopInset
    Component.onCompleted: contentY = -topMargin

    readonly property GeneralSettingsModel model: Settings.generalModel

    ViciWheelHandler {
        target: root
    }

    ScrollBar.vertical: ViciScrollBar {
        topPadding: Style.contentTopInset
        bottomPadding: 16
        policy: root.contentHeight > root.height ? ScrollBar.AsNeeded : ScrollBar.AlwaysOff
    }

    ColumnLayout {
        id: outer
        anchors.horizontalCenter: parent.horizontalCenter
        width: Math.min(root.width - 32, 720)
        spacing: 0

        SettingsSectionLabel {
            text: qsTr("Behavior")
            Layout.topMargin: 24
            Layout.bottomMargin: 10
        }

        SettingsGroup {
            SettingsRow {
                visible: Platform.supports("globalShortcuts")
                label: qsTr("Launcher hotkey")
                description: qsTr("Global shortcut to toggle the Vicinae launcher.")
                ShortcutField {
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    bordered: false
                    shortcutId: GlobalShortcuts.toggleId
                    shortcut: root.model.toggleShortcut
                    onAccepted: shortcut => root.model.toggleShortcut = shortcut
                    onCleared: root.model.toggleShortcut = ""
                }
            }

            SettingsRow {
                label: qsTr("Close on focus loss")
                // on Windows we always do that.
                visible: Qt.platform.os != "windows"
                SettingsToggle {
                    checked: root.model.closeOnFocusLoss
                    onToggled: checked => root.model.closeOnFocusLoss = checked
                }
            }

            SettingsRow {
                label: qsTr("Close on Escape")
                description: qsTr("Pressing Escape closes the launcher instead of navigating one view back.")
                SettingsToggle {
                    checked: root.model.closeOnEscape
                    onToggled: checked => root.model.closeOnEscape = checked
                }
            }

            SettingsRow {
                label: qsTr("Pop to root search")
                description: qsTr("How long the launcher must stay closed before it resets to root search.")
                showSeparator: false
                SearchableDropdown {
                    width: parent.width
                    model: root.model.popToRootModel
                    currentItem: root.model.currentPopToRoot
                    onActivated: item => root.model.selectPopToRoot(item.id)
                }
            }
        }

        SettingsSectionLabel {
            visible: root.model.calendarSupported
            text: qsTr("Calendar")
            Layout.topMargin: 24
            Layout.bottomMargin: 10
        }

        SettingsGroup {
            visible: root.model.calendarSupported

            SettingsRow {
                label: qsTr("Show upcoming events in root search")
                description: qsTr("Display an Up Next section with your upcoming macOS Calendar events when the search bar is empty.")
                SettingsToggle {
                    checked: root.model.calendarShowInRoot
                    onToggled: checked => root.model.calendarShowInRoot = checked
                }
            }

            SettingsRow {
                visible: root.model.calendarShowInRoot && !root.model.calendarHasPermission
                label: qsTr("Calendar access required")
                description: qsTr("Grant Vicinae permission to read your calendars in macOS Privacy & Security settings.")
                ViciButton {
                    width: parent.width
                    text: qsTr("Open System Settings")
                    variant: "secondary"
                    radius: 8
                    onClicked: root.model.openCalendarPermissions()
                }
            }

            SettingsRow {
                label: qsTr("Max upcoming events")
                description: qsTr("Number of upcoming events to preview in root search (1–20).")
                enabled: root.model.calendarShowInRoot
                opacity: enabled ? 1 : 0.4
                FormTextInput {
                    width: parent.width
                    releaseFocusOnAccept: true
                    text: root.model.calendarMaxEvents
                    placeholder: qsTr("e.g. 3")
                    onAccepted: root.model.calendarMaxEvents = text
                    onEditingChanged: {
                        if (!editing)
                            root.model.calendarMaxEvents = text;
                    }
                }
            }

            SettingsRow {
                label: qsTr("Hide all-day events")
                description: qsTr("Exclude all-day events from the Up Next root search preview.")
                enabled: root.model.calendarShowInRoot
                opacity: enabled ? 1 : 0.4
                SettingsToggle {
                    checked: root.model.calendarHideAllDay
                    onToggled: checked => root.model.calendarHideAllDay = checked
                }
            }

            SettingsRow {
                label: qsTr("Excluded calendars")
                description: qsTr("Comma-separated calendar names to hide from Up Next (e.g. Birthdays, Holidays).")
                showSeparator: false
                enabled: root.model.calendarShowInRoot
                opacity: enabled ? 1 : 0.4
                FormTextInput {
                    width: parent.width
                    releaseFocusOnAccept: true
                    text: root.model.calendarExcludedCalendars
                    placeholder: qsTr("e.g. Birthdays, Holidays")
                    onAccepted: root.model.calendarExcludedCalendars = text
                    onEditingChanged: {
                        if (!editing)
                            root.model.calendarExcludedCalendars = text;
                    }
                }
            }
        }

        SettingsSectionLabel {
            text: qsTr("Language")
            Layout.topMargin: 24
            Layout.bottomMargin: 10
        }

        SettingsGroup {
            SettingsRow {
                label: qsTr("Language")
                description: qsTr("Requires restarting Vicinae to take effect.")
                showSeparator: false
                SearchableDropdown {
                    width: parent.width
                    model: root.model.languageModel
                    currentItem: root.model.currentLanguage
                    onActivated: item => root.model.selectLanguage(item.id)
                }
            }
        }

        SettingsSectionLabel {
            text: qsTr("Privacy")
            Layout.topMargin: 24
            Layout.bottomMargin: 10
        }

        SettingsGroup {
            SettingsRow {
                label: qsTr("Basic usage statistics")
                description: qsTr("Send basic system and vicinae installation information on startup to help improve Vicinae.")
                showSeparator: false
                SettingsToggle {
                    checked: root.model.telemetrySystemInfo
                    onToggled: checked => root.model.telemetrySystemInfo = checked
                }
            }
        }

        Item {
            Layout.preferredHeight: 24
        }
    }
}
