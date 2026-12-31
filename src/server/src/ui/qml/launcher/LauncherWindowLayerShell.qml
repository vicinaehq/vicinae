pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import org.kde.layershell as LayerShell
import Vicinae

LauncherWindow {
    id: root

    property point launcherPosition: Qt.point(0, 0)
    readonly property size launcherSize: Qt.size(_w, _h)

    readonly property var popupRects: {
        const overlay = root.Overlay.overlay;
        const rects = [];
        if (!overlay)
            return rects;
        for (let i = 0; i < overlay.children.length; ++i) {
            const item = overlay.children[i];
            if (item.visible && item.width > 0 && item.height > 0)
                rects.push(Qt.rect(item.x, item.y, item.width, item.height));
        }
        return rects;
    }

    function isInside(x: real, y: real): bool {
        const contains = r => x >= r.x && x < r.x + r.width && y >= r.y && y < r.y + r.height;
        return contains(launcherRect) || popupRects.some(contains);
    }

    shadowPadding: WindowMaterial.supportsRegionalBlur ? Config.shadowSize : 0
    autoPlaceOnShow: false
    sceneDragGuides: true
    popupsCanLeave: true
    // strip only: compositors keep Super+drag for themselves
    dragModifier: Qt.NoModifier
    frameOrigin: Qt.point(launcherPosition.x - shadowPadding, launcherPosition.y - shadowPadding)
    frameSize: Qt.size(_w + 2 * shadowPadding, expandedHeight)

    // the compositor sizes the surface to the zone
    minimumWidth: 0
    maximumWidth: 16777215
    minimumHeight: 0
    maximumHeight: 16777215

    // no rects: the whole zone takes input
    InputRegion.rects: Config.closeOnClickOutside ? [] : [launcherRect].concat(popupRects)
    WindowMaterial.extraRegions: popupRects
    WindowMaterial.extraRadius: Math.min(Config.borderRounding, 15)

    LayerShell.Window.anchors: LayerShell.Window.AnchorTop | LayerShell.Window.AnchorBottom | LayerShell.Window.AnchorLeft | LayerShell.Window.AnchorRight
    LayerShell.Window.exclusionZone: 0
    LayerShell.Window.scope: "vicinae-zone"
    LayerShell.Window.wantsToBeOnActiveScreen: true
    LayerShell.Window.layer: Launcher.lsLayer
    LayerShell.Window.keyboardInteractivity: Launcher.lsKeyboardInteractivity

    onAboutToShow: Launcher.prepareShow()
    // the zone's size and output are only known once the compositor has configured it
    onWidthChanged: if (visible)
        Launcher.prepareShow()
    onHeightChanged: if (visible)
        Launcher.prepareShow()
    onScreenChanged: if (visible)
        Launcher.prepareShow()

    MouseArea {
        anchors.fill: parent
        z: -2
        enabled: Config.closeOnClickOutside
        acceptedButtons: Qt.AllButtons
        // presses nothing handled inside the launcher or a popup fall through to here
        onPressed: mouse => mouse.accepted = !root.isInside(mouse.x, mouse.y)
        onClicked: Launcher.nav.closeWindow()
    }

    BackgroundDim {
        anchors.fill: parent
        z: -1
        visible: Config.dimBackground && !Launcher.capturing
        cutout: root.launcherRect
        radius: root.cornerRadius
    }

    DragGuides {
        anchors.fill: parent
        z: 1000
        visible: Launcher.dragOverlayVisible
    }
}
