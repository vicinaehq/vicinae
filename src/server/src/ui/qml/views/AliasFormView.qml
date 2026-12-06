pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

FormPage {
    id: root

    required property string entrypoint
    readonly property rootItemInfo item: RootItems.item(entrypoint)

    title: qsTr("Set alias - %1").arg(item.title)
    icon: item.icon

    actions: ActionPanel {
        ViewAction {
            title: qsTr("Submit")
            icon: Img.icon(BuiltinIcon.EnterKey)
            onTriggered: root.submit()
        }
    }

    function submit() {
        if (!RootItems.setAlias(root.entrypoint, aliasInput.text)) {
            Toast.failure(qsTr("Failed to modify alias"));
            return;
        }
        Toast.success(qsTr("Alias modified"));
        root.pop();
    }

    FormField {
        label: qsTr("Alias")
        info: qsTr("Additional words to index this item against")

        FormTextInput {
            id: aliasInput
            text: root.item.alias
        }
    }
}
