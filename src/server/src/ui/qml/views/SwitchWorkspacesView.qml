import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: Qt.platform.os === "windows" ? qsTr("Search desktops...") : qsTr("Search workspaces...")

    model: SectionListModel {
        SwitchWorkspacesSection {}
    }
}
