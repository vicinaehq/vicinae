pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

// The widget cards of the root search, between the search bar and the results.
Item {
    id: root

    required property WidgetRowModel rowModel
    property bool interactive: true
    readonly property int inset: 8
    readonly property int gap: 8
    readonly property int cardHeight: 64
    readonly property real rowWidth: width - 2 * inset
    readonly property real unitWidth: (rowWidth - gap * (rowModel.count - 1)) / 12
    // the cards that make room for a dragged one slide as they do in Raycast (measured: about 350 ms, decelerating
    // hard); keyboard moves are instant
    readonly property int reflowDuration: 350

    // a drag: the card being moved, the slot it would drop into, and where the pointer holds it
    property int dragFrom: -1
    property int dragTo: -1
    property real dragX: 0
    property real dragStartX: 0
    // a resize from the edge between two cards: the sizes the row would take
    property int resizeIndex: -1
    property real resizeLeft: 0
    property var previewSizes: []
    // set for a moment by Escape, to drop the pointer's grab
    property bool cancelling: false

    readonly property var sizes: previewSizes.length > 0 ? previewSizes : rowModel.sizes
    // the order the cards are drawn in: a dragged card leaves its place for the slot it would drop into
    readonly property var order: {
        const order = [...Array(sizes.length).keys()];
        if (dragFrom >= 0 && dragTo >= 0 && dragFrom !== dragTo) {
            order.splice(dragFrom, 1);
            order.splice(dragTo, 0, dragFrom);
        }
        return order;
    }
    // where each card's slot starts and how wide it is, on whole pixels so that edges stay sharp
    readonly property var slotX: slots.x
    readonly property var slotWidth: slots.width
    readonly property var slots: {
        const x = [];
        const width = [];
        let left = inset;
        for (const card of order) {
            const right = left + sizes[card] * unitWidth;
            x[card] = Math.round(left);
            width[card] = Math.round(right) - Math.round(left);
            left = right + gap;
        }
        return {
            x,
            width
        };
    }

    implicitHeight: cardHeight + 2 * inset

    function startDrag(index: int, x: real) {
        dragStartX = x;
        dragX = x;
        dragFrom = index;
        dragTo = index;
        rowModel.dragging = true;
    }

    function moveDrag(dx: real) {
        const width = sizes[dragFrom] * unitWidth;
        dragX = Math.round(Math.max(inset, Math.min(dragStartX + dx, inset + rowWidth - width)));
        // the slot whose left edge is closest to the dragged card's
        const others = order.filter(card => card !== dragFrom);
        let best = 0;
        let bestDistance = Infinity;
        let left = inset;
        for (let slot = 0; slot <= others.length; ++slot) {
            const distance = Math.abs(left - dragX);
            if (distance < bestDistance) {
                best = slot;
                bestDistance = distance;
            }
            if (slot < others.length)
                left += sizes[others[slot]] * unitWidth + gap;
        }
        dragTo = best;
    }

    function finishDrag() {
        const from = dragFrom;
        const to = dragTo;
        dragFrom = -1;
        dragTo = -1;
        rowModel.dragging = false;
        if (from !== to)
            rowModel.moveTo(from, to);
    }

    function startResize(index: int) {
        resizeIndex = index;
        resizeLeft = slotX[index];
        rowModel.dragging = true;
    }

    function moveResize(x: real) {
        previewSizes = rowModel.nearestSizes(resizeIndex, (x - resizeLeft + gap / 2) / unitWidth);
    }

    function finishResize() {
        const index = resizeIndex;
        const sizes = previewSizes;
        resizeIndex = -1;
        previewSizes = [];
        rowModel.dragging = false;
        if (index >= 0 && sizes.length > 0)
            rowModel.setSize(index, sizes[index]);
    }

    Connections {
        target: root.rowModel

        // the row goes back as it was, and the rest of the gesture is ignored
        function onDragCancelled() {
            root.dragFrom = -1;
            root.dragTo = -1;
            root.resizeIndex = -1;
            root.previewSizes = [];
            root.cancelling = true;
            Qt.callLater(() => root.cancelling = false);
        }
    }

    Repeater {
        model: root.rowModel

        WidgetCard {
            id: card

            readonly property bool dragged: root.dragFrom === index
            property bool settling: false

            width: root.slotWidth[index] ?? 0
            interactive: root.interactive
            lifted: card.dragged
            pointerBusy: root.rowModel.dragging
            blank: root.resizeIndex >= 0
            onActivated: {
                if (root.interactive)
                    root.rowModel.activate(index);
            }
            onItemActivated: position => {
                if (root.interactive)
                    root.rowModel.activateItem(index, position);
            }
            onPageRequested: (page, direction) => {
                card.slidePage(direction);
                root.rowModel.setPage(index, page);
            }
            onContextRequested: {
                root.rowModel.select(index);
                if (!Launcher.actionPanel.open)
                    Launcher.actionPanel.toggle(true);
            }
            x: dragged ? root.dragX : (root.slotX[index] ?? root.inset)
            y: root.inset
            z: dragged ? 3 : settling ? 2 : 0
            height: root.cardHeight

            Behavior on x {
                enabled: !card.dragged && (card.settling || root.dragFrom >= 0)
                NumberAnimation {
                    duration: root.reflowDuration
                    easing.type: Easing.OutExpo
                }
            }

            Timer {
                id: settle
                interval: root.reflowDuration
                onTriggered: card.settling = false
            }

            DragHandler {
                enabled: root.interactive && root.resizeIndex < 0 && !root.cancelling
                target: null
                yAxis.enabled: false
                // as in Raycast: up to 3 pt of movement is still a click
                dragThreshold: 3
                cursorShape: Qt.ClosedHandCursor
                onActiveChanged: {
                    if (active) {
                        root.startDrag(card.index, card.x);
                    } else if (root.dragFrom === card.index) {
                        card.settling = true;
                        settle.restart();
                        root.finishDrag();
                    }
                }
                onActiveTranslationChanged: {
                    if (active && root.dragFrom === card.index)
                        root.moveDrag(activeTranslation.x);
                }
            }
        }
    }

    // the edges between cards resize them
    Repeater {
        model: root.interactive && root.dragFrom < 0 ? Math.max(0, root.rowModel.count - 1) : 0

        Item {
            id: edge
            required property int index

            x: (root.slotX[index] ?? 0) + (root.slotWidth[index] ?? 0) - 3
            y: root.inset
            z: 4
            width: root.gap + 6
            height: root.cardHeight

            HoverHandler {
                cursorShape: Qt.SizeHorCursor
            }

            DragHandler {
                enabled: !root.cancelling
                target: null
                yAxis.enabled: false
                dragThreshold: 1
                cursorShape: Qt.SizeHorCursor
                onActiveChanged: {
                    if (active)
                        root.startResize(edge.index);
                    else if (root.resizeIndex === edge.index)
                        root.finishResize();
                }
                onCentroidChanged: {
                    if (active && root.resizeIndex === edge.index)
                        root.moveResize(root.mapFromItem(null, centroid.scenePosition).x);
                }
            }
        }
    }
}
