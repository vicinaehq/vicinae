pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

NotesWindow {
    id: root
    nativeChrome: true
    supportsKeepOnTop: true
    toolbarButtonSize: 32
    toolbarComponent: MacOSNotesToolbar {
        dark: Theme.isDark
        viewMode: NotesWindowHost.viewMode
        actionsEnabled: !NotesWindowHost.loading
        onFindRequested: root.openFind()
        onCreateRequested: NotesWindowHost.newNote()
        onViewModeRequested: mode => NotesWindowHost.viewMode = mode
        onActionsRequested: root.openActions()
    }
    readonly property rect windowButtons: MacOSWindow.titlebarButtonsRect
    toolbarCenterY: windowButtons.height > 0 ? windowButtons.y + windowButtons.height / 2 : 20
    toolbarLeftInset: windowButtons.width > 0 ? windowButtons.x + windowButtons.width + 14 : 84
    headerHeight: Math.max(40, toolbarCenterY * 2)
    bodyOpacity: 0.84
    MacOSWindow.enabled: true
    MacOSWindow.blurEnabled: root.translucentBackground
    MacOSWindow.material: "sidebar"
    MacOSWindow.transparentTitlebar: true
    MacOSWindow.compactToolbar: true
    MacOSWindow.titlebarControls: root.titlebarControls
    MacOSWindow.followsWindowActiveState: true
    MacOSWindow.appearance: Theme.isDark ? "dark" : "light"
}
