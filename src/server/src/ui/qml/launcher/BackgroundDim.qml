pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

// Dims everything around `cutout`, leaving the launcher's own translucency untouched.
Item {
    id: root

    property color color: Theme.backgroundDim
    property rect cutout: Qt.rect(0, 0, 0, 0)
    property real radius: 0

    readonly property int _x: Math.round(cutout.x)
    readonly property int _y: Math.round(cutout.y)
    readonly property int _w: Math.round(cutout.width)
    readonly property int _h: Math.round(cutout.height)

    Rectangle {
        width: root.width
        height: root._y
        color: root.color
    }

    Rectangle {
        y: root._y + root._h
        width: root.width
        height: root.height - y
        color: root.color
    }

    Rectangle {
        y: root._y
        width: root._x
        height: root._h
        color: root.color
    }

    Rectangle {
        x: root._x + root._w
        y: root._y
        width: root.width - x
        height: root._h
        color: root.color
    }

    SourceBlendRect {
        x: root._x
        y: root._y
        width: root._w
        height: root._h
        radius: root.radius
        cornerMask: true
        backgroundColor: root.color
    }
}
