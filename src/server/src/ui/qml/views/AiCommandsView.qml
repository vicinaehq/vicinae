import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search AI commands...")
    emptyTitle: qsTr("No AI commands yet")
    emptyDescription: qsTr("Create a command to rewrite the selected text with AI from any app.")
    emptyIcon: Img.icon(BuiltinIcon.Stars).withBackgroundTint("accent")

    model: SectionListModel {
        AiCommandsSection {}
    }
}
