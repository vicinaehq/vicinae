pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Item {
    id: root

    property var items: []
    property var numbers: []
    signal itemActivated(int position)

    Row {
        anchors.fill: parent

        Repeater {
            model: root.items

            WidgetItemCell {
                id: cell
                width: root.width / root.items.length
                height: root.height
                onActivated: root.itemActivated(index)
                count: root.items.length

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
                    opacity: number.visible ? 0.35 : 1
                }

                WidgetNumberBadge {
                    id: number
                    anchors.right: parent.right
                    anchors.rightMargin: 12
                    anchors.verticalCenter: accessories.verticalCenter
                    number: root.numbers[cell.index] ?? 0
                }

                WidgetSparkline {
                    visible: cell.modelData.chart?.hasLine ?? false
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                    anchors.leftMargin: 12
                    anchors.rightMargin: 12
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
