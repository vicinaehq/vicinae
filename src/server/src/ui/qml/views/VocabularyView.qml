pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

ListPage {
    id: root

    readonly property imageUrl wordIcon: Img.icon(BuiltinIcon.BookAntique).withBackgroundTint("blue")

    component AddWord: ViewAction {
        title: qsTr("Add Word")
        icon: Img.icon(BuiltinIcon.Plus)
        shortcut: "action.new"
        onTriggered: root.host.push("VocabularyFormView")
    }

    searchPlaceholder: qsTr("Search vocabulary...")
    emptyTitle: qsTr("No words yet")
    emptyDescription: qsTr("Words you add here help dictation spell them right.")
    emptyIcon: wordIcon

    actions: ActionPanel {
        AddWord {}
    }

    model: SectionListModel {
        Section {
            name: qsTr("Words ({count})")
            items: Dictation.vocabulary

            row: entry => ({
                        title: entry.word,
                        subtitle: entry.hint,
                        icon: root.wordIcon,
                        keywords: [entry.word],
                        accessories: [
                            {
                                text: entry.createdAt.toLocaleString(Qt.locale(), Locale.ShortFormat),
                                tooltip: qsTr("Added %1").arg(entry.createdAt.toLocaleString())
                            }
                        ]
                    })

            actions: ActionPanel {
                id: panel

                required property var item

                ViewAction {
                    title: qsTr("Copy")
                    icon: Img.icon(BuiltinIcon.CopyClipboard)
                    onTriggered: root.host.copyText(panel.item.word)
                }

                ViewAction {
                    title: qsTr("Edit Word")
                    icon: Img.icon(BuiltinIcon.Pencil)
                    shortcut: "action.edit"
                    onTriggered: root.host.push("VocabularyFormView", {
                        original: panel.item.word,
                        hint: panel.item.hint
                    })
                }

                AddWord {}

                ViewAction {
                    title: qsTr("Remove Word")
                    icon: Img.icon(BuiltinIcon.Trash)
                    shortcut: "action.remove"
                    danger: true
                    onTriggered: {
                        if (!Dictation.removeWord(panel.item.word))
                            Toast.failure(qsTr("Failed to remove word"));
                    }
                }

                ViewAction {
                    title: qsTr("Remove All Words")
                    icon: Img.icon(BuiltinIcon.Trash)
                    shortcut: "action.dangerous-remove"
                    danger: true
                    onTriggered: root.host.confirm(qsTr("Remove all words?"), qsTr("Your whole vocabulary will be lost forever."), () => {
                        Dictation.clearVocabulary();
                        Toast.success(qsTr("Vocabulary cleared"));
                    }, qsTr("Remove all"))
                }
            }
        }
    }
}
