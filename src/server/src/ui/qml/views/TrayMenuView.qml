import QtQuick
import Vicinae

ListPage {
    id: root

    required property string itemKey
    required property string itemTitle

    title: itemTitle
    searchPlaceholder: qsTr("Search menu...")

    model: SectionListModel {
        TrayMenuSection {
            itemKey: root.itemKey
        }
    }
}
