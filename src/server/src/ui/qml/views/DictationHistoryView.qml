import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search dictations...")
    emptyTitle: qsTr("No dictations yet")
    emptyDescription: qsTr("Everything you dictate shows up here.")
    emptyIcon: Img.icon(BuiltinIcon.Microphone).withBackgroundTint("blue")

    model: SectionListModel {
        DictationHistorySection {}
    }
}
