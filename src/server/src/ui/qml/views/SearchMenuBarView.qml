import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Filter by menu item title...")

    model: MenuBarSearchModel {}
}
