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
    readonly property bool inputSourceSwitching: Platform.supports("inputSourceSwitching")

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
            text: qsTr("Navigation")
            Layout.topMargin: 24
            Layout.bottomMargin: 10
        }

        SettingsGroup {
            SettingsRow {
                label: qsTr("Pop on backspace")
                description: qsTr("Pop back in navigation on backspace when no input is present.")
                SettingsToggle {
                    checked: root.model.popOnBackspace
                    onToggled: checked => root.model.popOnBackspace = checked
                }
            }

            SettingsRow {
                label: qsTr("Activate on single click")
                description: qsTr("Activate items with a single click instead of requiring a double click.")
                SettingsToggle {
                    checked: root.model.activateOnSingleClick
                    onToggled: checked => root.model.activateOnSingleClick = checked
                }
            }

            SettingsRow {
                label: qsTr("Wrap navigation")
                description: qsTr("Wrap around to the opposite end when moving past the first or last item.")
                SettingsToggle {
                    checked: root.model.wrapNavigation
                    onToggled: checked => root.model.wrapNavigation = checked
                }
            }

            SettingsRow {
                label: qsTr("Keybinding Scheme")
                description: Qt.platform.os === "osx" ? qsTr("Default uses the standard macOS keys (arrows, Ctrl+N/P); Vim uses Ctrl+J/K and Ctrl+H/L; Emacs uses Ctrl+N/P and Ctrl+Opt+B/F for navigation, plus Emacs editing in the search bar.") : qsTr("Default and Vim use Ctrl+J/K and Ctrl+H/L; Emacs uses Ctrl+N/P and Ctrl+Alt+B/F for navigation, plus Emacs editing in the search bar.")
                showSeparator: false
                SearchableDropdown {
                    width: parent.width
                    model: root.model.keybindingSchemeModel
                    currentItem: root.model.currentKeybindingScheme
                    onActivated: item => root.model.selectKeybindingScheme(item.id)
                }
            }
        }

        SettingsSectionLabel {
            text: qsTr("Input")
            Layout.topMargin: 24
            Layout.bottomMargin: 10
        }

        SettingsGroup {
            SettingsRow {
                label: qsTr("IME handling")
                description: qsTr("Include IME Preedit strings as part of search queries.")
                showSeparator: root.inputSourceSwitching
                SettingsToggle {
                    checked: root.model.considerPreedit
                    onToggled: checked => root.model.considerPreedit = checked
                }
            }

            SettingsRow {
                visible: root.inputSourceSwitching
                label: qsTr("Input source on open")
                description: qsTr("Automatically switch to a keyboard input source when opening the launcher.")
                showSeparator: root.model.hasInputSourceOnOpen
                SearchableDropdown {
                    width: parent.width
                    model: root.model.inputSourceModel
                    currentItem: root.model.currentInputSource
                    onActivated: item => root.model.selectInputSource(item.id)
                }
            }

            SettingsRow {
                visible: root.inputSourceSwitching && root.model.hasInputSourceOnOpen
                label: qsTr("Restore input source on close")
                description: qsTr("Restore the previous keyboard input source when closing the launcher.")
                showSeparator: false
                SettingsToggle {
                    checked: root.model.restoreInputSourceOnClose
                    onToggled: checked => root.model.restoreInputSourceOnClose = checked
                }
            }
        }

        SettingsSectionLabel {
            text: qsTr("Search")
            Layout.topMargin: 24
            Layout.bottomMargin: 10
        }

        SettingsGroup {
            SettingsRow {
                label: qsTr("Root file search")
                description: qsTr("Files are searched asynchronously, so if enabled you should expect a slight delay for file search results to show up.")
                SettingsToggle {
                    checked: root.model.searchFilesInRoot
                    onToggled: checked => root.model.searchFilesInRoot = checked
                }
            }

            SettingsRow {
                label: qsTr("Favicon Fetching")
                description: qsTr("The favicon provider used to load favicons where needed. Select 'None' to turn off favicon loading.")
                showSeparator: false
                SearchableDropdown {
                    width: parent.width
                    model: root.model.faviconServiceModel
                    currentItem: root.model.currentFaviconService
                    onActivated: item => root.model.selectFaviconService(item.id)
                }
            }
        }

        SettingsSectionLabel {
            text: qsTr("System")
            Layout.topMargin: 24
            Layout.bottomMargin: 10
        }

        SettingsGroup {
            SettingsRow {
                visible: Platform.supports("inputServer")
                label: qsTr("Input server")
                description: qsTr("Whether to spawn the input server at startup. This needs to be enabled in order to support snippets, paste to active window, and other features that require input monitoring or injection.")
                SettingsToggle {
                    checked: root.model.inputServerEnabled
                    onToggled: checked => root.model.inputServerEnabled = checked
                }
            }

            SettingsRow {
                label: qsTr("Tray icon")
                description: qsTr("Show the Vicinae icon in the system tray. You may need to restart Vicinae.")
                SettingsToggle {
                    checked: root.model.trayEnabled
                    onToggled: checked => root.model.trayEnabled = checked
                }
            }

            SettingsRow {
                label: qsTr("Update notice")
                description: qsTr("Show a notice in the launcher when an update is available.")
                showSeparator: false
                SettingsToggle {
                    checked: root.model.showUpdateNotice
                    onToggled: checked => root.model.showUpdateNotice = checked
                }
            }
        }

        SettingsSectionLabel {
            text: qsTr("Security")
            Layout.topMargin: 24
            Layout.bottomMargin: 10
        }

        SettingsGroup {
            SettingsRow {
                label: qsTr("Encrypt sensitive data")
                description: qsTr("Encrypt sensitive data at rest, such as clipboard history and internal databases (OAuth tokens, extension local storage, API keys). Note that some components, such as on-disk clipboard history, may not be retroactively affected when toggling this option. Turning on this option may ask you to unlock your keychain. Requires a restart in order to apply.")
                showSeparator: false
                SettingsToggle {
                    checked: root.model.encryptSensitiveData
                    onToggled: checked => root.model.encryptSensitiveData = checked
                }
            }
        }

        Item {
            Layout.preferredHeight: 24
        }
    }
}
