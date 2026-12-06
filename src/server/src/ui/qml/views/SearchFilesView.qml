pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search for files...")
    detailVisible: files.fileSelected

    searchAccessory: Component {
        CategoryFilterAccessory {
            filterSource: files
        }
    }

    model: SearchFilesModel {
        id: files
    }

    detail: Component {
        DetailPanel {
            metadata: [
                {
                    label: qsTr("Name"),
                    value: files.detailName
                },
                {
                    label: qsTr("Path"),
                    value: files.detailPath
                },
                {
                    label: qsTr("Type"),
                    value: files.detailMimeType
                },
                {
                    label: qsTr("Last modified"),
                    value: files.detailLastModified
                }
            ]

            FilePreview {
                anchors.fill: parent
                imageSource: files.detailImageSource
                textContent: files.detailTextContent
                mimeType: files.detailMimeType
            }
        }
    }
}
