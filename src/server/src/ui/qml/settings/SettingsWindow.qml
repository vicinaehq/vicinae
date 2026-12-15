pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Effects
import QtQuick.Layouts
import Vicinae

Window {
    id: root
    readonly property var extModel: Settings.extensionModel
    // Single source of truth for the built-in (non-extension) pages.
    readonly property var corePages: ({
            "general": {
                "title": qsTr("General"),
                "page": generalPage
            },
            "appearance": {
                "title": qsTr("Appearance"),
                "page": appearancePage
            },
            "widgets": {
                "title": qsTr("Widgets"),
                "page": widgetsPage
            },
            "keybindings": {
                "title": qsTr("Keybindings"),
                "page": shortcutsPage
            },
            "advanced": {
                "title": qsTr("Advanced"),
                "page": advancedPage
            },
            "about": {
                "title": qsTr("About"),
                "page": aboutPage
            }
        })
    readonly property var coreMeta: root.corePages[Settings.currentPage] ?? null
    readonly property bool isExtensionPage: root.coreMeta === null
    readonly property string topbarTitle: root.isExtensionPage ? root.extModel.selectedTitle : root.coreMeta.title
    readonly property var topbarIconSource: root.isExtensionPage ? root.extModel.selectedIconSource : ""

    property bool nativeChrome: false
    property real titlebarRightInset: 0
    property real headerHeight: 44
    property color sidebarSelectionFill: Theme.listItemSelectionBg
    property color sidebarSelectionText: Theme.listItemSelectionFg
    property color sidebarHoverFill: Config.withAlpha(Theme.listItemHoverBg, 1)
    readonly property list<Item> titlebarControls: [sidebar, headerAccessoryLoader, provenanceIcon, headerToggle]
    property Component headerAccessory: Component {
        SettingsNavButtons {}
    }
    readonly property int sidebarWidth: 240
    readonly property real sidebarTopPadding: Style.sidebarTopInset

    width: 980
    height: 680
    minimumWidth: 980
    minimumHeight: 600
    maximumWidth: 980
    visible: false
    color: "transparent"
    flags: Qt.Window | Qt.WindowTitleHint | Qt.WindowCloseButtonHint | Qt.WindowMinimizeButtonHint
    title: qsTr("Vicinae Settings")

    Shortcut {
        sequences: [StandardKey.Close, StandardKey.Quit]
        onActivated: root.close()
    }

    Rectangle {
        id: background
        anchors.fill: parent
        Keys.onEscapePressed: Settings.close()
        color: root.nativeChrome || root.titlebarRightInset > 0 ? "transparent" : Theme.background
        clip: true

        Rectangle {
            visible: root.titlebarRightInset > 0
            anchors.fill: parent
            anchors.topMargin: contentHeader.height
            color: Theme.background
        }

        Rectangle {
            visible: root.titlebarRightInset > 0
            width: parent.width - root.titlebarRightInset
            height: contentHeader.height
            color: Theme.background
        }

        Rectangle {
            visible: root.nativeChrome
            width: root.sidebarWidth
            height: parent.height
            color: Config.withAlpha(Theme.background, 0.8)
        }

        Rectangle {
            visible: root.nativeChrome
            x: root.sidebarWidth
            width: parent.width - x
            height: parent.height
            color: Theme.background
        }

        RowLayout {
            anchors.fill: parent
            spacing: 0

            Item {
                Layout.fillHeight: true
                Layout.preferredWidth: root.sidebarWidth

                SettingsSidebar {
                    id: sidebar
                    anchors.fill: parent
                    nativeSurface: root.nativeChrome
                    topInset: root.sidebarTopPadding
                    selectionFill: root.sidebarSelectionFill
                    selectionText: root.sidebarSelectionText
                    hoverFill: root.sidebarHoverFill
                }
            }

            ViciDivider {
                color: root.nativeChrome ? Config.withAlpha(Theme.foreground, 0.08) : Theme.divider
                vertical: true
                Layout.fillHeight: true
            }

            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true

                Item {
                    id: contentHeader
                    z: 1
                    anchors.top: parent.top
                    anchors.left: parent.left
                    anchors.right: parent.right
                    height: root.headerHeight

                    ShaderEffectSource {
                        id: headerBackdrop
                        visible: false
                        live: true
                        width: contentHeader.width - root.titlebarRightInset
                        height: contentHeader.height
                        sourceItem: pageLoader
                        sourceRect: Qt.rect(0, 0, width, height)
                    }

                    Rectangle {
                        anchors.fill: parent
                        anchors.rightMargin: root.titlebarRightInset
                        color: Theme.background
                    }

                    MultiEffect {
                        anchors.fill: parent
                        anchors.rightMargin: root.titlebarRightInset
                        source: headerBackdrop
                        blurEnabled: true
                        blur: 1.0
                        blurMax: 20
                    }

                    Rectangle {
                        anchors.fill: parent
                        anchors.rightMargin: root.titlebarRightInset
                        color: Qt.rgba(Theme.background.r, Theme.background.g, Theme.background.b, 0.4)
                    }

                    DragHandler {
                        enabled: root.nativeChrome
                        target: null
                        onActiveChanged: if (active)
                            root.startSystemMove()
                    }

                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: Math.max(16, (contentHeader.width - 720) / 2)
                        anchors.rightMargin: Math.max(16, (contentHeader.width - 720) / 2) + root.titlebarRightInset
                        anchors.topMargin: root.nativeChrome ? 9 : 0
                        opacity: !root.nativeChrome || root.active ? 1 : 0.55
                        Behavior on opacity {
                            NumberAnimation {
                                duration: 150
                            }
                        }
                        spacing: 12

                        Loader {
                            id: headerAccessoryLoader
                            active: root.headerAccessory !== null
                            visible: active
                            sourceComponent: root.headerAccessory
                            Layout.alignment: Qt.AlignVCenter
                        }

                        ViciImage {
                            visible: root.topbarIconSource !== ""
                            source: root.topbarIconSource
                            Layout.preferredWidth: 22
                            Layout.preferredHeight: 22
                            Layout.alignment: Qt.AlignVCenter
                        }

                        Text {
                            visible: root.topbarTitle !== ""
                            text: root.topbarTitle
                            color: Theme.foreground
                            font.pointSize: Theme.regularFontSize + 1
                            font.bold: true
                            elide: Text.ElideRight
                            Layout.maximumWidth: root.width * 0.5
                            Layout.alignment: Qt.AlignVCenter
                        }

                        ViciImage {
                            id: provenanceIcon
                            visible: {
                                const p = root.extModel.selectedProvenance;
                                return root.isExtensionPage && (p === "Raycast" || p === "Vicinae" || p === "Local");
                            }
                            source: {
                                const p = root.extModel.selectedProvenance;
                                if (p === "Raycast")
                                    return Img.icon(BuiltinIcon.Raycast).withFillColor(Theme.toastDanger);
                                if (p === "Vicinae")
                                    return Img.icon(BuiltinIcon.Vicinae).withFillColor(Theme.toastWarning);
                                if (p === "Local")
                                    return Img.icon(BuiltinIcon.Box).withFillColor(Theme.toastInfo);
                                return "";
                            }
                            Layout.preferredWidth: 16
                            Layout.preferredHeight: 16
                            Layout.alignment: Qt.AlignVCenter

                            HoverHandler {
                                id: provenanceHover
                            }

                            ViciToolTip {
                                text: {
                                    const p = root.extModel.selectedProvenance;
                                    if (p === "Raycast")
                                        return qsTr("Imported from Raycast");
                                    if (p === "Vicinae")
                                        return qsTr("From the Vicinae store");
                                    if (p === "Local")
                                        return qsTr("Locally installed extension");
                                    return "";
                                }
                                visible: provenanceHover.hovered && text !== ""
                            }
                        }

                        Item {
                            Layout.fillWidth: true
                        }

                        Item {
                            visible: root.isExtensionPage && root.extModel.selectedIsProvider
                            Layout.preferredWidth: visible ? headerToggle.implicitWidth : 0
                            Layout.preferredHeight: visible ? headerToggle.implicitHeight : 0
                            Layout.alignment: Qt.AlignVCenter

                            SettingsToggle {
                                id: headerToggle
                                visible: parent.visible
                                checked: root.extModel.selectedEnabled
                                onToggled: checked => root.extModel.setEnabled(root.extModel.selectedRow, checked)
                            }
                        }
                    }
                }

                Item {
                    anchors.fill: parent
                    anchors.topMargin: root.titlebarRightInset > 0 ? root.headerHeight : 0
                    clip: root.titlebarRightInset > 0

                    Loader {
                        id: pageLoader
                        anchors.fill: parent
                        anchors.topMargin: -parent.anchors.topMargin

                        Component.onCompleted: _loadPage(Settings.currentPage)

                        function _loadPage(page) {
                            active = false;
                            const meta = root.corePages[page] ?? null;
                            if (!meta)
                                Settings.extensionModel.selectProviderById(page);
                            sourceComponent = meta ? meta.page : extensionPage;
                            active = true;
                        }

                        Connections {
                            target: Settings
                            function onCurrentPageChanged() {
                                HoverActivation.reset();
                                pageLoader._loadPage(Settings.currentPage);
                            }
                        }
                    }
                }
            }
        }

        Item {
            visible: root.nativeChrome
            width: root.sidebarWidth
            height: root.sidebarTopPadding

            DragHandler {
                target: null
                onActiveChanged: if (active)
                    root.startSystemMove()
            }
        }
    }

    Component {
        id: generalPage
        GeneralSettingsPage {}
    }

    Component {
        id: appearancePage
        AppearanceSettingsPage {}
    }

    Component {
        id: shortcutsPage
        ShortcutsSettingsPage {}
    }

    Component {
        id: advancedPage
        AdvancedSettingsPage {}
    }

    Component {
        id: widgetsPage
        WidgetsSettingsPage {}
    }

    Component {
        id: aboutPage
        AboutSettingsPage {}
    }

    Component {
        id: extensionPage
        ExtensionSettingsPage {}
    }
}
