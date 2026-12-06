import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search open window...")

    model: SectionListModel {
        SwitchWindowsSection {}
    }
}
