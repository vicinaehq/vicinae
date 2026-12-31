pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import Vicinae

SelectableDelegate {
    id: root
    height: 60

    required property string itemTitle
    required property string itemSubtitle
    required property string itemIconSource

    property color paletteColor0: "transparent"
    property color paletteColor1: "transparent"
    property color paletteColor2: "transparent"
    property color paletteColor3: "transparent"
    property color paletteColor4: "transparent"
    property color paletteColor5: "transparent"
    property color paletteColor6: "transparent"
    property color paletteColor7: "transparent"

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: root.appearance.rowContentMargin
        anchors.rightMargin: root.appearance.rowContentMargin
        spacing: 10

        Item {
            Layout.preferredWidth: 30
            Layout.preferredHeight: 30
            Layout.alignment: Qt.AlignVCenter

            ViciImage {
                anchors.fill: parent
                source: root.itemIconSource
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 2

            Text {
                text: root.itemTitle
                color: root.selected ? root.appearance.selectedText : Theme.foreground
                font.pointSize: Theme.regularFontSize
                elide: Text.ElideRight
                maximumLineCount: 1
                Layout.fillWidth: true
            }

            Text {
                visible: root.itemSubtitle !== ""
                text: root.itemSubtitle
                color: Theme.textMuted
                font.pointSize: Theme.smallerFontSize
                elide: Text.ElideRight
                maximumLineCount: 1
                Layout.fillWidth: true
            }
        }

        Row {
            spacing: 3
            Layout.alignment: Qt.AlignVCenter
            opacity: root.quickAccessActive ? 0 : 1

            Behavior on opacity {
                NumberAnimation {
                    duration: 120
                    easing.type: Easing.OutCubic
                }
            }

            Repeater {
                model: [root.paletteColor0, root.paletteColor1, root.paletteColor2, root.paletteColor3, root.paletteColor4, root.paletteColor5, root.paletteColor6, root.paletteColor7]
                delegate: Item {
                    id: swatch
                    required property color modelData
                    width: 16
                    height: 16
                    Rectangle {
                        anchors.fill: parent
                        radius: width / 2
                        color: Theme.foreground
                        antialiasing: true
                    }
                    Rectangle {
                        anchors.fill: parent
                        anchors.margins: 1
                        radius: width / 2
                        color: swatch.modelData
                        antialiasing: true
                    }
                }
            }
        }
    }
}
