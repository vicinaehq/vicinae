pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Item {
    id: root

    property var items: []
    property var numbers: []
    signal itemActivated(int position)
    property var ringPalette: []
    property string staleIcon: ""
    property int hoveredIndex: -1
    // the cells are rebuilt with new items, and the one that was hovered may be gone
    onItemsChanged: root.hoveredIndex = -1

    function hasFraction(item: var): bool {
        return item.fraction !== undefined && item.fraction !== null;
    }

    // the items with a ring, outermost first, with their colors
    readonly property var rings: {
        const out = [];
        root.items.forEach((item, index) => {
            if (!root.hasFraction(item))
                return;
            out.push({
                index,
                fraction: item.fraction,
                color: item.color || root.ringPalette[out.length % Math.max(1, root.ringPalette.length)] || Theme.foreground
            });
        });
        return out;
    }
    readonly property bool showDots: root.items.length > 1 && root.rings.length > 0
    readonly property real ringsWidth: root.rings.length > 0 ? 43 + 14 : 0

    function ringColor(index: int): color {
        const ring = root.rings.find(r => r.index === index);
        return ring ? ring.color : "transparent";
    }

    Row {
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        width: parent.width - root.ringsWidth

        Repeater {
            model: root.items

            WidgetItemCell {
                id: stat
                width: (root.width - root.ringsWidth) / root.items.length
                height: root.height
                onActivated: root.itemActivated(index)
                count: root.items.length
                onHoveredChanged: root.hoveredIndex = stat.hovered ? stat.index : (root.hoveredIndex === stat.index ? -1 : root.hoveredIndex)

                Column {
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.leftMargin: 12
                    anchors.rightMargin: 8
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: 0

                    Row {
                        spacing: 5
                        width: parent.width

                        Text {
                            id: valueText
                            width: Math.min(implicitWidth, parent.width - 14 - (statNumber.visible ? statNumber.width + 5 : 0))
                            text: stat.modelData.value
                            color: Theme.foreground
                            font.pointSize: Theme.regularFontSize * 1.3
                            font.weight: Font.DemiBold
                            elide: Text.ElideRight
                            maximumLineCount: 1
                        }

                        Rectangle {
                            visible: root.showDots && root.hasFraction(stat.modelData)
                            anchors.verticalCenter: valueText.verticalCenter
                            width: 5
                            height: 5
                            radius: 2.5
                            color: root.ringColor(stat.index)
                        }

                        ViciImage {
                            visible: stat.modelData.isStale ?? false
                            anchors.verticalCenter: valueText.verticalCenter
                            width: 11
                            height: 11
                            source: root.staleIcon
                        }

                        WidgetNumberBadge {
                            id: statNumber
                            anchors.verticalCenter: valueText.verticalCenter
                            number: root.numbers[stat.index] ?? 0
                        }
                    }

                    Text {
                        width: parent.width
                        text: stat.modelData.title
                        color: Theme.textMuted
                        font.pointSize: Theme.smallerFontSize
                        elide: Text.ElideRight
                        maximumLineCount: 1
                    }
                }
            }
        }
    }

    Repeater {
        model: root.rings

        WidgetRing {
            required property var modelData
            required property int index
            readonly property real size: 43 - index * 10
            y: Math.round((root.height - height) / 2)
            x: root.width - 12 - 43 + index * 5
            width: size
            height: size
            fraction: modelData.fraction
            color: modelData.color
            // hovering a stat with a ring brings that ring forward; a stat without one leaves them all
            opacity: root.rings.some(ring => ring.index === root.hoveredIndex) && root.hoveredIndex !== modelData.index ? 0.3 : 1

            Behavior on opacity {
                NumberAnimation {
                    duration: 120
                }
            }
        }
    }
}
