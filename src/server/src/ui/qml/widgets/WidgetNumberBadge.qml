pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

// The number Ctrl+Shift (⌥⌘ on macOS) and a digit run, shown on an item while the modifiers are held. As in
// Raycast: 16 × 14 pt, a shade lighter than the card, 10 reads 0; it fades in and goes at once.
Rectangle {
    id: root

    property int number: 0

    visible: root.number > 0
    width: Math.max(16, label.implicitWidth + 6)
    height: 14
    radius: 3
    color: Qt.tint(Theme.background, Config.withAlpha(Theme.foreground, 0.14))
    onVisibleChanged: {
        if (root.visible)
            fadeIn.restart();
    }

    NumberAnimation {
        id: fadeIn
        target: root
        property: "opacity"
        from: 0
        to: 1
        duration: 55
    }

    Text {
        id: label
        anchors.centerIn: parent
        text: root.number === 10 ? "0" : root.number
        color: Theme.foreground
        font.pointSize: Theme.smallerFontSize * 0.9
        font.weight: Font.DemiBold
    }
}
