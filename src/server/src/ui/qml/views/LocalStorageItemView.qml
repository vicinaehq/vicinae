import QtQuick
import Vicinae

ListPage {
    id: root

    required property string storageNamespace

    searchPlaceholder: qsTr("Search items...")

    model: SectionListModel {
        LocalStorageItemSection {
            storageNamespace: root.storageNamespace
        }
    }
}
