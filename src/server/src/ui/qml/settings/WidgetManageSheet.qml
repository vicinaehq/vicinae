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

    // a widget dragged from the catalog: its preview, which the image copies, and its id
    property WidgetCard draggedCard: null
    property string draggedId
    readonly property bool draggingIn: draggedCard !== null
    // set for a moment by Escape, to drop the pointer's grab
    property bool cancelling: false

    // Escape ends a drag instead of closing the sheet
    closePolicy: root.draggingIn || root.rowModel.dragging ? Popup.NoAutoClose : Popup.CloseOnEscape | Popup.CloseOnPressOutside

    onOpened: root.catalog.previewing = true
    onClosed: {
        root.cancelDrag();
        root.catalog.previewing = false;
    }

    function startDrag(widgetId: string, card: WidgetCard) {
        draggedId = widgetId;
        draggedCard = card;
        const origin = card.mapToItem(dragLayer, 0, 0);
        dragImage.home = Qt.rect(origin.x, origin.y, card.width, card.height);
        dragImage.grabX = 0;
        dragImage.grabY = 0;
        dragImage.flying = false;
        dragImage.x = origin.x;
        dragImage.y = origin.y;
        dragImage.width = card.width;
    }

    // `position` is where the pointer holds the image, in the sheet's coordinates; `start` where it was pressed
    function moveDrag(position: point, start: point) {
        if (!draggingIn)
            return;
        if (dragImage.grabX === 0 && dragImage.grabY === 0) {
            dragImage.grabX = (start.x - dragImage.home.x) / dragImage.home.width;
            dragImage.grabY = start.y - dragImage.home.y;
        }
        const header = rowFrame.mapFromItem(dragLayer, position.x, position.y);
        // as in Raycast, the row makes room once the widget is within about 70 pt of it
        const near = header.y >= 0 && header.y <= rowFrame.height + 70 && header.x >= 0 && header.x <= rowFrame.width;
        if (near) {
            const local = mockRow.mapFromItem(dragLayer, position.x, position.y);
            mockRow.showIncoming(mockRow.slotAt(local.x));
            // no wider than 9 of the 12 columns: over an empty row it widens to the full row as it drops
            dragImage.width = Math.min(mockRow.incomingSlot.width, mockRow.columnsWidth(9));
        } else {
            mockRow.hideIncoming(true);
            dragImage.width = dragImage.home.width;
        }
        dragImage.x = position.x - dragImage.grabX * dragImage.width;
        dragImage.y = position.y - dragImage.grabY;
    }

    function finishDrag() {
        if (!draggingIn)
            return;
        if (mockRow.incomingAt >= 0) {
            // it settles into the slot it opened, and the row takes it
            // taken before the gap closes: the slot is read live
            const slot = mockRow.incomingSlot;
            const origin = mockRow.mapToItem(dragLayer, slot.x, slot.y);
            const target = Qt.rect(origin.x, origin.y, slot.width, slot.height);
            const at = mockRow.incomingAt;
            mockRow.landing = true;
            mockRow.hideIncoming(false);
            root.rowModel.insert(root.draggedId, at);
            dragImage.flyTo(target, 300);
        } else {
            // it flies back to its place in the catalog
            dragImage.flyTo(dragImage.home, 650);
        }
    }

    // Escape: the image is gone at once, the catalog shows the widget again and the gap closes
    function cancelDrag() {
        if (!draggingIn)
            return;
        mockRow.hideIncoming(true);
        dragImage.landed();
        cancelling = true;
        Qt.callLater(() => cancelling = false);
    }

    Shortcut {
        sequences: [StandardKey.Cancel]
        enabled: root.opened && (root.draggingIn || root.rowModel.dragging)
        onActivated: {
            root.cancelDrag();
            root.rowModel.cancelDrag();
        }
    }

    Shortcut {
        sequences: ["Ctrl+Return"]
        enabled: root.opened
        onActivated: root.close()
    }

    contentItem: Item {
        ColumnLayout {
            anchors.fill: parent
            spacing: 14

            Rectangle {
                id: rowFrame
                Layout.fillWidth: true
                // a card dragged out of the row passes over the catalog
                z: root.rowModel.dragging ? 1 : 0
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
                    editable: true
                    removable: true
                    visible: root.rowModel.count > 0 || root.draggingIn
                }

                Text {
                    visible: root.rowModel.count === 0 && mockRow.incomingAt < 0
                    anchors.horizontalCenter: parent.horizontalCenter
                    y: 52 + 24
                    text: qsTr("Drag widgets here, or click them below")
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
                // the wheel scrolls it, a press drags a widget
                acceptedButtons: Qt.NoButton

                delegate: Item {
                    id: cell
                    required property int index
                    required property string widgetId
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

                    // when the row is full, a widget that isn't in it says why it can't be added
                    HoverHandler {
                        id: cellHover
                    }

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
                            text: cellHover.hovered && root.catalog.full && !cell.added ? qsTr("Row is full") : cell.widgetTitle
                            color: Theme.foreground
                            font.pointSize: Theme.smallerFontSize
                            elide: Text.ElideRight
                        }
                    }

                    WidgetCard {
                        id: catalogCard
                        x: 6
                        y: 26
                        // the image carries it while it's dragged
                        opacity: root.draggedCard === catalogCard ? 0 : 1
                        width: cell.width - 12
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

                        // a widget not yet in the row can be dragged into it;
                        // as in Raycast, up to 3 pt of movement is still a click
                        DragHandler {
                            enabled: !cell.added && !root.catalog.full && !root.cancelling && (!root.draggingIn || root.draggedCard === catalogCard)
                            target: null
                            dragThreshold: 3
                            cursorShape: Qt.ClosedHandCursor
                            onActiveChanged: {
                                if (active)
                                    root.startDrag(cell.widgetId, catalogCard);
                                else if (root.draggedCard === catalogCard)
                                    root.finishDrag();
                            }
                            onCentroidChanged: {
                                if (active && root.draggedCard === catalogCard)
                                    root.moveDrag(dragLayer.mapFromItem(null, centroid.scenePosition), dragLayer.mapFromItem(null, centroid.scenePressPosition));
                            }
                        }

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

        // the dragged widget, over everything in the sheet
        Item {
            id: dragLayer
            anchors.fill: parent
            z: 10

            WidgetCard {
                id: dragImage

                property rect home
                // where the pointer holds it: a share of its width, and pixels from its top
                property real grabX: 0
                property real grabY: 0
                property bool flying: false
                readonly property WidgetCard source: root.draggedCard

                function flyTo(target: rect, duration: int) {
                    flying = true;
                    flight.duration = duration;
                    flyX.to = target.x;
                    flyY.to = target.y;
                    flyWidth.to = target.width;
                    flight.restart();
                }

                function landed() {
                    flight.stop();
                    flying = false;
                    mockRow.landing = false;
                    root.draggedCard = null;
                }

                visible: source !== null
                height: 64
                lifted: true
                // Raycast drags the widget's icon on a blank card, not its content
                blank: true
                index: -1
                units: source?.units ?? 4
                cardState: source?.cardState ?? ""
                content: source?.content ?? ({})
                pageItems: source?.pageItems ?? []
                page: source?.page ?? 0
                pageCount: source?.pageCount ?? 1
                perPage: source?.perPage ?? 1
                selected: false
                widgetTitle: source?.widgetTitle ?? ""
                icon: source?.icon ?? ""
                preview: true
                interactive: false

                Behavior on width {
                    enabled: !dragImage.flying
                    NumberAnimation {
                        duration: mockRow.incomingDuration
                        easing.type: Easing.OutExpo
                    }
                }

                ParallelAnimation {
                    id: flight
                    property int duration: 300
                    NumberAnimation {
                        id: flyX
                        target: dragImage
                        property: "x"
                        duration: flight.duration
                        easing.type: Easing.OutCubic
                    }
                    NumberAnimation {
                        id: flyY
                        target: dragImage
                        property: "y"
                        duration: flight.duration
                        easing.type: Easing.OutCubic
                    }
                    NumberAnimation {
                        id: flyWidth
                        target: dragImage
                        property: "width"
                        duration: flight.duration
                        easing.type: Easing.OutCubic
                    }
                    onFinished: dragImage.landed()
                }
            }
        }
    }
}
