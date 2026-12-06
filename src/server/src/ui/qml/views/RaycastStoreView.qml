import QtQuick
import Vicinae

StoreListingView {
    searchPlaceholder: qsTr("Browse Raycast extensions")
    model: RaycastStoreModel {}
}
