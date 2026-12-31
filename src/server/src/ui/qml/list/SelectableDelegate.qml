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
    // Selection follows the mouse, so a hovered row that is not selected means the selection was moved
    // by something else (keyboard navigation, scrolling under a stationary cursor). Only show the
    // hover state on the selected row so that two rows are never highlighted at the same time.
    readonly property bool hovered: mouseArea.containsMouse && HoverActivation.active && root.selected
    readonly property bool quickAccessActive: Launcher.commandHeld && quickAccessIndex >= 0 && !Launcher.alertModel.visible && !Launcher.actionPanel.open && !Launcher.footerPanel.open && !Launcher.hasOverlay

    LauncherAppearance {
        id: fallbackAppearance
    }

    default property alias contentData: contentItem.data

    signal clicked
    signal activated
    /// emitted when the mouse is moved over an item that is not selected yet
    signal hoverSelected
    signal dragRequested(var source)

    DraggableMouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: true
        draggable: root.draggable
        onItemClicked: {
            root.clicked();
            if (Config.activateOnSingleClick)
                root.activated();
        }
        onItemActivated: root.activated()
        onPointerMoved: (x, y) => {
            if (HoverActivation.pointerMoved(x, y) && !root.selected)
                root.hoverSelected();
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
