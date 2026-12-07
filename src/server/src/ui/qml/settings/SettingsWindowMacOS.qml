pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

SettingsWindow {
    id: root
    nativeChrome: true
    sidebarSelectionFill: MaterialColorsMacOS.selection(true)
    sidebarSelectionText: Theme.foreground
    sidebarHoverFill: MaterialColorsMacOS.hover
    headerAccessory: MacOSSettingsNavigation {
        canGoBack: Settings.canGoBack
        canGoForward: Settings.canGoForward
        dark: Theme.isDark
        onBackRequested: Settings.goBack()
        onForwardRequested: Settings.goForward()
    }

    MacOSWindow.enabled: true
    MacOSWindow.blurEnabled: true
    MacOSWindow.material: "sidebar"
    MacOSWindow.transparentTitlebar: true
    MacOSWindow.titlebarControls: root.titlebarControls
    MacOSWindow.followsWindowActiveState: true
    MacOSWindow.appearance: Theme.isDark ? "dark" : "light"
}
