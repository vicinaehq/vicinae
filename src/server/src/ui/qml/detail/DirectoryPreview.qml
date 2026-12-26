pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import Vicinae

ListScrollViewport {
    id: root
    required property var entries

    list: listView
    topPadding: 8
    bottomPadding: 8

    onEntriesChanged: Qt.callLater(resetPosition)

    ListView {
        id: listView
        anchors.fill: parent
        clip: true
        reuseItems: true
        interactive: false
        boundsBehavior: Flickable.StopAtBounds
        model: root.entries

        ViciWheelHandler {
            target: listView
        }

        ScrollBar.vertical: ViciScrollBar {
            policy: root.scrollable ? ScrollBar.AsNeeded : ScrollBar.AlwaysOff
        }

        delegate: Item {
            id: entry
            required property var modelData
            width: ListView.view.width
            height: 28

            ViciImage {
                id: icon
                anchors.left: parent.left
                anchors.leftMargin: 12
                anchors.verticalCenter: parent.verticalCenter
                width: 18
                height: 18
                source: entry.modelData.icon
            }

            Text {
                anchors.left: icon.right
                anchors.leftMargin: 8
                anchors.right: parent.right
                anchors.rightMargin: 12
                anchors.verticalCenter: parent.verticalCenter
                text: entry.modelData.name
                textFormat: Text.PlainText
                color: Theme.foreground
                font.pointSize: Theme.smallerFontSize
                elide: Text.ElideMiddle
            }
        }
    }
}
