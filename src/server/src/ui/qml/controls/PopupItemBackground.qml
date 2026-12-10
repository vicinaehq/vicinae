pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Loader {
    id: root

    property bool selected: false
    property bool hovered: false
    property bool nativeWindow: false
    property real radius: 0
    property PopupMaterialStyle style: null
    readonly property color selectedText: nativeWindow && style ? style.selectedText : Theme.listItemSelectionFg
    readonly property real backgroundOpacity: nativeWindow ? Config.popupOpacity : 0
    sourceComponent: nativeWindow && style?.itemBackgroundComponent ? style.itemBackgroundComponent : defaultBackground

    // Backgrounds get their state pushed in: a style's background can't read it with
    // `parent as PopupItemBackground`, which yields null once another QML engine has loaded this type.
    Binding {
        target: root.item
        property: "selected"
        value: root.selected
    }
    Binding {
        target: root.item
        property: "hovered"
        value: root.hovered
    }
    Binding {
        target: root.item
        property: "radius"
        value: root.radius
    }
    Binding {
        target: root.item
        property: "backgroundOpacity"
        value: root.backgroundOpacity
    }

    Component {
        id: defaultBackground
        SourceBlendRect {
            property bool selected: false
            property bool hovered: false
            property real backgroundOpacity: 0
            backgroundColor: Config.withAlpha(Theme.popoverBackground, backgroundOpacity)
            color: {
                const fill = selected ? Theme.listItemSelectionBg : hovered ? Theme.listItemHoverBg : Theme.popoverBackground;
                const alpha = selected || hovered ? Config.popupSurfaceOpacity : backgroundOpacity;
                return Config.withAlpha(fill, alpha);
            }
        }
    }
}
