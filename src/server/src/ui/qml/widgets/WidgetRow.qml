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

    implicitHeight: cardHeight + 2 * inset

    Repeater {
        model: root.rowModel

        WidgetCard {
            required property int offset

            rowWidth: root.rowWidth - root.gap * (root.rowModel.count - 1)
            interactive: root.interactive
            onActivated: root.rowModel.activate(index)
            x: root.inset + rowWidth * offset / 12 + index * root.gap
            y: root.inset
            height: root.cardHeight
        }
    }
}
