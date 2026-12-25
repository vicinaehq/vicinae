pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

SourceBlendRect {
    property bool selected: false
    property bool hovered: false
    property real backgroundOpacity: 0
    backgroundColor: Config.blurEnabled ? "transparent" : Config.withAlpha(Theme.popoverBackground, backgroundOpacity)
    color: {
        if (Config.blurEnabled)
            return selected ? MaterialColorsMacOS.selection(true) : hovered ? MaterialColorsMacOS.hover : "transparent";
        const fill = selected ? Theme.listItemSelectionBg : hovered ? Theme.listItemHoverBg : Theme.popoverBackground;
        const alpha = selected || hovered ? Config.popupSurfaceOpacity : backgroundOpacity;
        return Config.withAlpha(fill, alpha);
    }
}
