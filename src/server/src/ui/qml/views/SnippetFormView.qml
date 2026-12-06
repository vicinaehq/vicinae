pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import Vicinae

FormPage {
    id: root

    // the snippet that is edited or duplicated
    property snippet source
    property int mode: Snippets.Create

    readonly property bool editing: mode === Snippets.Edit
    property snippetSaveResult result
    property var apps: source.apps

    readonly property var contentCompletions: [
        {
            iconSource: Img.icon(BuiltinIcon.TextCursor).toString(),
            title: qsTr("Cursor Position"),
            value: "cursor"
        },
        {
            iconSource: Img.icon(BuiltinIcon.CopyClipboard).toString(),
            title: qsTr("Clipboard Text"),
            value: "clipboard"
        },
        {
            iconSource: Img.icon(BuiltinIcon.Fingerprint).toString(),
            title: "UUID",
            value: "uuid"
        },
        {
            iconSource: Img.icon(BuiltinIcon.Calendar).toString(),
            title: qsTr("Date"),
            value: "date",
            template: "{date format=\"yyyy-MM-dd hh:mm\"}",
            cursorOffset: 30
        },
        {
            iconSource: Img.icon(BuiltinIcon.TextCursor).toString(),
            title: qsTr("Argument"),
            value: "argument",
            template: "{argument name=\"\"}",
            cursorOffset: 16
        },
        {
            iconSource: Img.icon(Qt.platform.os === "windows" ? BuiltinIcon.Powershell : BuiltinIcon.Terminal).toString(),
            title: Qt.platform.os === "windows" ? qsTr("PowerShell Command") : qsTr("Shell Command"),
            value: "shell",
            template: "{shell code=\"\"}",
            cursorOffset: 13
        }
    ]

    title: {
        if (mode === Snippets.Edit)
            return qsTr("Edit \"%1\"").arg(source.name);
        if (mode === Snippets.Duplicate)
            return qsTr("Duplicate \"%1\"").arg(source.name);
        return "";
    }

    actions: ActionPanel {
        ViewAction {
            title: qsTr("Submit")
            icon: Img.icon(BuiltinIcon.EnterKey)
            onTriggered: root.submit()
        }
    }

    function submit() {
        const saved = Snippets.save({
            id: root.editing ? root.source.id : "",
            name: titleInput.text,
            content: contentInput.text,
            keyword: keywordInput.text,
            expandAsWord: expandAsWord.checked,
            voicePhrase: voicePhraseInput.text,
            apps: root.apps
        });

        root.result = saved;
        if (!saved.ok) {
            Toast.failure(saved.failure !== "" ? saved.failure : qsTr("Validation failed"));
            return;
        }

        Toast.success(root.editing ? qsTr("Snippet updated") : qsTr("Snippet successfully created"));
        root.pop();
    }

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
                id: titleField
                stacked: true
                label: qsTr("Title")
                error: root.result.nameError

                FormTextInput {
                    id: titleInput
                    text: root.mode === Snippets.Duplicate ? qsTr("Copy of %1").arg(root.source.name) : root.source.name
                    placeholder: qsTr("Euro symbol")
                    hasError: titleField.error !== ""
                }
            }

            FormField {
                id: contentField
                stacked: true
                label: qsTr("Content")
                error: root.result.contentError
                info: qsTr("You can use {dynamic placeholders} to make the content dynamic: <a href=\"https://docs.vicinae.com/snippets\">learn more</a>.")

                FormTextArea {
                    id: contentInput
                    // fills what the form has left, the text scrolls inside when it needs more
                    readonly property int rows: Math.max(5, Math.floor((root.form.usableHeight - root.form.padding * 2 - titleField.height - leftColumn.spacing - contentField.stackedChromeHeight - _verticalPadding * 2) / _lineHeight))
                    minRows: rows
                    maxRows: rows
                    text: root.source.content
                    placeholder: "€"
                    completions: root.contentCompletions
                    highlighter: PlaceholderHighlight {}
                    hasError: contentField.error !== ""
                }
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.preferredWidth: 2
            Layout.alignment: Qt.AlignTop
            spacing: 12

            FormField {
                id: keywordField
                stacked: true
                label: qsTr("Keyword")
                error: root.result.keywordError
                info: Snippets.serverRunning ? qsTr("Typing this keyword anywhere will result in it being replaced by the content of the snippet.") : qsTr("The snippet server is not running. Keyword expansion is unavailable. <a href=\"https://docs.vicinae.com/snippets\">Learn more</a>.")

                FormTextInput {
                    id: keywordInput
                    text: root.source.keyword
                    placeholder: ":!euro"
                    hasError: keywordField.error !== ""
                    readOnly: !Snippets.serverRunning
                }
            }

            FormField {
                stacked: true
                info: qsTr("If a keyword is typed, it will only be expanded after space or punctuation.")
                visible: Snippets.serverRunning && keywordInput.text !== ""

                FormCheckbox {
                    id: expandAsWord
                    label: qsTr("Expand as word")
                    checked: root.source.expandAsWord
                }
            }

            FormField {
                id: voicePhraseField
                stacked: true
                label: qsTr("Voice phrase")
                error: root.result.voicePhraseError
                info: qsTr("Dictating exactly this phrase inserts the snippet instead.")

                FormTextInput {
                    id: voicePhraseInput
                    leadingIcon: Img.icon(BuiltinIcon.Microphone).withFillColor(Theme.textMuted)
                    text: root.source.voicePhrase
                    placeholder: qsTr("euro symbol")
                    hasError: voicePhraseField.error !== ""
                }
            }

            FormField {
                stacked: true
                label: qsTr("Applications")
                info: qsTr("Restrict the keyword and voice phrase to specific applications. By default, they work everywhere.")
                visible: (Snippets.serverRunning && keywordInput.text !== "") || voicePhraseInput.text !== ""

                FormAppSelector {
                    model: root.apps
                    appsModel: appSelector.model
                    placeholder: qsTr("+ Add app…")
                    emptyText: ""
                    onChanged: apps => root.apps = apps
                }
            }
        }
    }

    AppSelectorModel {
        id: appSelector
    }
}
