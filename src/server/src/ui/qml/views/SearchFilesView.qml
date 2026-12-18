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

    Item {
        id: scopeBar
        visible: root.host.scoped
        height: visible ? 32 : 0
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        clip: true

        Row {
            id: crumbs
            // keep the deepest folders visible when the path is longer than the bar
            x: Math.min(12, scopeBar.width - width - 12)
            anchors.verticalCenter: parent.verticalCenter
            spacing: 6

            Repeater {
                model: root.host.scopeSegments

                delegate: Row {
                    id: crumb

                    required property int index
                    required property string modelData
                    readonly property bool isLast: index === root.host.scopeSegments.length - 1

                    spacing: 6

                    Text {
                        anchors.verticalCenter: parent.verticalCenter
                        text: crumb.modelData
                        color: crumb.isLast ? Theme.foreground : Theme.textMuted
                        font.family: Theme.fontFamily
                        font.pointSize: Theme.smallerFontSize
                        font.weight: crumb.isLast ? Font.Medium : Font.Normal
                    }

                    Text {
                        anchors.verticalCenter: parent.verticalCenter
                        visible: !crumb.isLast
                        text: "›"
                        color: Theme.textMuted
                        font.family: Theme.fontFamily
                        font.pointSize: Theme.smallerFontSize
                    }
                }
            }
        }

        Text {
            anchors.right: parent.right
            anchors.rightMargin: 12
            anchors.verticalCenter: parent.verticalCenter
            visible: scopeBar.width - crumbs.width > 220
            text: qsTr("Shift+Tab to go up")
            color: Theme.textMuted
            font.family: Theme.fontFamily
            font.pointSize: Theme.smallerFontSize
        }

        ContentDivider {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            height: 1
        }
    }

    CommandListView {
        id: listView
        anchors.top: scopeBar.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom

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
