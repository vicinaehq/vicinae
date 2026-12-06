pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

FormPage {
    id: root

    property var errors: ({})

    actions: ActionPanel {
        ViewAction {
            title: qsTr("Create extension")
            icon: Img.icon(BuiltinIcon.EnterKey)
            onTriggered: root.submit()
        }
    }

    function submit() {
        const result = Developer.createExtension({
            author: author.text,
            title: extensionTitle.text,
            description: description.text,
            location: location.selectedPaths[0] ?? "",
            commandTitle: commandTitle.text,
            commandDescription: commandDescription.text,
            templateId: template.currentItem.id
        });

        root.errors = result.errors ?? {};
        if (result.errors) {
            Toast.failure(qsTr("Form has errors"));
        } else if (result.failed) {
            Toast.failure(qsTr("Failed to create extension"));
        } else {
            root.host.replace("CreateExtensionSuccessView", {
                summary: result.summary,
                path: result.path
            });
        }
    }

    FormField {
        id: authorField
        label: qsTr("Author")
        error: root.errors.author ?? ""
        info: qsTr('If you plan on submitting your extension to the <a href="vicinae://launch/core/store">Vicinae store</a>, this must exactly match your GitHub handle. Otherwise, you can set it to anything.')

        FormTextInput {
            id: author
            placeholder: qsTr("Username")
            hasError: authorField.error !== ""
        }
    }

    FormSeparator {}

    FormField {
        id: extTitleField
        label: qsTr("Extension Title")
        error: root.errors.title ?? ""

        FormTextInput {
            id: extensionTitle
            placeholder: qsTr("My Extension")
            hasError: extTitleField.error !== ""
        }
    }

    FormField {
        id: descriptionField
        label: qsTr("Description")
        error: root.errors.description ?? ""
        topAlignLabel: true

        FormTextArea {
            id: description
            placeholder: qsTr("An extension that does super cool things")
            hasError: descriptionField.error !== ""
        }
    }

    FormField {
        id: locationField
        label: qsTr("Location")
        error: root.errors.location ?? ""

        FormFilePicker {
            id: location
            canChooseFiles: false
            canChooseDirectories: true
            hasError: locationField.error !== ""
            onPathsChanged: paths => selectedPaths = paths
        }
    }

    FormSeparator {}

    FormField {
        id: cmdTitleField
        label: qsTr("Command Title")
        error: root.errors.commandTitle ?? ""

        FormTextInput {
            id: commandTitle
            placeholder: qsTr("My Wonderful Command")
            hasError: cmdTitleField.error !== ""
        }
    }

    FormField {
        id: cmdDescField
        label: qsTr("Description")
        error: root.errors.commandDescription ?? ""
        topAlignLabel: true

        FormTextArea {
            id: commandDescription
            placeholder: qsTr("My command does this, and that...")
            hasError: cmdDescField.error !== ""
        }
    }

    FormField {
        label: qsTr("Template")

        SearchableDropdown {
            id: template

            model: CompletionModel {
                Component.onCompleted: setItems(Developer.extensionTemplates)
            }
            currentItem: Developer.extensionTemplates[0]
            onActivated: item => currentItem = item
        }
    }
}
