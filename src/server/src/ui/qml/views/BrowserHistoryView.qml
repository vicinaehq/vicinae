import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search history...")

    model: BrowserHistoryModel {}
}
