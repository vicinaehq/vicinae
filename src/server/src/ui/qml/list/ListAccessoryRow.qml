pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import Vicinae

RowLayout {
    id: root
    property var accessories: []
    property color defaultColor: Theme.textMuted

    visible: accessories instanceof Array && accessories.length > 0
    spacing: 6

    Repeater {
        model: root.accessories

        ListAccessory {
            required property var modelData
            text: modelData["text"] || ""
            accentColor: modelData["color"] || ""
            defaultColor: root.defaultColor
            fill: !!modelData["fill"]
            icon: modelData["icon"] || ""
            tooltip: modelData["tooltip"] || ""
            Layout.alignment: Qt.AlignVCenter
        }
    }
}
