pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

// Two lines of text: a small secondary one above a prominent one. Status, empty, failed, loading and set-up cards.
Item {
    id: root

    property var lines: []
    property string icon: ""
    property int number: 0

    readonly property string first: root.lines[0] ?? ""
    readonly property string second: root.lines[1] ?? ""

    Column {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.leftMargin: 12
        anchors.rightMargin: root.icon !== "" ? 30 : 12
        anchors.verticalCenter: parent.verticalCenter
        spacing: 2

        Text {
            width: parent.width
            visible: root.second !== ""
            text: root.first
            color: Theme.textMuted
            font.pointSize: Theme.smallerFontSize
            elide: Text.ElideRight
            maximumLineCount: 1
        }

        Text {
            width: Math.min(implicitWidth, parent.width - (messageNumber.visible ? messageNumber.width + 6 : 0))
            text: root.second !== "" ? root.second : root.first
            color: Theme.foreground
            font.pointSize: Theme.regularFontSize * 0.95
            font.weight: Font.DemiBold
            elide: Text.ElideRight
            maximumLineCount: 1

            // as in Raycast, the number follows the title, which makes room
            WidgetNumberBadge {
                id: messageNumber
                x: parent.width + 6
                anchors.verticalCenter: parent.verticalCenter
                number: root.number
            }
        }
    }

    ViciImage {
        visible: root.icon !== ""
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.margins: 10
        width: 12
        height: 12
        source: root.icon
    }
}
