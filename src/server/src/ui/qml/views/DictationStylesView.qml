import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search styles...")
    emptyTitle: qsTr("No styles yet")
    emptyDescription: qsTr("Create a style to have AI rewrite what you dictate.")
    emptyIcon: Img.icon(BuiltinIcon.Wand).withBackgroundTint("blue")

    model: SectionListModel {
        DictationStylesSection {}
    }
}
