import QtQuick
import Vicinae

// A view with nothing to interact with: an icon, a title and a description.
ViewPage {
    id: root

    property string heading: ""
    property string description: ""
    property imageUrl image

    searchInteractive: false

    EmptyView {
        anchors.fill: parent
        title: root.heading
        description: root.description
        icon: root.image
    }
}
