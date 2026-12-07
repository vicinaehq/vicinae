pragma Singleton
import QtQuick
import Vicinae

QtObject {
    readonly property bool material: Style.materialFormControls && Config.blurEnabled
    readonly property color background: material ? (Theme.isDark ? Config.withAlpha("black", 0.14) : Config.withAlpha(Theme.foreground, 0.03)) : Config.withAlpha(Theme.inputBackground, Config.surfaceOpacity)
    readonly property color border: material ? Config.withAlpha(Theme.foreground, Theme.isDark ? 0.12 : 0.14) : Config.withAlpha(Theme.inputBorder, Config.surfaceOpacity)
    readonly property color compactBorder: material ? border : Config.withAlpha(Theme.divider, Config.surfaceOpacity)
    readonly property color focusBorder: material ? Config.withAlpha(Theme.foreground, Theme.isDark ? 0.42 : 0.38) : Config.withAlpha(Theme.inputBorderFocus, Config.surfaceOpacity)
    readonly property color errorBorder: Config.withAlpha(Theme.inputBorderError, material ? 0.9 : Config.surfaceOpacity)
}
