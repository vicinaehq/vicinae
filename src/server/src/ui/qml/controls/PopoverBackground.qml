pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Templates as T
import QtQuick.Effects
import Vicinae

/// Popover background with a frosted-glass effect for in-scene popups.
/// Assign to a Popup's `background` and bind `popup` to it. Falls back to the
/// regular opaque popover fill when the popup is a native window
/// (Popup.Window) or the host window exposes no `popupBackdrop` item.
Item {
    id: bg

    required property T.Popup popup
    property real backgroundOpacity: nativeWindow ? Config.popupOpacity : 1
    property real frostedOpacity: 0.85
    property Component surfaceComponent: null

    readonly property bool nativeWindow: popup.popupType === T.Popup.Window
    readonly property bool csd: !nativeWindow || Platform.supports("clientSideDecorations")
    readonly property real cornerRadius: csd ? Math.min(Config.borderRounding, 15) : 0
    // LauncherWindow is only named inside bindings: as a property type it would make the
    // launcher's QML depend on itself, which Qt 6.10 never finishes loading
    readonly property Item backdrop: (bg.Window.window as LauncherWindow)?.popupBackdrop ?? null
    // past the launcher's edge there is no launcher content to blur; the compositor blurs instead
    readonly property bool outsideLauncher: {
        const launcher = bg.Window.window as LauncherWindow;
        if (nativeWindow || !launcher?.popupsCanLeave)
            return false;
        const r = launcher.launcherRect;
        return _windowOrigin.x < r.x || _windowOrigin.y < r.y || _windowOrigin.x + bg.width > r.x + r.width || _windowOrigin.y + bg.height > r.y + r.height;
    }
    readonly property bool frosted: !nativeWindow && backdrop !== null && !outsideLauncher
    readonly property int backdropPad: 96

    // bg's origin in backdrop coordinates.
    property point _origin: Qt.point(0, 0)
    property point _windowOrigin: Qt.point(0, 0)
    // Padded capture area, clamped to the backdrop bounds so the blur never
    // samples transparent void (it darkens into a halo).
    readonly property rect _captureRect: {
        if (!backdrop)
            return Qt.rect(0, 0, 1, 1);
        const x0 = Math.max(0, _origin.x - backdropPad);
        const y0 = Math.max(0, _origin.y - backdropPad);
        const x1 = Math.min(backdrop.width, _origin.x + bg.width + backdropPad);
        const y1 = Math.min(backdrop.height, _origin.y + bg.height + backdropPad);
        return Qt.rect(x0, y0, Math.max(1, x1 - x0), Math.max(1, y1 - y0));
    }

    function _updateOrigin() {
        _origin = backdrop ? bg.mapToItem(backdrop, 0, 0) : Qt.point(0, 0);
        _windowOrigin = bg.mapToItem(null, 0, 0);
    }

    onBackdropChanged: _updateOrigin()
    Component.onCompleted: _updateOrigin()

    Connections {
        target: bg.popup

        function onXChanged() {
            bg._updateOrigin();
        }

        function onYChanged() {
            bg._updateOrigin();
        }

        function onOpened() {
            bg._updateOrigin();
        }
    }

    Rectangle {
        visible: bg.frosted
        anchors.fill: parent
        radius: bg.cornerRadius
        color: Theme.background
    }

    ShaderEffectSource {
        id: backdropSource
        visible: false
        sourceItem: bg.frosted && bg.popup.visible ? bg.backdrop : null
        sourceRect: bg._captureRect
        textureSize: Qt.size(Math.max(1, Math.round(bg._captureRect.width / 16)), Math.max(1, Math.round(bg._captureRect.height / 16)))
    }

    MultiEffect {
        visible: bg.frosted
        x: bg._captureRect.x - bg._origin.x
        y: bg._captureRect.y - bg._origin.y
        width: bg._captureRect.width
        height: bg._captureRect.height
        source: backdropSource
        autoPaddingEnabled: false
        blurEnabled: true
        blur: 1.0
        blurMax: 64

        layer.enabled: bg.frosted
        layer.effect: MultiEffect {
            autoPaddingEnabled: false
            blurEnabled: true
            blur: 1.0
            blurMax: 64
            maskEnabled: true
            maskSource: popupBlurMask
        }
    }

    Item {
        id: popupBlurMask
        width: bg._captureRect.width
        height: bg._captureRect.height
        visible: false
        layer.enabled: true

        Rectangle {
            x: bg._origin.x - bg._captureRect.x
            y: bg._origin.y - bg._captureRect.y
            width: bg.width
            height: bg.height
            radius: bg.cornerRadius
            color: "white"
        }
    }

    Loader {
        id: nativeSurface
        anchors.fill: parent
        active: bg.nativeWindow && bg.surfaceComponent !== null
        sourceComponent: bg.surfaceComponent
    }

    Rectangle {
        visible: !nativeSurface.active
        anchors.fill: parent
        radius: bg.cornerRadius
        color: Config.withAlpha(Theme.popoverBackground, bg.frosted ? bg.frostedOpacity : bg.outsideLauncher ? Config.popupOpacity : bg.backgroundOpacity)
        border.color: Config.withAlpha(Theme.popoverBorder, bg.backgroundOpacity)
        border.width: bg.csd ? 1 : 0
    }
}
