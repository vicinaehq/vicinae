import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search icons...")

    model: SectionListModel {
        BuiltinIconsSection {}
    }
}
