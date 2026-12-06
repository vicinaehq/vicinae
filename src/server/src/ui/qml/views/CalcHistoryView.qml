import QtQuick
import Vicinae

ViewPage {
    id: root

    searchPlaceholder: qsTr("Search past calculations...")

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

    CalcHistoryModel {
        id: history
        host: root.host
    }

    CalcHistoryListView {
        id: list
        anchors.fill: parent
        cmdModel: history
    }
}
