pragma ComponentBehavior: Bound
import QtQuick

MouseArea {
    id: root

    property bool draggable: false
    readonly property bool dragging: dragStarted

    signal itemClicked
    signal itemActivated
    signal dragRequested
    signal pointerMoved(real x, real y)

    property bool dragStarted: false

    drag.target: draggable ? dragTarget : null

    onPressed: {
        dragStarted = false;
        dragTarget.x = 0;
        dragTarget.y = 0;
    }
    onPositionChanged: mouse => {
        if (drag.active && !dragStarted) {
            dragStarted = true;
            dragRequested();
        }
        if (!pressed) {
            const p = mapToGlobal(mouse.x, mouse.y);
            pointerMoved(p.x, p.y);
        }
    }
    onClicked: {
        if (!dragStarted)
            itemClicked();
    }
    onDoubleClicked: {
        if (!dragStarted)
            itemActivated();
    }

    Item {
        id: dragTarget
        visible: false
    }
}
