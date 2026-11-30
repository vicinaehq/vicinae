pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Vicinae

Window {
    id: root
    property bool nativeChrome: false
    property bool translucentSidebar: nativeChrome || Platform.supports("windowMaterial")
    property bool sidebarVisible: true
    property real titlebarRightInset: 0
    readonly property int sidebarWidth: sidebarVisible ? 240 : 0
    readonly property list<Item> titlebarControls: [sidebar.titlebarControls, showSidebarButton, titleEditor, newChatButton, moreButton]
    property real headerHeight: 44
    property real toolbarCenterY: headerHeight / 2
    property real toolbarNavigationRight: 84
    property real toolbarActionsWidth: 0
    property Component toolbarComponent: null
    readonly property Item toolbarItem: nativeToolbarLoader.item as Item
    readonly property bool hasNativeToolbar: toolbarComponent !== null
    property Item conversationSearchAnchor: sidebar.searchButton
    property bool frostedHeader: true
    readonly property real contentPadding: Math.max(24, (width - sidebarWidth - 720) / 2)
    width: 1120
    height: 780
    minimumWidth: 720
    minimumHeight: 520
    color: "transparent"
    title: Chat.session?.conversationId ? qsTr("%1 — Vicinae").arg(Chat.session.title) : qsTr("AI Chat — Vicinae")
    flags: Qt.Window | Qt.WindowTitleHint | Qt.WindowCloseButtonHint | Qt.WindowMinimizeButtonHint | Qt.WindowMaximizeButtonHint
    WindowMaterial.enabled: Platform.supports("windowMaterial")

    Shortcut {
        sequences: [StandardKey.Close, StandardKey.Quit]
        onActivated: root.close()
    }
    Shortcut {
        sequences: [StandardKey.New]
        onActivated: Chat.newChat()
    }
    Shortcut {
        sequences: [StandardKey.Find]
        onActivated: root.openFind()
    }
    Shortcut {
        sequence: "Ctrl+Shift+F"
        onActivated: Chat.searchConversations(root.conversationSearchAnchor)
    }

    Rectangle {
        anchors.fill: parent
        anchors.topMargin: root.headerHeight
        color: root.translucentSidebar ? "transparent" : Theme.background
    }

    Rectangle {
        width: parent.width - root.titlebarRightInset
        height: root.headerHeight
        color: root.translucentSidebar ? "transparent" : Theme.background
    }

    Rectangle {
        width: root.sidebarWidth
        height: parent.height
        visible: root.sidebarVisible
        color: root.translucentSidebar ? Config.withAlpha(Theme.background, Qt.platform.os === "linux" ? 0.96 : 0.72) : Config.withAlpha(Theme.foreground, 0.025)
    }

    ChatSidebar {
        id: sidebar
        width: root.sidebarWidth
        height: parent.height
        visible: root.sidebarVisible
        nativeChrome: root.nativeChrome
        showHeaderControls: !root.hasNativeToolbar
        headerHeight: root.headerHeight
        onHideRequested: root.sidebarVisible = false
        onMoveRequested: root.startSystemMove()
        onDeleteRequested: (conversationId, title) => root.confirmDelete(conversationId, title)
    }

    Item {
        x: root.sidebarWidth
        width: parent.width - x
        height: parent.height

        Rectangle {
            anchors.fill: parent
            anchors.topMargin: root.titlebarRightInset > 0 ? root.headerHeight : 0
            color: Theme.background
        }

        Item {
            id: toolbar
            z: 1
            width: parent.width
            height: root.headerHeight

            BackdropSurface {
                anchors.fill: parent
                anchors.rightMargin: root.titlebarRightInset
                sourceItem: root.frostedHeader ? (conversation.item as ChatConversation)?.backdrop ?? null : null
                color: root.hasNativeToolbar ? Theme.background : Qt.tint(Theme.background, Config.withAlpha(Theme.foreground, 0.025))
            }

            Rectangle {
                visible: !root.hasNativeToolbar
                anchors.bottom: parent.bottom
                width: parent.width
                height: 1
                color: Config.withAlpha(Theme.foreground, 0.05)
            }

            MouseArea {
                anchors.fill: parent
                acceptedButtons: Qt.LeftButton | Qt.RightButton
                onWheel: wheel => wheel.accepted = false
            }

            DragHandler {
                enabled: root.nativeChrome && !titleEditor.editing
                target: null
                grabPermissions: PointerHandler.CanTakeOverFromHandlersOfSameType | PointerHandler.CanTakeOverFromHandlersOfDifferentType
                onActiveChanged: if (active)
                    root.startSystemMove()
            }

            RowLayout {
                anchors.left: parent.left
                anchors.right: parent.right
                y: root.toolbarCenterY - height / 2
                height: 28
                anchors.leftMargin: root.hasNativeToolbar ? Math.max(16, root.toolbarNavigationRight - root.sidebarWidth + 16) : root.nativeChrome && !root.sidebarVisible ? 84 : 16
                anchors.rightMargin: 16 + root.titlebarRightInset + root.toolbarActionsWidth
                spacing: 8
                ViciButton {
                    id: showSidebarButton
                    visible: !root.hasNativeToolbar && !root.sidebarVisible
                    implicitHeight: 28
                    iconSource: Img.icon(BuiltinIcon.AppWindowSidebarLeft).withFillColor(Theme.textMuted)
                    accessibleName: qsTr("Show sidebar")
                    activeFocusOnTab: true
                    ToolTip.visible: hovered
                    ToolTip.text: accessibleName
                    ToolTip.delay: 600
                    onClicked: root.sidebarVisible = true
                }
                InlineEditableText {
                    id: titleEditor
                    property string editedConversationId: ""
                    Layout.fillWidth: true
                    Layout.maximumWidth: implicitWidth
                    implicitHeight: 28
                    text: Chat.session?.title ?? qsTr("New chat")
                    accessibleName: qsTr("Conversation title")
                    readOnly: !Chat.session?.conversationId || (root.hasNativeToolbar && Chat.loading)
                    horizontalAlignment: Text.AlignLeft
                    horizontalPadding: 8
                    font.pointSize: Theme.regularFontSize
                    font.weight: Font.Medium
                    onEditingChanged: if (editing)
                        editedConversationId = Chat.session.conversationId
                    onCommitted: value => Chat.renameConversation(editedConversationId, value)
                }
                Item {
                    Layout.fillWidth: true
                }
                ViciButton {
                    id: newChatButton
                    visible: !root.hasNativeToolbar && !root.sidebarVisible
                    implicitHeight: 28
                    iconSource: Img.icon(BuiltinIcon.Plus).withFillColor(Theme.textMuted)
                    accessibleName: qsTr("New chat")
                    activeFocusOnTab: true
                    ToolTip.visible: hovered
                    ToolTip.text: accessibleName
                    ToolTip.delay: 600
                    onClicked: Chat.newChat()
                }
                ViciButton {
                    id: moreButton
                    implicitHeight: 28
                    visible: !root.hasNativeToolbar && !!Chat.session?.conversationId
                    iconSource: Img.icon(BuiltinIcon.Ellipsis).withFillColor(Theme.textMuted)
                    accessibleName: qsTr("Conversation actions")
                    activeFocusOnTab: true
                    ToolTip.visible: hovered
                    ToolTip.text: accessibleName
                    ToolTip.delay: 600
                    onClicked: root.openActions(moreButton)
                }
            }
        }

        Loader {
            id: conversation
            clip: root.titlebarRightInset > 0
            anchors.top: toolbar.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            enabled: !Chat.loading
            active: false
            property ChatSession loadedSession: null
            sourceComponent: ChatConversation {
                session: conversation.loadedSession
                horizontalPadding: root.contentPadding
                topInset: root.headerHeight
            }
            function loadSession() {
                active = false;
                loadedSession = Chat.session;
                active = true;
            }
            Component.onCompleted: loadSession()
        }

        Rectangle {
            anchors.top: toolbar.bottom
            anchors.horizontalCenter: parent.horizontalCenter
            width: Math.min(parent.width - 48, 560)
            height: errorRow.implicitHeight + 20
            visible: Chat.error.length > 0
            radius: 10
            color: Qt.tint(Theme.background, Config.withAlpha(Theme.danger, 0.10))
            border.color: Config.withAlpha(Theme.danger, 0.2)
            RowLayout {
                id: errorRow
                anchors.fill: parent
                anchors.margins: 10
                Text {
                    Layout.fillWidth: true
                    text: Chat.error
                    wrapMode: Text.Wrap
                    color: Theme.foreground
                    font.family: Theme.fontFamily
                    font.pointSize: Theme.smallerFontSize
                }
                ViciButton {
                    text: qsTr("Dismiss")
                    onClicked: Chat.clearError()
                }
            }
        }
    }

    Loader {
        id: nativeToolbarLoader
        width: parent.width
        height: root.headerHeight
        active: root.hasNativeToolbar
        sourceComponent: root.toolbarComponent
        enabled: !deleteDialog.visible
    }

    function openFind() {
        (conversation.item as ChatConversation)?.openFind();
    }

    function openActions(anchor: Item) {
        if (Chat.session?.conversationId)
            conversationMenu.popup(anchor, 0, anchor.height);
    }

    ViciMenu {
        id: conversationMenu
        Instantiator {
            active: !root.hasNativeToolbar
            model: 1
            delegate: ViciMenuItem {
                text: qsTr("Find in conversation…")
                onTriggered: root.openFind()
            }
            onObjectAdded: (index, object) => conversationMenu.insertItem(index, object)
            onObjectRemoved: (index, object) => conversationMenu.removeItem(object)
        }
        ViciMenuItem {
            text: qsTr("Rename…")
            onTriggered: titleEditor.startEditing()
        }
        ViciMenuItem {
            text: qsTr("Delete…")
            onTriggered: root.confirmDelete(Chat.session.conversationId, Chat.session.title)
        }
    }

    Rectangle {
        x: root.sidebarWidth
        width: 1
        height: parent.height
        visible: root.sidebarVisible
        color: Config.withAlpha(Theme.foreground, 0.04)
    }

    function confirmDelete(id, title) {
        deleteDialog.conversationId = id;
        deleteDialog.conversationTitle = title;
        deleteDialog.open();
    }

    ViciModal {
        id: deleteDialog
        property string conversationId: ""
        property string conversationTitle: ""
        parent: Overlay.overlay
        width: Math.min(parent.width - 40, 420)
        padding: 24
        onOpened: cancelDelete.forceActiveFocus()

        contentItem: ColumnLayout {
            spacing: 16
            Text {
                text: qsTr("Delete conversation?")
                color: Theme.foreground
                font.family: Theme.fontFamily
                font.pointSize: Theme.regularFontSize + 2
                font.weight: Font.DemiBold
            }
            Text {
                Layout.fillWidth: true
                text: qsTr("“%1” and its attachments will be permanently deleted.").arg(deleteDialog.conversationTitle)
                textFormat: Text.PlainText
                wrapMode: Text.Wrap
                color: Theme.textMuted
                font.family: Theme.fontFamily
                font.pointSize: Theme.regularFontSize
            }
            RowLayout {
                Layout.alignment: Qt.AlignRight
                spacing: 8
                ViciButton {
                    id: cancelDelete
                    text: qsTr("Cancel")
                    activeFocusOnTab: true
                    onClicked: deleteDialog.close()
                }
                ViciButton {
                    text: qsTr("Delete")
                    foreground: Theme.danger
                    variant: "tinted"
                    activeFocusOnTab: true
                    onClicked: {
                        Chat.deleteConversation(deleteDialog.conversationId);
                        deleteDialog.close();
                    }
                }
            }
        }
    }

    Connections {
        target: Chat
        function onSessionChanged() {
            titleEditor.finishEditing();
            conversation.loadSession();
        }
        function onFocusRequested() {
            const content = conversation.item as ChatConversation;
            if (content)
                content.focusComposer();
        }
    }
}
