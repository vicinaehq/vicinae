pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

SelectableDelegate {
    id: root
    height: 110

    required property string colorInput
    required property string colorValue
    required property string colorNotation

    Accessible.role: Accessible.ListItem
    Accessible.name: root.colorInput
    Accessible.description: root.colorNotation
    Accessible.selectable: true
    Accessible.selected: root.selected

    Item {
        anchors.fill: parent
        anchors.leftMargin: 16
        anchors.rightMargin: 16

        Item {
            id: leftColumn
            anchors.left: parent.left
            anchors.right: arrowIcon.left
            anchors.rightMargin: 12
            anchors.top: parent.top
            anchors.bottom: parent.bottom

            Text {
                width: parent.width
                anchors.verticalCenter: parent.verticalCenter
                anchors.verticalCenterOffset: -10
                text: root.colorInput
                textFormat: Text.PlainText
                color: root.selected ? root.appearance.selectedText : Theme.foreground
                font.pointSize: Theme.regularFontSize * 1.5
                font.weight: Font.Medium
                elide: Text.ElideRight
                maximumLineCount: 1
                horizontalAlignment: Text.AlignHCenter
            }

            TextBadge {
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 16
                width: Math.min(implicitWidth, parent.width)
                text: root.colorNotation
                contentColor: root.selected ? root.appearance.selectedText : Theme.foreground
            }
        }

        Rectangle {
            visible: root.selected
            width: 1
            anchors.top: parent.top
            anchors.bottom: arrowIcon.top
            anchors.bottomMargin: 4
            anchors.horizontalCenter: parent.horizontalCenter
            color: Theme.divider
        }

        ViciImage {
            id: arrowIcon
            width: 20
            height: 20
            anchors.centerIn: parent
            source: Img.icon(BuiltinIcon.ArrowRight).withFillColor(Theme.textMuted)
        }

        Rectangle {
            visible: root.selected
            width: 1
            anchors.top: arrowIcon.bottom
            anchors.topMargin: 4
            anchors.bottom: parent.bottom
            anchors.horizontalCenter: parent.horizontalCenter
            color: Theme.divider
        }

        Item {
            id: rightColumn
            anchors.left: arrowIcon.right
            anchors.leftMargin: 12
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.bottom: parent.bottom

            ColorSwatch {
                width: Math.min(120, parent.width)
                height: 36
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.verticalCenter: parent.verticalCenter
                anchors.verticalCenterOffset: -10
                swatchColor: root.colorValue
            }

            TextBadge {
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 16
                width: Math.min(implicitWidth, parent.width)
                text: qsTr("Color")
                contentColor: root.selected ? root.appearance.selectedText : Theme.foreground
            }
        }
    }
}
