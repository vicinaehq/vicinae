pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

// The code that pushes this form handles "save" and tells whether the keywords could be stored.
FormPage {
    id: root

    required property string keywords
    required property string infoText

    actions: ActionPanel {
        ViewAction {
            title: qsTr("Submit")
            icon: Img.icon(BuiltinIcon.EnterKey)
            onTriggered: root.submit()
        }
    }

    Component.onCompleted: Qt.callLater(() => textArea.selectAll())

    function submit() {
        if (!root.host.call("save", textArea.text)) {
            Toast.failure(qsTr("Failed to edit keywords"));
            return;
        }
        Toast.success(qsTr("Keywords edited"));
        root.pop();
    }

    FormField {
        label: qsTr("Keywords")
        info: root.infoText
        topAlignLabel: true

        FormTextArea {
            id: textArea
            text: root.keywords
        }
    }
}
