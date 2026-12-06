import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search commands...")

    model: ManageFallbackModel {}
}
