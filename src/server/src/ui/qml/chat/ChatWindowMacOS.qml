pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

ChatWindow {
    id: root
    nativeChrome: true
    readonly property MacOSChatToolbar chatToolbar: root.toolbarItem as MacOSChatToolbar
    toolbarNavigationRight: chatToolbar && chatToolbar.navigationRect.width > 0 ? chatToolbar.navigationRect.x + chatToolbar.navigationRect.width : 180
    toolbarActionsWidth: chatToolbar && chatToolbar.actionsRect.width > 0 ? width - chatToolbar.actionsRect.x : 140
    toolbarCenterY: chatToolbar && chatToolbar.navigationRect.height > 0 ? chatToolbar.navigationRect.y + chatToolbar.navigationRect.height / 2 : 22
    headerHeight: Math.max(44, toolbarCenterY * 2)
    conversationSearchAnchor: chatToolbar?.searchAnchor ?? null
    toolbarComponent: MacOSChatToolbar {
        dark: Theme.isDark
        sidebarVisible: root.sidebarVisible
        conversationEnabled: !!Chat.session?.conversationId && !Chat.loading
        onToggleSidebarRequested: root.sidebarVisible = !root.sidebarVisible
        onSearchRequested: Chat.searchConversations(searchAnchor)
        onCreateRequested: Chat.newChat()
        onFindRequested: root.openFind()
        onActionsRequested: root.openActions(actionsAnchor)
    }
    MacOSWindow.enabled: true
    MacOSWindow.blurEnabled: true
    MacOSWindow.material: "sidebar"
    MacOSWindow.transparentTitlebar: true
    MacOSWindow.compactToolbar: true
    MacOSWindow.titlebarControls: root.titlebarControls
    MacOSWindow.followsWindowActiveState: true
    MacOSWindow.appearance: Theme.isDark ? "dark" : "light"
}
