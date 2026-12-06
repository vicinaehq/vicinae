import QtQuick
import Vicinae

ViewPage {
    id: root

    searchPlaceholder: qsTr("Search for a theme...")

    function moveUp() {
        return list.moveUp();
    }
    function moveDown() {
        return list.moveDown();
    }
    function moveSectionUp() {
        return list.moveSectionUp();
    }
    function moveSectionDown() {
        return list.moveSectionDown();
    }

    ThemeListModel {
        id: themes
        host: root.host
    }

    ThemeListView {
        id: list
        anchors.fill: parent
        cmdModel: themes
    }
}
