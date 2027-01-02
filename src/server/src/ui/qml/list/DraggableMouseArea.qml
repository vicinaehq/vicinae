pragma ComponentBehavior: Bound
import QtQuick

MouseArea {
    id: root

    property bool draggable: false
    readonly property bool dragging: dragStarted

    signal itemClicked(int modifiers)
    signal itemActivated(int modifiers)
    signal dragRequested

    property bool dragStarted: false

    drag.target: draggable ? dragTarget : null

    onPressed: {
        dragStarted = false;
        dragTarget.x = 0;
        dragTarget.y = 0;
    }
    onPositionChanged: {
        if (drag.active && !dragStarted) {
            dragStarted = true;
            dragRequested();
        }
    }
    onClicked: function (mouse) {
        if (!dragStarted)
            itemClicked(mouse.modifiers);
    }
    onDoubleClicked: function (mouse) {
        if (!dragStarted)
            itemActivated(mouse.modifiers);
    }

    Item {
        id: dragTarget
        visible: false
    }
}
