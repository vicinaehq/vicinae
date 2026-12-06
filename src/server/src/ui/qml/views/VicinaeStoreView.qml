import QtQuick
import Vicinae

StoreListingView {
    title: qsTr("Extension Store")
    icon: Img.icon(BuiltinIcon.Cart).withBackgroundTint("accent")
    searchPlaceholder: qsTr("Browse Vicinae extensions")
    model: VicinaeStoreModel {}
}
