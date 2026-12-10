pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Shapes
import Vicinae

// Snap guides shown while the launcher is dragged, in Launcher.dragOverlayGeometry coordinates.
Item {
    id: root

    readonly property var activeAnchor: Launcher.dragActiveAnchor >= 0 ? Launcher.dragAnchors[Launcher.dragActiveAnchor] : null

    Repeater {
        model: Launcher.dragGuideXs

        GuideLine {
            required property var modelData
            x: modelData
            vertical: true
            active: root.activeAnchor !== null && root.activeAnchor.x === modelData
        }
    }

    Repeater {
        model: Launcher.dragGuideYs

        GuideLine {
            required property var modelData
            y: modelData
            active: root.activeAnchor !== null && root.activeAnchor.y === modelData
        }
    }

    component GuideLine: Shape {
        id: guide
        property bool active: false
        property bool vertical: false

        ShapePath {
            strokeStyle: ShapePath.DashLine
            dashPattern: [3, 3]
            strokeWidth: 2
            strokeColor: guide.active ? Theme.accent : Config.withAlpha(Theme.foreground, 0.45)
            fillColor: "transparent"
            startX: 0
            startY: 0

            PathLine {
                x: guide.vertical ? 0 : root.width
                y: guide.vertical ? root.height : 0
            }
        }
    }
}
