pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

ViciMenu {
    id: root

    // TextField or TextArea
    required property var editor

    ViciMenuItem {
        text: qsTr("Undo")
        enabled: !root.editor.readOnly && root.editor.canUndo
        onTriggered: root.editor.undo()
    }
    ViciMenuItem {
        text: qsTr("Redo")
        enabled: !root.editor.readOnly && root.editor.canRedo
        onTriggered: root.editor.redo()
    }
    ViciMenuSeparator {}
    ViciMenuItem {
        text: qsTr("Cut")
        enabled: !root.editor.readOnly && root.editor.selectedText.length > 0
        onTriggered: root.editor.cut()
    }
    ViciMenuItem {
        text: qsTr("Copy")
        enabled: root.editor.selectedText.length > 0
        onTriggered: root.editor.copy()
    }
    ViciMenuItem {
        text: qsTr("Paste")
        enabled: !root.editor.readOnly && root.editor.canPaste
        onTriggered: root.editor.paste()
    }
    ViciMenuSeparator {}
    ViciMenuItem {
        text: qsTr("Select All")
        onTriggered: root.editor.selectAll()
    }
}
