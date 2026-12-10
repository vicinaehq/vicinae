pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import org.kde.layershell as LayerShell
import Vicinae

// A transparent layer surface over the usable area of the active output (the zone). The
// launcher is drawn inside it and moved within it; input outside the launcher and its
// popups passes through to whatever is below.
LauncherWindow {
    id: root

    // surface-local top-left of the launcher, set by the zone placement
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

    shadowPadding: WindowMaterial.supportsRegionalBlur ? Config.shadowSize : 0
    autoPlaceOnShow: false
    sceneDragGuides: true
    popupsCanLeave: true
    // only the top strip: compositors keep Super+drag for themselves and Ctrl+click belongs to the launcher
    dragModifier: Qt.NoModifier
    frameOrigin: Qt.point(launcherPosition.x - shadowPadding, launcherPosition.y - shadowPadding)
    frameSize: Qt.size(_w + 2 * shadowPadding, expandedHeight)

    // the compositor sizes the surface to the zone
    minimumWidth: 0
    maximumWidth: 16777215
    minimumHeight: 0
    maximumHeight: 16777215

    InputRegion.rects: [launcherRect].concat(popupRects)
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

    DragGuides {
        anchors.fill: parent
        z: 1000
        visible: Launcher.dragOverlayVisible
    }
}
