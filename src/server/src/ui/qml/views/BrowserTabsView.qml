import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search, focus and close tabs")

    model: SectionListModel {
        BrowserTabsSection {
            playingMedia: true
        }
        BrowserTabsSection {}
    }
}
