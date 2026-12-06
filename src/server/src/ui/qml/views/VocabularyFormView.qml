pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

FormPage {
    id: root

    // the word being edited, empty to add one
    property string original: ""
    property string hint: ""
    readonly property bool editing: original !== ""
    property var result: ({})

    title: editing ? qsTr("Edit Word") : qsTr("Add Word to Vocabulary")
    icon: Img.icon(BuiltinIcon.BookAntique).withBackgroundTint("blue").withBadge(BuiltinIcon.Plus)

    actions: ActionPanel {
        ViewAction {
            title: root.editing ? qsTr("Save Word") : qsTr("Add Word")
            icon: Img.icon(BuiltinIcon.Plus)
            onTriggered: root.submit()
        }
    }

    function submit() {
        root.result = Dictation.saveWord(root.original, wordInput.text, hintInput.text);
        if (root.result.failure)
            Toast.failure(root.result.failure);
        if (!root.result.ok)
            return;

        Toast.success(root.editing ? qsTr("Word saved") : qsTr("Added to vocabulary"));
        root.pop();
    }

    FormField {
        id: wordField
        label: qsTr("Word")
        error: root.result.wordError ?? ""
        info: qsTr("A name, term or acronym you dictate often and want transcribed exactly this way.")

        FormTextInput {
            id: wordInput
            text: root.original
            placeholder: qsTr("Vicinae")
            hasError: wordField.error !== ""
        }
    }

    FormField {
        id: hintField
        label: qsTr("Hint")
        error: root.result.hintError ?? ""
        info: qsTr("Optional. Helps rewrite styles understand this word, such as who a name refers to. Not used for transcription.")

        FormTextArea {
            id: hintInput
            minRows: 3
            maxRows: 3
            text: root.hint
            placeholder: qsTr("A launcher app, often misheard as \"Vicinity\"")
            hasError: hintField.error !== ""
        }
    }
}
