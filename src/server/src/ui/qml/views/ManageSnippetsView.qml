import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search for snippets...")
    emptyTitle: qsTr("No snippets")
    emptyDescription: qsTr("Create a snippet to get started")
    emptyIcon: Img.icon(BuiltinIcon.Snippets)

    model: SectionListModel {
        ManageSnippetsSection {}
    }
}
