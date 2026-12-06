import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Filter conversations...")

    model: SectionListModel {
        ConversationHistorySection {}
    }
}
