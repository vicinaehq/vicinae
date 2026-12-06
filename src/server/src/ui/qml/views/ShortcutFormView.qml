pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

ViewPage {
    id: root

    // the shortcut to edit, or to start from when duplicating
    property string shortcutId: ""
    property bool duplicate: false
    // what a new shortcut starts with
    property string name: ""
    property string link: ""
    property string app: ""
    property string shortcutIcon: ""

    readonly property ShortcutForm form: ShortcutForm {
        shortcutId: root.shortcutId
        duplicate: root.duplicate
        name: root.name
        link: root.link
        app: root.app
        icon: root.shortcutIcon
    }

    title: form.title
    searchInteractive: false

    actions: ActionPanel {
        preset: ActionPanel.Form

        ViewAction {
            title: qsTr("Submit")
            icon: Img.icon(BuiltinIcon.EnterKey)
            onTriggered: {
                if (root.form.submit())
                    root.pop();
            }
        }
    }

    FormView {
        id: formView
        anchors.fill: parent
        Component.onCompleted: Qt.callLater(formView.focusFirst)

        FormField {
            label: qsTr("Name")

            FormTextInput {
                text: root.form.name
                placeholder: qsTr("Shortcut Name")
                onTextEdited: root.form.name = text
            }
        }

        FormField {
            id: urlField
            label: "URL"
            error: root.form.linkError
            info: qsTr("The URL that will be opened by the specified app. You can make it dynamic by using placeholders such as {argument}.")

            FormTextInput {
                id: linkInput
                text: root.form.link
                placeholder: "https://google.com/search?q={argument}"
                completions: root.form.linkCompletions
                highlighter: PlaceholderHighlight {}
                hasError: urlField.error !== ""

                onTextEdited: root.form.link = text

                onEditingChanged: {
                    if (!editing)
                        root.form.handleLinkBlurred();
                }
            }
        }

        FormSeparator {}

        FormField {
            id: appField
            label: qsTr("Open with")
            error: root.form.appError

            SearchableDropdown {
                model: root.form.appSelectorModel.model
                currentItem: root.form.selectedApp
                hasError: appField.error !== ""
                onActivated: item => root.form.selectApp(item)
            }
        }

        FormField {
            id: iconField
            label: qsTr("Icon")
            error: root.form.iconError

            SearchableDropdown {
                model: root.form.iconModel
                currentItem: root.form.selectedIcon
                hasError: iconField.error !== ""
                onActivated: item => root.form.selectIcon(item)
            }
        }
    }
}
