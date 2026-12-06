import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Select a web browser...")

    model: SectionListModel {
        DefaultBrowserSection {}
    }
}
