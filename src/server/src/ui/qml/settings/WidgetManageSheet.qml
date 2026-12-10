pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Vicinae

// Manage Widgets: the row as it appears in the root search, above a live preview of every widget.
ViciModal {
    id: root

    required property WidgetCatalogModel catalog
    required property WidgetRowModel rowModel

    parent: Overlay.overlay
    width: Math.min(parent.width - 40, 830)
    height: Math.min(parent.height - 40, 636)
    padding: 20

    onOpened: root.catalog.previewing = true
    onClosed: root.catalog.previewing = false

    Shortcut {
        sequences: ["Ctrl+Return"]
        enabled: root.opened
        onActivated: root.close()
    }

    contentItem: ColumnLayout {
        spacing: 14

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 52 + Math.max(mockRow.implicitHeight, 64)
            radius: 12
            color: Theme.background
            border.color: Theme.divider
            border.width: 1

            Text {
                x: 18
                y: 16
                text: qsTr("Search for anything...")
                color: Theme.textPlaceholder
                font.pointSize: Theme.regularFontSize * 1.1
            }

            Rectangle {
                y: 51
                width: parent.width
                height: 1
                color: Theme.divider
            }

            WidgetRow {
                id: mockRow
                y: 52
                width: parent.width
                rowModel: root.rowModel
                interactive: false
                visible: root.rowModel.count > 0
            }

            Text {
                visible: root.rowModel.count === 0
                anchors.horizontalCenter: parent.horizontalCenter
                y: 52 + 24
                text: qsTr("Click widgets below to add them")
                color: Theme.textMuted
                font.pointSize: Theme.smallerFontSize
            }
        }

        Text {
            text: qsTr("Add Widgets")
            color: Theme.foreground
            font.pointSize: Theme.regularFontSize
            font.weight: Font.DemiBold
        }

        GridView {
            id: grid
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            model: root.catalog
            cellWidth: Math.floor(width / 3)
            cellHeight: 64 + 34
            boundsBehavior: Flickable.StopAtBounds

            delegate: Item {
                id: cell
                required property int index
                required property string widgetTitle
                required property string icon
                required property bool added
                required property int units
                required property string cardState
                required property var content
                required property var pageItems
                required property int page
                required property int pageCount
                required property int perPage

                width: grid.cellWidth
                height: grid.cellHeight

                Row {
                    x: 6
                    y: 4
                    spacing: 6

                    ViciImage {
                        width: 14
                        height: 14
                        anchors.verticalCenter: parent.verticalCenter
                        source: cell.icon
                    }

                    Text {
                        anchors.verticalCenter: parent.verticalCenter
                        width: cell.width - 40
                        text: cell.widgetTitle
                        color: Theme.foreground
                        font.pointSize: Theme.smallerFontSize
                        elide: Text.ElideRight
                    }
                }

                WidgetCard {
                    x: 6
                    y: 26
                    rowWidth: (cell.width - 12) * 12 / cell.units
                    height: 64
                    index: cell.index
                    units: cell.units
                    cardState: cell.cardState
                    content: cell.content
                    pageItems: cell.pageItems
                    page: cell.page
                    pageCount: cell.pageCount
                    perPage: cell.perPage
                    selected: false
                    widgetTitle: cell.widgetTitle
                    icon: cell.icon
                    preview: true
                    interactive: false
                    onActivated: root.catalog.toggle(cell.index)

                    Rectangle {
                        anchors.fill: parent
                        anchors.margins: -2
                        radius: 14
                        color: "transparent"
                        border.width: 2
                        border.color: Theme.toastSuccess
                        visible: cell.added
                    }
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true

            Text {
                Layout.fillWidth: true
                visible: root.catalog.full
                text: qsTr("Your row is full. Remove a widget to add another.")
                color: Theme.textMuted
                font.pointSize: Theme.smallerFontSize
            }

            Item {
                Layout.fillWidth: true
                visible: !root.catalog.full
            }

            ViciButton {
                text: qsTr("Done")
                radius: 8
                onClicked: root.close()
            }
        }
    }
}
