pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

ViewPage {
    id: root

    required property string summary
    required property string path

    title: qsTr("Extension created!")
    icon: Img.emoji("🥳")
    searchInteractive: false

    actions: ActionPanel {
        preset: ActionPanel.List

        ActionSection {
            model: Apps.openers("inode/directory")

            delegate: ViewAction {
                required property var modelData

                title: qsTr("Open in %1").arg(modelData.name)
                icon: modelData.icon
                onTriggered: {
                    if (Apps.open(modelData.id, [root.path]))
                        root.host.closeWindow();
                }
            }
        }
    }

    MarkdownDetailView {
        anchors.fill: parent
        markdown: root.summary
    }
}
