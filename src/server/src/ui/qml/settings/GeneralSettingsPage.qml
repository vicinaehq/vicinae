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
                label: qsTr("Close launcher")
                description: qsTr("When the launcher should close by itself.")
                // on Windows we always close on focus loss.
                visible: Qt.platform.os != "windows"
                SearchableDropdown {
                    width: parent.width
                    model: root.model.closeOnModel
                    currentItem: root.model.currentCloseOn
                    onActivated: item => root.model.selectCloseOn(item.id)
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
