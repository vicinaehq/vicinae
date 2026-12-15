pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Item {
    id: root

    property var items: []
    property var numbers: []
    signal itemActivated(int position)
    property bool rows: false
    property int perPage: 1

    // rows: columns of three rows
    readonly property int columns: Math.max(1, Math.ceil(root.perPage / 3))

    Row {
        visible: !root.rows
        anchors.fill: parent

        Repeater {
            model: root.rows ? [] : root.items

            WidgetItemCell {
                id: tile
                width: root.width / root.items.length
                height: root.height
                onActivated: root.itemActivated(index)
                count: root.items.length
                tooltip: ""

                Column {
                    anchors.fill: parent
                    anchors.leftMargin: 12
                    anchors.rightMargin: 12
                    anchors.topMargin: 9
                    spacing: 2

                    Row {
                        width: parent.width
                        spacing: 5

                        ViciImage {
                            visible: (tile.modelData.icon ?? "") !== ""
                            anchors.verticalCenter: parent.verticalCenter
                            width: 12
                            height: 12
                            source: tile.modelData.icon ?? ""

                            WidgetHoverTip {
                                text: tile.modelData.iconTooltip ?? ""
                            }
                        }

                        Text {
                            id: tileSubtitle
                            visible: text !== ""
                            anchors.verticalCenter: parent.verticalCenter
                            width: Math.max(0, Math.min(implicitWidth, parent.width - 17 - tileAccessories.width - 12))
                            text: tile.modelData.subtitle?.value ?? ""
                            color: tile.modelData.subtitle?.color || Theme.textMuted
                            font.pointSize: Theme.smallerFontSize
                            elide: Text.ElideRight
                            maximumLineCount: 1
                        }

                        Text {
                            visible: tileSubtitle.visible && tileAccessories.visible
                            anchors.verticalCenter: parent.verticalCenter
                            text: "·"
                            color: Theme.textMuted
                            font.pointSize: Theme.smallerFontSize
                        }

                        WidgetAccessories {
                            id: tileAccessories
                            visible: (tile.modelData.accessories ?? []).length > 0
                            anchors.verticalCenter: parent.verticalCenter
                            accessories: tile.modelData.accessories ?? []
                            opacity: tileNumber.visible ? 0.35 : 1
                        }
                    }

                    Text {
                        id: tileTitle
                        width: parent.width
                        text: tile.modelData.title
                        color: Theme.foreground
                        font.pointSize: Theme.regularFontSize * 0.9
                        font.weight: Font.DemiBold
                        wrapMode: Text.Wrap
                        elide: Text.ElideRight
                        maximumLineCount: 2
                        lineHeight: 0.95

                        // as in Raycast, a title cut short shows in full on hover
                        WidgetHoverTip {
                            text: tileTitle.truncated ? tile.modelData.title : ""
                        }
                    }
                }

                WidgetNumberBadge {
                    id: tileNumber
                    anchors.right: parent.right
                    anchors.rightMargin: 12
                    y: 9
                    number: root.numbers[tile.index] ?? 0
                }
            }
        }
    }

    Repeater {
        model: root.rows ? root.items : []

        WidgetItemCell {
            id: line
            readonly property real columnWidth: root.width / root.columns
            x: Math.floor(line.index / 3) * line.columnWidth
            y: 5 + (line.index % 3) * height
            width: line.columnWidth
            height: (root.height - 10) / 3
            onActivated: root.itemActivated(index)
            count: root.items.length
            tooltip: ""

            Row {
                anchors.left: parent.left
                anchors.leftMargin: 12
                anchors.verticalCenter: parent.verticalCenter
                width: Math.max(0, parent.width - 24 - lineAccessories.width - 6)
                spacing: 6

                ViciImage {
                    visible: (line.modelData.icon ?? "") !== ""
                    anchors.verticalCenter: parent.verticalCenter
                    width: 12
                    height: 12
                    source: line.modelData.icon ?? ""

                    WidgetHoverTip {
                        text: line.modelData.iconTooltip ?? ""
                    }
                }

                Text {
                    id: lineTitle
                    anchors.verticalCenter: parent.verticalCenter
                    width: Math.min(implicitWidth, parent.width - 18 - (lineSubtitle.visible ? Math.min(lineSubtitle.implicitWidth, parent.width * 0.4) + 6 : 0))
                    text: line.modelData.title
                    color: Theme.foreground
                    font.pointSize: Theme.regularFontSize * 0.9
                    elide: Text.ElideRight
                    maximumLineCount: 1

                    // as in Raycast, a title cut short shows in full on hover
                    WidgetHoverTip {
                        text: lineTitle.truncated ? line.modelData.title : ""
                    }
                }

                Text {
                    id: lineSubtitle
                    visible: text !== ""
                    anchors.verticalCenter: parent.verticalCenter
                    width: Math.max(0, Math.min(implicitWidth, parent.width - lineTitle.width - 24))
                    text: line.modelData.subtitle?.value ?? ""
                    color: line.modelData.subtitle?.color || Theme.textMuted
                    font.pointSize: Theme.smallerFontSize
                    elide: Text.ElideRight
                    maximumLineCount: 1
                }
            }

            WidgetAccessories {
                id: lineAccessories
                anchors.right: parent.right
                anchors.rightMargin: 12
                anchors.verticalCenter: parent.verticalCenter
                accessories: line.modelData.accessories ?? []
                opacity: lineNumber.visible ? 0.35 : 1
            }

            // as in Raycast, the number sits at the row's end over its accessories; the title doesn't move
            WidgetNumberBadge {
                id: lineNumber
                anchors.right: parent.right
                anchors.rightMargin: 12
                anchors.verticalCenter: parent.verticalCenter
                number: root.numbers[line.index] ?? 0
            }
        }
    }
}
