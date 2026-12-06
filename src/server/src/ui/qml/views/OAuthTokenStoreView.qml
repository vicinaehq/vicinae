import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search token sets...")

    model: SectionListModel {
        OAuthTokenStoreSection {}
    }
}
