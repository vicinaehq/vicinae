pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

GridPage {
    id: root

    searchPlaceholder: qsTr("Search for emojis and symbols...")
    columns: 8
    model: EmojiGridModel {}

    searchAccessory: CategoryFilterAccessory {
        filterSource: root.model
    }

    cellDelegate: Component {
        Item {
            id: cellRoot
            readonly property GridCell host: parent as GridCell

            ViciImage {
                anchors.fill: parent
                source: cellRoot.host?.cell?.icon ?? ""
                fillMode: Image.PreserveAspectFit
                sourceSize: Qt.size(64, 64)
            }
        }
    }
}
