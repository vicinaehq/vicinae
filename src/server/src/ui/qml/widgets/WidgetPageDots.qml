pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Column {
    id: root

    property int count: 1
    property int current: 0

    spacing: 3

    Repeater {
        model: root.count

        Rectangle {
            id: dot
            required property int index
            width: 3
            height: 3
            radius: 1.5
            color: dot.index === root.current ? Theme.foreground : Config.withAlpha(Theme.foreground, 0.25)
        }
    }
}
