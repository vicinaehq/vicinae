pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import Vicinae

ViewPage {
    id: root

    // the style to edit, empty to create one
    property string styleId: ""

    readonly property DictationStyleForm form: DictationStyleForm {
        styleId: root.styleId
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
                        placeholder: qsTr("Clean up")
                        hasError: nameField.error !== ""
                        onTextEdited: root.form.name = text
                    }
                }

                FormField {
                    id: instructionsField
                    stacked: true
                    label: qsTr("Instructions")
                    error: root.form.instructionsError

                    FormTextArea {
                        id: instructionsInput
                        // fills what the form has left, the text scrolls inside when it needs more
                        readonly property int rows: Math.max(5, Math.floor((formView.usableHeight - formView.padding * 2 - nameField.height - leftColumn.spacing - instructionsField.stackedChromeHeight - _verticalPadding * 2) / _lineHeight))
                        minRows: rows
                        maxRows: rows
                        text: root.form.instructions
                        placeholder: qsTr("Fix grammar and remove filler words. Keep my wording.")
                        hasError: instructionsField.error !== ""
                        onTextEdited: root.form.instructions = text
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
                    label: qsTr("Applications")
                    error: root.form.appsError
                    info: qsTr("Used when you finish dictating in one of these apps.")

                    FormAppSelector {
                        model: root.form.apps
                        appsModel: root.form.appSelectorModel.model
                        placeholder: qsTr("+ Add app…")
                        emptyText: ""
                        onChanged: apps => root.form.apps = apps
                    }
                }

                FormField {
                    stacked: true
                    info: qsTr("Used in apps that have no style of their own.")

                    FormCheckbox {
                        label: qsTr("Use as default")
                        checked: root.form.useAsDefault
                        onToggled: root.form.useAsDefault = checked
                    }
                }
            }
        }
    }
}
