import QtQuick
import Vicinae

ListPage {
    id: root

    required property string providerId
    required property string providerName
    required property imageUrl providerIcon

    title: providerName
    icon: providerIcon
    searchPlaceholder: qsTr("Search %1").arg(providerName)

    model: SectionListModel {
        ProviderSearchSection {
            providerId: root.providerId
        }
    }
}
