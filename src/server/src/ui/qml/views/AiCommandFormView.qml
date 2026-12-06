pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import Vicinae

ViewPage {
    id: root

    // the command to edit, or to start from when duplicating
    property string commandId: ""
    property bool duplicate: false

    readonly property AiCommandForm form: AiCommandForm {
        commandId: root.commandId
        duplicate: root.duplicate
    }

    title: form.title
    icon: form.icon
    searchInteractive: false

    actions: ActionPanel {
        preset: ActionPanel.Form

        ViewAction {
            title: root.form.submitTitle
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

        RowLayout {
            Layout.fillWidth: true
            spacing: 20

            ColumnLayout {
                id: leftColumn
                Layout.fillWidth: true
                Layout.preferredWidth: 3
                Layout.alignment: Qt.AlignTop
                spacing: 12

                FormField {
                    id: nameField
                    stacked: true
                    label: qsTr("Name")
                    error: root.form.nameError

                    FormTextInput {
                        text: root.form.name
                        placeholder: qsTr("Fix Spelling and Grammar")
                        hasError: nameField.error !== ""
                        onTextEdited: root.form.name = text
                    }
                }

                FormField {
                    id: promptField
                    stacked: true
                    label: qsTr("Prompt")
                    error: root.form.promptError
                    info: qsTr("Type { to insert the selected text, the clipboard or an argument. When pasted, the response replaces the selection if there is one.")

                    FormTextArea {
                        // fills what the form has left, the text scrolls inside when it needs more
                        readonly property int rows: Math.max(5, Math.floor((formView.usableHeight - formView.padding * 2 - nameField.height - leftColumn.spacing - promptField.stackedChromeHeight - _verticalPadding * 2) / _lineHeight))
                        minRows: rows
                        maxRows: rows
                        text: root.form.prompt
                        placeholder: qsTr("Fix the spelling and grammar of {selection}. Keep my wording and tone.")
                        completions: root.form.promptCompletions
                        highlighter: PlaceholderHighlight {}
                        hasError: promptField.error !== ""
                        onTextEdited: root.form.prompt = text
                    }
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.preferredWidth: 2
                Layout.alignment: Qt.AlignTop
                spacing: 12

                FormField {
                    id: modelField
                    stacked: true
                    label: qsTr("Model")
                    error: root.form.modelError

                    SearchableDropdown {
                        items: root.form.modelItems
                        currentItem: root.form.currentModel
                        hasError: modelField.error !== ""
                        onActivated: item => root.form.selectModel(item)
                    }
                }

                FormField {
                    stacked: true
                    label: qsTr("Output")

                    SearchableDropdown {
                        items: root.form.outputItems
                        currentItem: root.form.currentOutput
                        onActivated: item => root.form.selectOutput(item)
                    }
                }

                FormField {
                    stacked: true
                    label: qsTr("Icon")

                    SearchableDropdown {
                        model: root.form.iconModel
                        currentItem: root.form.selectedIcon
                        onActivated: item => root.form.selectIcon(item)
                    }
                }
            }
        }
    }
}
