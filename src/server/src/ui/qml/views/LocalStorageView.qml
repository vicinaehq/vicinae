import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search namespaces...")

    model: SectionListModel {
        LocalStorageNamespaceSection {}
    }
}
