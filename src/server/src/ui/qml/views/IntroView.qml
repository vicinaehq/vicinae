pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import Vicinae

// A single page with one action to move on: a markdown document, or a centered icon, title and
// description for short setup screens. The code that pushes it handles "continue".
ViewPage {
    id: root

    property string markdown: ""
    property string heading: ""
    property string description: ""
    property imageUrl image
    required property string actionLabel
    readonly property bool centered: markdown === ""

    searchInteractive: false

    actions: ActionPanel {
        preset: ActionPanel.List

        ViewAction {
            title: root.actionLabel
            icon: root.image
            primary: true
            onTriggered: root.host.call("continue")
        }
    }

    MarkdownText {
        visible: !root.centered
        anchors.fill: parent
        markdown: root.markdown
        contentPadding: 20
    }

    ColumnLayout {
        visible: root.centered
        anchors.top: parent.top
        anchors.topMargin: 40
        anchors.horizontalCenter: parent.horizontalCenter
        width: Math.min(520, parent.width - 40)
        spacing: 12

        ViciImage {
            source: root.image
            Layout.preferredWidth: 56
            Layout.preferredHeight: 56
            Layout.alignment: Qt.AlignHCenter
        }

        Text {
            text: root.heading
            color: Theme.foreground
            font.pointSize: Theme.regularFontSize * 1.6
            font.weight: Font.Bold
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            Layout.fillWidth: true
        }

        Text {
            text: root.description
            color: Theme.textMuted
            font.pointSize: Theme.regularFontSize
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            Layout.fillWidth: true
        }
    }
}
