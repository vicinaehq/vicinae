pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Shapes
import Vicinae

// A chart's line with a fill fading to transparent below it, from points in a unit square (y up).
Item {
    id: root

    property var segments: []
    property var referenceLine: undefined
    property color color: Theme.textMuted

    function toPoints(flat: var): var {
        const points = [];
        for (let i = 0; i + 1 < flat.length; i += 2)
            points.push(Qt.point(flat[i] * root.width, (1 - flat[i + 1]) * root.height));
        return points;
    }

    readonly property var lines: root.segments.filter(s => s.length >= 4).map(s => root.toPoints(s))
    readonly property var dots: root.segments.filter(s => s.length === 2).map(s => root.toPoints(s)[0])
    // each run of the line closed down to the bottom edge
    readonly property var areas: root.lines.map(points => [Qt.point(points[0].x, root.height), ...points, Qt.point(points[points.length - 1].x, root.height)])

    Shape {
        anchors.fill: parent
        preferredRendererType: Shape.CurveRenderer

        ShapePath {
            strokeColor: "transparent"
            fillGradient: LinearGradient {
                x1: 0
                y1: 0
                x2: 0
                y2: root.height
                GradientStop {
                    position: 0
                    color: Config.withAlpha(root.color, 0.28)
                }
                GradientStop {
                    position: 1
                    color: Config.withAlpha(root.color, 0)
                }
            }
            PathMultiline {
                paths: root.areas
            }
        }

        ShapePath {
            strokeColor: root.color
            strokeWidth: 1.5
            fillColor: "transparent"
            joinStyle: ShapePath.RoundJoin
            capStyle: ShapePath.RoundCap
            PathMultiline {
                paths: root.lines
            }
        }

        ShapePath {
            strokeColor: root.referenceLine !== undefined ? Config.withAlpha(Theme.textMuted, 0.6) : "transparent"
            strokeWidth: 1
            strokeStyle: ShapePath.DashLine
            dashPattern: [3, 3]
            fillColor: "transparent"
            startX: 0
            startY: (1 - (root.referenceLine ?? 0)) * root.height
            PathLine {
                x: root.width
                y: (1 - (root.referenceLine ?? 0)) * root.height
            }
        }
    }

    Repeater {
        model: root.dots

        Rectangle {
            required property var modelData
            x: modelData.x - 1.5
            y: modelData.y - 1.5
            width: 3
            height: 3
            radius: 1.5
            color: root.color
        }
    }
}
