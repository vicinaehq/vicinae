import QtQuick
import QtQuick.Shapes
import Vicinae

// A ring filled clockwise from 12 o'clock over a faint full track.
Shape {
    id: root

    property real fraction: 0
    property bool hasFraction: true
    property color color: Theme.foreground
    property real stroke: 3
    readonly property real radius: (Math.min(width, height) - stroke) / 2

    preferredRendererType: Shape.CurveRenderer

    ShapePath {
        strokeColor: Config.withAlpha(root.color, 0.15)
        strokeWidth: root.stroke
        fillColor: "transparent"
        PathAngleArc {
            centerX: root.width / 2
            centerY: root.height / 2
            radiusX: root.radius
            radiusY: root.radius
            startAngle: 0
            sweepAngle: 360
        }
    }

    ShapePath {
        strokeColor: root.hasFraction && root.fraction > 0 ? root.color : "transparent"
        strokeWidth: root.stroke
        fillColor: "transparent"
        capStyle: ShapePath.RoundCap
        PathAngleArc {
            centerX: root.width / 2
            centerY: root.height / 2
            radiusX: root.radius
            radiusY: root.radius
            startAngle: -90
            sweepAngle: 360 * root.fraction
        }
    }
}
