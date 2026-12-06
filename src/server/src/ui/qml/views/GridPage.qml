pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

// A view made of a searchable grid. The model holds the sections, which provide the cells and
// the actions of the selected one.
ViewPage {
    id: root

    required property SectionGridModel model
    property alias columns: grid.columns
    property alias aspectRatio: grid.aspectRatio
    property alias showCellTitle: grid.showCellTitle
    property alias showCellSubtitle: grid.showCellSubtitle
    property alias cellDelegate: grid.cellDelegate
    property alias emptyTitle: grid.emptyTitle
    property alias emptyDescription: grid.emptyDescription
    property alias emptyIcon: grid.emptyIcon

    function moveUp() {
        return grid.moveUp();
    }
    function moveDown() {
        return grid.moveDown();
    }
    function moveLeft() {
        return grid.moveLeft();
    }
    function moveRight() {
        return grid.moveRight();
    }
    function moveSectionUp() {
        return grid.moveSectionUp();
    }
    function moveSectionDown() {
        return grid.moveSectionDown();
    }

    Binding {
        target: root.model
        property: "host"
        value: root.host
    }

    GenericGridView {
        id: grid
        anchors.fill: parent
        cmdModel: root.model
    }
}
