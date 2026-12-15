pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

// One item of a card that shows several side by side: hover highlight, tooltip, and a click runs its first action.
Item {
    id: root

    required property var modelData
    required property int index
    property int count: 1
    property string tooltip: root.modelData.tooltip ?? ""
    // a card being dragged disables its content, which keeps the hover it had at the press
    readonly property bool hovered: hover.hovered && root.enabled
    signal activated
    default property alias contents: inner.data

    Rectangle {
        visible: root.index > 0
        width: 1
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        anchors.topMargin: 10
        anchors.bottomMargin: 10
        color: Theme.divider
    }

    Rectangle {
        visible: root.count > 1 && root.hovered && (root.modelData.hasActions ?? false)
        anchors.fill: parent
        anchors.margins: 3
        radius: 9
        color: Config.withAlpha(Theme.foreground, 0.06)
    }

    Item {
        id: inner
        anchors.fill: parent
    }

    HoverHandler {
        id: hover
    }

    // takes the click from the card, whose own action would run too
    TapHandler {
        enabled: root.modelData.hasActions ?? false
        gesturePolicy: TapHandler.ReleaseWithinBounds
        onTapped: root.activated()
    }

    ViciToolTip {
        visible: root.hovered && HoverActivation.active && root.tooltip !== ""
        text: root.tooltip
    }
}
