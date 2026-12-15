pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Row {
    id: root

    property var accessories: []

    spacing: 6

    Repeater {
        model: root.accessories

        Row {
            id: accessory
            required property var modelData
            spacing: 3

            ViciImage {
                visible: (accessory.modelData.icon ?? "") !== ""
                anchors.verticalCenter: parent.verticalCenter
                width: 12
                height: 12
                source: accessory.modelData.icon ?? ""
            }

            Text {
                visible: text !== ""
                anchors.verticalCenter: parent.verticalCenter
                text: accessory.modelData.text ?? ""
                color: accessory.modelData.color || Theme.textMuted
                font.pointSize: Theme.smallerFontSize
            }

            HoverHandler {
                id: hover
            }

            ViciToolTip {
                visible: hover.hovered && accessory.enabled && HoverActivation.active && text !== ""
                text: accessory.modelData.tooltip ?? ""
            }
        }
    }
}
