pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

SourceBlendRect {
    readonly property PopupItemBackground control: parent as PopupItemBackground
    radius: control?.radius ?? 0
    backgroundColor: Config.blurEnabled ? "transparent" : Config.withAlpha(Theme.popoverBackground, control?.backgroundOpacity ?? 0)
    color: {
        if (Config.blurEnabled)
            return control?.selected ? MaterialColorsMacOS.selection(true) : control?.hovered ? MaterialColorsMacOS.hover : "transparent";
        const fill = control?.selected ? Theme.listItemSelectionBg : control?.hovered ? Theme.listItemHoverBg : Theme.popoverBackground;
        const alpha = control?.selected || control?.hovered ? Config.popupSurfaceOpacity : control?.backgroundOpacity ?? 0;
        return Config.withAlpha(fill, alpha);
    }
}
