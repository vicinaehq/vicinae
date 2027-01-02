pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

/// Reusable delegate base for list items.  Provides a Source-blended
/// rounded-rect background that highlights on selection/hover, a MouseArea
/// for click handling, and a content slot for view-specific layouts.
Item {
    id: root

    property bool selected: false
    property bool draggable: false
    property int quickAccessIndex: -1
    readonly property LauncherAppearance appearance: (root.Window.window as LauncherWindow)?.appearance ?? fallbackAppearance
    readonly property bool hovered: mouseArea.containsMouse && HoverActivation.active
    readonly property bool quickAccessActive: Launcher.commandHeld && quickAccessIndex >= 0 && !Launcher.alertModel.visible && !Launcher.actionPanel.open && !Launcher.footerPanel.open && !Launcher.hasOverlay

    LauncherAppearance {
        id: fallbackAppearance
    }

    default property alias contentData: contentItem.data

    property bool multiSelectable: false
    signal selectionRequested(int modifiers)
    signal clicked
    signal activated
    signal dragRequested(var source)

    DraggableMouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: true
        draggable: root.draggable
        onItemClicked: function (modifiers) {
            if (root.multiSelectable) {
                root.selectionRequested(modifiers);
                if (modifiers & (Qt.ControlModifier | Qt.ShiftModifier))
                    return;
            }
            root.clicked();
            if (Config.activateOnSingleClick)
                root.activated();
        }
        onItemActivated: function (modifiers) {
            if (!root.multiSelectable || !(modifiers & (Qt.ControlModifier | Qt.ShiftModifier)))
                root.activated();
        }
        onDragRequested: root.dragRequested(root)
    }

    SourceBlendRect {
        anchors.fill: parent
        anchors.leftMargin: root.appearance.rowInset
        anchors.rightMargin: root.appearance.rowInset
        radius: root.appearance.rowRadius
        backgroundColor: root.appearance.delegateBackdrop
        color: {
            if (root.selected)
                return root.appearance.selectionFill;
            if (root.hovered)
                return root.appearance.hoverFill;
            return root.appearance.delegateBackdrop;
        }
    }

    Item {
        id: contentItem
        anchors.fill: parent
    }
}
