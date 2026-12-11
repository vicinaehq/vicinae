pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Item {
    id: root

    property var items: []
    property var numbers: []
    signal itemActivated(int position)
    property bool dial: false

    function valueOf(item: var): string {
        if (item.hasValue)
            return item.value;
        return item.fraction !== undefined && item.fraction !== null ? `${Math.round(item.fraction * 100)}%` : "";
    }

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

                readonly property bool stale: cell.modelData.isStale ?? false
                readonly property color gaugeColor: cell.stale ? Theme.textMuted : (cell.modelData.color || Theme.foreground)
                readonly property bool hasFraction: cell.modelData.fraction !== undefined && cell.modelData.fraction !== null
                readonly property string value: root.valueOf(cell.modelData)
                readonly property bool hasIcon: (cell.modelData.icon ?? "") !== ""
                readonly property string subtitle: cell.modelData.subtitle?.value ?? ""
                // what the ring shows beside it, and what's left for the tooltip
                readonly property var ringLines: {
                    if (!cell.hasIcon)
                        return [cell.value, cell.modelData.title];
                    if (cell.value === "" && cell.subtitle === "")
                        return [cell.modelData.title, ""];
                    return [cell.value, cell.subtitle];
                }
                readonly property bool titleShown: root.dial || !cell.hasIcon || (cell.value === "" && cell.subtitle === "")
                tooltip: {
                    const parts = [];
                    if (root.dial || !cell.hasIcon) {
                        if (cell.subtitle !== "")
                            parts.push(cell.subtitle);
                    } else if (!cell.titleShown) {
                        parts.push(cell.modelData.title);
                    }
                    if (cell.modelData.tooltip)
                        parts.push(cell.modelData.tooltip);
                    return parts.join("\n");
                }

                Row {
                    visible: !root.dial
                    anchors.left: parent.left
                    anchors.leftMargin: 12
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: 9
                    width: parent.width - 24

                    WidgetRing {
                        width: 30
                        height: 30
                        anchors.verticalCenter: parent.verticalCenter
                        fraction: cell.modelData.fraction ?? 0
                        hasFraction: cell.hasFraction
                        color: cell.gaugeColor
                        opacity: cell.stale ? 0.6 : 1

                        ViciImage {
                            visible: cell.hasIcon
                            anchors.centerIn: parent
                            width: 14
                            height: 14
                            source: cell.modelData.icon ?? ""
                        }
                    }

                    Column {
                        anchors.verticalCenter: parent.verticalCenter
                        width: parent.width - 39
                        spacing: 1

                        Text {
                            id: ringTitle
                            width: Math.min(implicitWidth, parent.width - (ringNumber.visible ? ringNumber.width + 6 : 0))
                            text: cell.ringLines[0]
                            color: cell.stale ? Theme.textMuted : Theme.foreground
                            font.pointSize: Theme.regularFontSize * 0.95
                            font.weight: Font.DemiBold
                            elide: Text.ElideRight
                            maximumLineCount: 1

                            // as in Raycast, the number follows the value and the line makes room
                            WidgetNumberBadge {
                                id: ringNumber
                                x: ringTitle.width + 6
                                anchors.verticalCenter: parent.verticalCenter
                                number: root.numbers[cell.index] ?? 0
                            }
                        }

                        Text {
                            visible: text !== ""
                            width: parent.width
                            text: cell.ringLines[1]
                            color: Theme.textMuted
                            font.pointSize: Theme.smallerFontSize
                            elide: Text.ElideRight
                            maximumLineCount: 1
                        }
                    }
                }

                Item {
                    visible: root.dial
                    anchors.fill: parent

                    WidgetDial {
                        id: dialShape
                        width: 48
                        height: 48
                        anchors.horizontalCenter: parent.horizontalCenter
                        y: 5
                        fraction: cell.modelData.fraction ?? 0
                        hasFraction: cell.hasFraction
                        color: cell.gaugeColor
                        opacity: cell.stale ? 0.6 : 1
                    }

                    WidgetNumberBadge {
                        anchors.left: dialShape.right
                        anchors.leftMargin: 6
                        anchors.verticalCenter: dialShape.verticalCenter
                        number: root.numbers[cell.index] ?? 0
                    }

                    Text {
                        anchors.horizontalCenter: dialShape.horizontalCenter
                        anchors.verticalCenter: dialShape.verticalCenter
                        anchors.verticalCenterOffset: 1
                        width: 36
                        horizontalAlignment: Text.AlignHCenter
                        text: cell.value
                        color: cell.stale ? Theme.textMuted : Theme.foreground
                        font.pointSize: Theme.regularFontSize * 0.85
                        font.weight: Font.DemiBold
                        elide: Text.ElideRight
                        maximumLineCount: 1
                    }

                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.bottom: parent.bottom
                        anchors.bottomMargin: 6
                        width: parent.width - 16
                        horizontalAlignment: Text.AlignHCenter
                        text: cell.modelData.title
                        color: Theme.textMuted
                        font.pointSize: Theme.smallerFontSize
                        elide: Text.ElideRight
                        maximumLineCount: 1
                    }
                }
            }
        }
    }
}
