import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search tray items...")

    model: SectionListModel {
        SearchTraySection {}
    }
}
