import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Select a terminal emulator...")

    model: SectionListModel {
        DefaultTerminalSection {}
    }
}
