pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search bookmarks...")

    searchAccessory: Component {
        BookmarkFolderFilterAccessory {
            filterSource: bookmarks
        }
    }

    model: BrowserBookmarksModel {
        id: bookmarks
    }
}
