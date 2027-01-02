import QtQuick
import QtQuick.Controls
import Vicinae

Popup {
    id: root
    anchors.centerIn: parent
    focus: true
    modal: true
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

    onVisibleChanged: visible ? ModalGuard.block(root.Overlay.overlay) : ModalGuard.unblock(root.Overlay.overlay)

    // A modal destroyed while open never emits visibleChanged, which would leave the window content disabled.
    Component.onDestruction: {
        if (root.visible)
            ModalGuard.unblock(root.Overlay.overlay);
    }

    // Focused editors handle Escape themselves, which would keep the built-in policy from closing the modal.
    Shortcut {
        sequences: [StandardKey.Cancel]
        enabled: root.opened && (root.closePolicy & Popup.CloseOnEscape)
        onActivated: root.close()
    }

    enter: Transition {
        ParallelAnimation {
            NumberAnimation {
                property: "opacity"
                from: 0
                to: 1
                duration: 150
                easing.type: Easing.OutCubic
            }
            NumberAnimation {
                property: "scale"
                from: 0.95
                to: 1
                duration: 150
                easing.type: Easing.OutCubic
            }
        }
    }

    exit: Transition {
        ParallelAnimation {
            NumberAnimation {
                property: "opacity"
                from: 1
                to: 0
                duration: 100
                easing.type: Easing.InCubic
            }
            NumberAnimation {
                property: "scale"
                from: 1
                to: 0.95
                duration: 100
                easing.type: Easing.InCubic
            }
        }
    }

    background: Rectangle {
        radius: 10
        color: Qt.rgba(Theme.secondaryBackground.r, Theme.secondaryBackground.g, Theme.secondaryBackground.b, 0.98)
        border.color: Theme.divider
        border.width: 1
    }

    Overlay.modal: Rectangle {
        color: Qt.rgba(Theme.background.r, Theme.background.g, Theme.background.b, 0.5)
    }
}
