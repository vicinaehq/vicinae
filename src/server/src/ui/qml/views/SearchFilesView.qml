pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Item {
    id: root
    required property SearchFilesViewHost host

    function moveUp() {
        return listView.moveUp();
    }
    function moveDown() {
        return listView.moveDown();
    }
    function moveSectionUp() {
        return listView.moveSectionUp();
    }
    function moveSectionDown() {
        return listView.moveSectionDown();
    }

    Connections {
        target: root.host

        function onSelectionRevealRequested() {
            Qt.callLater(listView.revealCurrent);
        }
    }

    CommandListView {
        id: listView
        anchors.fill: parent

        cmdModel: root.host.listModel
        detailComponent: detailPanel
        detailVisible: root.host.hasDetail
    }

    Component {
        id: detailPanel

        DetailPanel {
            metadata: [
                {
                    label: qsTr("Name"),
                    value: root.host.detailName
                },
                {
                    label: qsTr("Path"),
                    value: root.host.detailPath
                },
                {
                    label: qsTr("Type"),
                    value: root.host.detailMimeType
                },
                {
                    label: qsTr("Last modified"),
                    value: root.host.detailLastModified
                }
            ]

            FilePreview {
                anchors.fill: parent
                imageSource: root.host.detailImageSource
                textContent: root.host.detailTextContent
                mimeType: root.host.detailMimeType
            }
        }
    }
}
