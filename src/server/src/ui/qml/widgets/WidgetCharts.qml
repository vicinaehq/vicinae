pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Item {
    id: root

    property var items: []
    property int cardIndex: -1
    property int firstPosition: 0

    Row {
        anchors.fill: parent

        Repeater {
            model: root.items

            WidgetItemCell {
                id: cell
                width: root.width / root.items.length
                height: root.height
                cardIndex: root.cardIndex
                count: root.items.length

                readonly property bool alone: root.items.length === 1

                Text {
                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.leftMargin: 12
                    anchors.topMargin: 10
                    width: Math.max(0, parent.width - 24 - accessories.width - 6)
                    text: cell.modelData.title
                    color: Theme.foreground
                    font.pointSize: Theme.regularFontSize * 0.9
                    font.weight: Font.Medium
                    elide: Text.ElideRight
                    maximumLineCount: 1
                }

                WidgetAccessories {
                    id: accessories
                    anchors.right: parent.right
                    anchors.top: parent.top
                    anchors.rightMargin: 12
                    anchors.topMargin: 10
                    accessories: cell.modelData.accessories ?? []
                }

                WidgetSparkline {
                    visible: cell.modelData.chart?.hasLine ?? false
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                    anchors.leftMargin: cell.alone ? 0 : 12
                    anchors.rightMargin: cell.alone ? 0 : 12
                    anchors.bottomMargin: 6
                    height: 24
                    segments: cell.modelData.chart?.segments ?? []
                    referenceLine: cell.modelData.chart?.referenceLine
                    color: cell.modelData.color || Theme.textMuted
                }
            }
        }
    }
}
