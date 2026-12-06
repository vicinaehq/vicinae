pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import Vicinae

ViewPage {
    id: root

    required property StoreDetail detail

    title: detail.navigationTitle
    icon: detail.navigationIcon
    loading: !detail.isReady
    searchInteractive: false

    readonly property var _alert: root.detail.alert ?? ({})
    readonly property bool _hasAlert: Object.keys(_alert).length > 0

    readonly property var platformIcons: ({
            "linux": BuiltinIcon.Linux,
            "macOS": BuiltinIcon.Apple,
            "macOS ": BuiltinIcon.Apple,
            "Windows": BuiltinIcon.Windows11,
            "windows": BuiltinIcon.Windows11
        })

    component TextLink: RowLayout {
        id: textLink
        property string label: ""
        property string url: ""

        spacing: 4

        Text {
            text: parent.label
            color: linkHover.hovered ? Theme.accent : Theme.foreground
            font.pointSize: Theme.regularFontSize
        }

        ViciImage {
            Layout.preferredWidth: 14
            Layout.preferredHeight: 14
            source: Img.icon(BuiltinIcon.ArrowNe).withFillColor(linkHover.hovered ? Theme.accent : Theme.textMuted)
        }

        HoverHandler {
            id: linkHover
            cursorShape: Qt.PointingHandCursor
        }

        TapHandler {
            onTapped: root.detail.openUrl(textLink.url)
        }
    }

    component SidebarLabel: Text {
        color: Theme.textMuted
        font.pointSize: Theme.smallerFontSize
    }

    ScrollViewport {
        id: viewport
        anchors.fill: parent
        flickable: detailFlickable

        Flickable {
            id: detailFlickable
            anchors.fill: parent
            contentWidth: width
            contentHeight: content.implicitHeight
            clip: true
            flickableDirection: Flickable.VerticalFlick
            boundsBehavior: Flickable.StopAtBounds
            visible: root.detail.isReady

            ViciWheelHandler {
                target: detailFlickable
            }

            ColumnLayout {
                id: content
                width: parent.width
                spacing: 0

                RowLayout {
                    Layout.fillWidth: true
                    Layout.margins: 25
                    spacing: 20

                    ViciImage {
                        Layout.preferredWidth: 64
                        Layout.preferredHeight: 64
                        Layout.alignment: Qt.AlignTop
                        source: root.detail.iconSource
                    }

                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 4

                        Text {
                            text: root.detail.title
                            color: Theme.foreground
                            font.pointSize: Theme.regularFontSize + 4
                            font.bold: true
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }

                        RowLayout {
                            spacing: 10

                            RowLayout {
                                spacing: 6

                                ViciImage {
                                    Layout.preferredWidth: 16
                                    Layout.preferredHeight: 16
                                    source: root.detail.authorAvatar
                                }

                                Text {
                                    text: root.detail.authorName
                                    color: Theme.textMuted
                                    font.pointSize: Theme.smallerFontSize
                                }
                            }

                            ContentDivider {
                                Layout.preferredWidth: 1
                                Layout.preferredHeight: 14
                                vertical: true
                                fallbackColor: Theme.divider
                            }

                            RowLayout {
                                spacing: 4

                                ViciImage {
                                    Layout.preferredWidth: 14
                                    Layout.preferredHeight: 14
                                    source: Img.icon(BuiltinIcon.ArrowDownCircle).withFillColor(Theme.textMuted)
                                }

                                Text {
                                    text: root.detail.downloadCount
                                    color: Theme.textMuted
                                    font.pointSize: Theme.smallerFontSize
                                }
                            }

                            Repeater {
                                model: root.detail.platforms

                                Row {
                                    id: platformRow
                                    required property string modelData
                                    required property int index
                                    spacing: 0
                                    visible: root.platformIcons[platformRow.modelData] !== undefined

                                    ContentDivider {
                                        visible: platformRow.index === 0
                                        width: 1
                                        height: 14
                                        vertical: true
                                        fallbackColor: Theme.divider
                                        anchors.verticalCenter: parent.verticalCenter
                                    }

                                    Item {
                                        width: platformRow.index === 0 ? 10 : 5
                                        height: 1
                                    }

                                    ViciImage {
                                        width: 14
                                        height: 14
                                        anchors.verticalCenter: parent.verticalCenter
                                        source: {
                                            const icon = root.platformIcons[platformRow.modelData];
                                            return icon === undefined ? null : Img.icon(icon).withFillColor(Theme.textMuted);
                                        }
                                    }
                                }
                            }

                            Item {
                                Layout.fillWidth: true
                            }
                        }
                    }

                    Rectangle {
                        visible: root.detail.isInstalled
                        Layout.alignment: Qt.AlignTop
                        Layout.preferredHeight: 30
                        implicitWidth: badgeLayout.implicitWidth + 16
                        radius: 6
                        color: Qt.rgba(Theme.toastSuccess.r, Theme.toastSuccess.g, Theme.toastSuccess.b, 0.15)

                        RowLayout {
                            id: badgeLayout
                            anchors.centerIn: parent
                            spacing: 6

                            ViciImage {
                                Layout.preferredWidth: 14
                                Layout.preferredHeight: 14
                                source: Img.icon(BuiltinIcon.CheckCircle).withFillColor(Theme.toastSuccess)
                            }

                            Text {
                                text: qsTr("Installed")
                                color: Theme.toastSuccess
                                font.pointSize: Theme.smallerFontSize
                                font.bold: true
                            }
                        }
                    }
                }

                ContentDivider {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 1
                    fallbackColor: Theme.divider
                }

                Rectangle {
                    id: alertBox
                    visible: root._hasAlert
                    Layout.fillWidth: true
                    Layout.margins: 20
                    Layout.bottomMargin: 0
                    implicitHeight: alertContent.implicitHeight + 20
                    radius: 8
                    color: Qt.rgba(_alertColor.r, _alertColor.g, _alertColor.b, 0.1)
                    border.color: Qt.rgba(_alertColor.r, _alertColor.g, _alertColor.b, 0.3)
                    border.width: 1

                    readonly property color _alertColor: {
                        const colors = {
                            "success": Theme.toastSuccess,
                            "warning": Theme.toastWarning,
                            "danger": Theme.toastDanger,
                            "muted": Theme.textMuted
                        };
                        return colors[root._alert.type] ?? Theme.textMuted;
                    }

                    readonly property int _alertIcon: {
                        const icons = {
                            "success": BuiltinIcon.CheckCircle,
                            "warning": BuiltinIcon.Warning,
                            "danger": BuiltinIcon.XMarkCircle,
                            "muted": BuiltinIcon.QuestionMarkCircle
                        };
                        return icons[root._alert.type] ?? BuiltinIcon.QuestionMarkCircle;
                    }

                    RowLayout {
                        id: alertContent
                        anchors.fill: parent
                        anchors.margins: 10
                        spacing: 10

                        ViciImage {
                            Layout.preferredWidth: 18
                            Layout.preferredHeight: 18
                            Layout.alignment: Qt.AlignTop
                            source: Img.icon(alertBox._alertIcon).withFillColor(alertBox._alertColor)
                        }

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 6

                            Text {
                                text: root._alert.message ?? ""
                                color: Theme.foreground
                                font.pointSize: Theme.smallerFontSize
                                wrapMode: Text.WordWrap
                                Layout.fillWidth: true
                            }

                            Repeater {
                                model: root._alert.notes ?? []

                                RowLayout {
                                    id: noteRow
                                    required property string modelData
                                    Layout.fillWidth: true
                                    spacing: 6

                                    Text {
                                        text: "•"
                                        color: Theme.textMuted
                                        font.pointSize: Theme.smallerFontSize
                                    }

                                    Text {
                                        text: noteRow.modelData
                                        color: Theme.textMuted
                                        font.pointSize: Theme.smallerFontSize
                                        wrapMode: Text.WordWrap
                                        Layout.fillWidth: true
                                    }
                                }
                            }
                        }
                    }
                }

                Flickable {
                    visible: root.detail.hasScreenshots
                    Layout.fillWidth: true
                    Layout.preferredHeight: 160
                    Layout.margins: 20
                    contentWidth: screenshotRow.width
                    clip: true
                    flickableDirection: Flickable.HorizontalFlick
                    boundsBehavior: Flickable.StopAtBounds

                    Row {
                        id: screenshotRow
                        spacing: 12

                        Repeater {
                            model: root.detail.screenshots

                            Item {
                                id: shotItem
                                required property string modelData
                                required property int index
                                width: 240
                                height: 150

                                ViciImage {
                                    anchors.fill: parent
                                    source: shotItem.modelData
                                    fillMode: Image.PreserveAspectCrop
                                }

                                Rectangle {
                                    anchors.fill: parent
                                    color: "transparent"
                                    border.color: Config.withAlpha(Theme.divider, Config.windowOpacity)
                                    border.width: 1
                                    radius: 4
                                }

                                MouseArea {
                                    anchors.fill: parent
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: imageViewer.showImage(shotItem.index, root.detail.screenshots)
                                }
                            }
                        }
                    }
                }

                ContentDivider {
                    visible: root.detail.hasScreenshots
                    Layout.fillWidth: true
                    Layout.preferredHeight: 1
                    fallbackColor: Theme.divider
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 0

                    ColumnLayout {
                        Layout.fillWidth: true
                        Layout.preferredWidth: 2
                        Layout.alignment: Qt.AlignTop
                        Layout.margins: 20
                        spacing: 20

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 10

                            Text {
                                text: qsTr("Description")
                                color: Theme.foreground
                                font.pointSize: Theme.regularFontSize
                                font.bold: true
                            }

                            Text {
                                text: root.detail.description
                                color: Theme.textMuted
                                font.pointSize: Theme.regularFontSize
                                wrapMode: Text.WordWrap
                                Layout.fillWidth: true
                            }
                        }

                        ContentDivider {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 1
                            fallbackColor: Theme.divider
                        }

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 15

                            Text {
                                text: qsTr("Commands")
                                color: Theme.textMuted
                                font.pointSize: Theme.regularFontSize
                            }

                            Repeater {
                                model: root.detail.commands

                                ColumnLayout {
                                    id: commandItem
                                    required property var modelData
                                    required property int index
                                    Layout.fillWidth: true
                                    spacing: 0

                                    ColumnLayout {
                                        Layout.fillWidth: true
                                        spacing: 10

                                        RowLayout {
                                            spacing: 10

                                            ViciImage {
                                                Layout.preferredWidth: 20
                                                Layout.preferredHeight: 20
                                                source: commandItem.modelData.iconSource
                                            }

                                            Text {
                                                text: commandItem.modelData.title
                                                color: Theme.foreground
                                                font.pointSize: Theme.regularFontSize
                                            }
                                        }

                                        Text {
                                            text: commandItem.modelData.description
                                            color: Theme.textMuted
                                            font.pointSize: Theme.smallerFontSize
                                            wrapMode: Text.WordWrap
                                            Layout.fillWidth: true
                                            visible: text !== ""
                                        }
                                    }

                                    ContentDivider {
                                        visible: commandItem.index < root.detail.commands.length - 1
                                        Layout.fillWidth: true
                                        Layout.topMargin: 15
                                        Layout.preferredHeight: 1
                                        fallbackColor: Theme.divider
                                    }
                                }
                            }
                        }
                    }

                    ContentDivider {
                        Layout.fillHeight: true
                        Layout.preferredWidth: 1
                        vertical: true
                        fallbackColor: Theme.divider
                    }

                    ColumnLayout {
                        Layout.preferredWidth: 1
                        Layout.alignment: Qt.AlignTop
                        Layout.margins: 15
                        spacing: 15

                        ColumnLayout {
                            visible: (root.detail.readmeUrl || "") !== ""
                            spacing: 5

                            SidebarLabel {
                                text: "README"
                            }
                            TextLink {
                                label: qsTr("Open README")
                                url: root.detail.readmeUrl || ""
                            }
                        }

                        ColumnLayout {
                            spacing: 5

                            SidebarLabel {
                                text: qsTr("Last update")
                            }
                            Text {
                                text: root.detail.lastUpdate
                                color: Theme.foreground
                                font.pointSize: Theme.regularFontSize
                            }
                        }

                        ColumnLayout {
                            visible: root.detail.contributors.length > 0
                            spacing: 10

                            SidebarLabel {
                                text: qsTr("Contributors")
                            }

                            Repeater {
                                model: root.detail.contributors

                                RowLayout {
                                    id: contributorRow
                                    required property var modelData
                                    spacing: 8

                                    ViciImage {
                                        Layout.preferredWidth: 16
                                        Layout.preferredHeight: 16
                                        source: contributorRow.modelData.avatar
                                    }

                                    Text {
                                        text: contributorRow.modelData.name
                                        color: Theme.foreground
                                        font.pointSize: Theme.smallerFontSize
                                    }
                                }
                            }
                        }

                        ColumnLayout {
                            visible: root.detail.categories.length > 0
                            spacing: 5

                            SidebarLabel {
                                text: qsTr("Categories")
                            }

                            Repeater {
                                model: root.detail.categories

                                Text {
                                    required property string modelData
                                    text: modelData
                                    color: Theme.foreground
                                    font.pointSize: Theme.regularFontSize
                                }
                            }
                        }

                        ColumnLayout {
                            visible: (root.detail.sourceUrl || "") !== ""
                            spacing: 5

                            SidebarLabel {
                                text: qsTr("Source Code")
                            }
                            TextLink {
                                label: qsTr("View Code")
                                url: root.detail.sourceUrl || ""
                            }
                        }
                    }
                }
            }
        }
    }

    ImageViewer {
        id: imageViewer
    }

    Connections {
        target: Launcher.nav
        function onWindowVisiblityChanged(visible) {
            if (!visible)
                imageViewer.close();
        }
    }

    Component.onDestruction: imageViewer.close()
}
