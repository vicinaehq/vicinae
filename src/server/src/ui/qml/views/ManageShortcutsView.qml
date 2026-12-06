import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search shortcuts...")

    model: SectionListModel {
        ManageShortcutsSection {}
    }
}
