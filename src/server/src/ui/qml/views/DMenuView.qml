pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

ListPage {
    id: root

    required property DMenuModel menu

    title: menu.title
    searchPlaceholder: menu.placeholder || qsTr("Search entries...")
    searchRedacted: menu.password
    statusBarVisible: menu.footerVisible
    backButtonVisible: false
    detailVisible: menu.fileSelected
    model: menu

    detail: Component {
        DetailPanel {
            metadata: [
                {
                    label: qsTr("Name"),
                    value: root.menu.detailName
                },
                {
                    label: qsTr("Path"),
                    value: root.menu.detailPath
                },
                {
                    label: qsTr("Type"),
                    value: root.menu.detailMimeType
                }
            ]

            FilePreview {
                anchors.fill: parent
                imageSource: root.menu.detailImageSource
                textContent: root.menu.detailTextContent
                mimeType: root.menu.detailMimeType
            }
        }
    }
}
