import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search apps...")

    model: SectionListModel {
        BrowseAppsSection {}
    }
}
