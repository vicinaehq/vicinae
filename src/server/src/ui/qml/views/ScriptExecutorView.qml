pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

ViewPage {
    id: root

    required property ScriptRun run

    title: run.title
    searchInteractive: false

    actions: ActionPanel {
        preset: ActionPanel.List

        ViewAction {
            title: qsTr("Kill process")
            icon: Img.icon(BuiltinIcon.Droplets)
            enabled: root.run.running
            onTriggered: root.run.killProcess()
        }

        ViewAction {
            title: qsTr("Run script again")
            icon: Img.icon(BuiltinIcon.Undo)
            enabled: !root.run.running
            onTriggered: root.run.rerun()
        }
    }

    ScriptOutputText {
        id: output
        anchors.fill: parent
        text: root.run.outputHtml

        Component.onCompleted: Qt.callLater(focusText)

        onContentHeightChanged: {
            if (flick.contentY >= flick.contentHeight - flick.height - 60)
                scrollToBottom();
        }
    }
}
