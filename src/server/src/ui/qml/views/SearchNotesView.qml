pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search notes…")
    emptyTitle: qsTr("No notes found")
    emptyDescription: qsTr("Create a note to start writing.")
    emptyIcon: Img.icon(BuiltinIcon.Feather).withBackgroundTint("yellow")

    searchAccessory: Component {
        CategoryFilterAccessory {
            filterSource: notes
        }
    }

    model: SectionListModel {
        NotesSection {
            id: notes
        }
    }
}
