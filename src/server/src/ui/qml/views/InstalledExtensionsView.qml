import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search extensions...")

    model: SectionListModel {
        InstalledExtensionsSection {}
    }
}
