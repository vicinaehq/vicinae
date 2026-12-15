pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

// A tooltip for the item it is placed in, shown while that item itself is hovered, so tooltips of neighbouring
// parts of a card never show together.
Item {
    id: root

    property string text

    anchors.fill: parent

    HoverHandler {
        id: hover
        enabled: root.text !== ""
    }

    ViciToolTip {
        visible: hover.hovered && root.enabled && HoverActivation.active && root.text !== ""
        text: root.text
    }
}
