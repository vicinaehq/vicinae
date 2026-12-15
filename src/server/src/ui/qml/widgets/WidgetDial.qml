pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

// Radial ticks over 240°, from 8 o'clock over the top to 4 o'clock, lit up to the fraction.
Item {
    id: root

    property real fraction: 0
    property bool hasFraction: true
    property color color: Theme.foreground
    readonly property int ticks: 26
    readonly property int lit: root.hasFraction ? Math.round(root.fraction * root.ticks) : 0

    Repeater {
        model: root.ticks

        Item {
            required property int index
            x: (root.width - width) / 2
            width: 1.5
            height: root.width
            rotation: -120 + 240 * index / (root.ticks - 1)

            Rectangle {
                width: parent.width
                height: 4
                radius: 0.75
                color: parent.index < root.lit ? root.color : Config.withAlpha(root.color, 0.18)
            }
        }
    }
}
