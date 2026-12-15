pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import Vicinae

Flickable {
    id: root
    contentWidth: width
    contentHeight: outer.implicitHeight
    clip: true
    boundsBehavior: Flickable.StopAtBounds
    topMargin: Style.contentTopInset
    Component.onCompleted: {
        contentY = -topMargin;
        if (Settings.currentSubpage === "manage")
            manageSheet.open();
    }

    readonly property WidgetCatalogModel catalog: Settings.widgetCatalog

    Connections {
        target: Settings
        function onCurrentSubpageChanged() {
            if (Settings.currentPage === "widgets" && Settings.currentSubpage === "manage")
                manageSheet.open();
        }
    }

    ViciWheelHandler {
        target: root
    }

    ColumnLayout {
        id: outer
        anchors.horizontalCenter: parent.horizontalCenter
        width: Math.min(root.width - 32, 720)
        spacing: 0

        SettingsSectionLabel {
            text: qsTr("Root Search")
            Layout.topMargin: 24
            Layout.bottomMargin: 10
        }

        SettingsGroup {
            SettingsRow {
                label: qsTr("Show Widgets")
                description: qsTr("Turning this off keeps your widgets and layout saved.")
                SettingsToggle {
                    checked: root.catalog.visible
                    onToggled: checked => root.catalog.visible = checked
                }
            }

            SettingsRow {
                label: qsTr("Widgets")
                description: qsTr("Add, remove and preview the widgets shown below the search bar.")
                ViciButton {
                    text: qsTr("Manage Widgets")
                    variant: "secondary"
                    radius: 8
                    onClicked: manageSheet.open()
                }
            }
        }
    }

    WidgetManageSheet {
        id: manageSheet
        catalog: root.catalog
        rowModel: Settings.widgetRow
        onClosed: {
            if (Settings.currentSubpage === "manage")
                Settings.currentSubpage = "";
        }
    }
}
