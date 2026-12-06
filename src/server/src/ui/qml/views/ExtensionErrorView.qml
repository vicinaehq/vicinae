pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

// Shown in place of an extension command that crashed.
ViewPage {
    id: root

    required property string errorText

    searchInteractive: false

    actions: ActionPanel {
        preset: ActionPanel.Form

        ViewAction {
            title: qsTranslate("CopyToClipboardAction", "Copy to clipboard")
            icon: Img.icon(BuiltinIcon.CopyClipboard)
            primary: true
            onTriggered: root.host.copyText(root.errorText)
        }
    }

    MarkdownDetailView {
        anchors.fill: parent
        markdown: qsTr("# Extension crashed 💥!\n\nThis extension threw an uncaught exception and crashed as a result.\n\nFind the full stacktrace below. You can also directly copy it from the action menu.\n\n```\n%1\n```").arg(root.errorText)
    }
}
