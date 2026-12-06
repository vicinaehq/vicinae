pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

// A view made of a form. The fields hold the state, the view submits it to a service itself.
ViewPage {
    id: root

    default property alias contentData: form.contentData
    readonly property alias form: form

    searchInteractive: false

    Binding {
        target: root.actions
        property: "preset"
        value: ActionPanel.Form
        when: root.actions !== null
    }

    FormView {
        id: form
        anchors.fill: parent
        Component.onCompleted: Qt.callLater(form.focusFirst)
    }
}
