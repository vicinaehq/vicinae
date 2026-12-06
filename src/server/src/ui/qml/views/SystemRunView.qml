import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search for a program to execute...")

    model: SystemRunModel {}
}
