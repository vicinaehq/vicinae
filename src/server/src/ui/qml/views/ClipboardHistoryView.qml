pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import Vicinae

Item {
    id: root
    required property ClipboardHistoryViewHost host

    readonly property int selectionCount: host.selectedTitles.length
    readonly property bool selecting: selectionCount > 0

    function moveUp() {
        return listView.moveUp();
    }

    function moveDown() {
        return listView.moveDown();
    }

    function moveSectionUp() {
        return listView.moveSectionUp();
    }

    function moveSectionDown() {
        return listView.moveSectionDown();
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        RowLayout {
            Layout.fillWidth: true
            Layout.preferredHeight: 41
            Layout.leftMargin: 15
            Layout.rightMargin: 15
            spacing: 8

            Text {
                visible: root.selecting
                text: root.host.hiddenCount ? qsTr("%1 selected · %2 hidden").arg(root.selectionCount).arg(root.host.hiddenCount) : qsTr("%n selected", "", root.selectionCount)
                color: Theme.accent
                font.bold: true
                font.pointSize: Theme.regularFontSize
            }

            ViciButton {
                visible: root.selecting
                text: qsTr("Clear")
                shortcutTokens: Keyboard.tokens(Qt.Key_Escape, Qt.NoModifier)
                Layout.preferredHeight: 28
                onClicked: root.host.clearSelection()
            }

            Text {
                text: root.host.itemCountText
                color: Theme.foreground
                font.pointSize: Theme.regularFontSize
            }

            Item {
                Layout.fillWidth: true
            }

            Text {
                text: root.host.clipboardStatusText
                color: Theme.textMuted
                font.pointSize: Theme.smallerFontSize
            }

            Item {
                visible: root.host.clipboardStatusIcon !== ""
                Layout.preferredWidth: 20
                Layout.preferredHeight: 20
                opacity: statusMouseArea.containsMouse ? 1.0 : 0.6

                ViciImage {
                    anchors.fill: parent
                    source: root.host.clipboardStatusIcon
                    sourceSize.width: 20
                    sourceSize.height: 20
                }

                MouseArea {
                    id: statusMouseArea
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: root.host.canToggleMonitoring ? Qt.PointingHandCursor : Qt.ArrowCursor
                    enabled: root.host.canToggleMonitoring
                    onClicked: root.host.toggleMonitoring()
                }
            }
        }

        ContentDivider {
            Layout.fillWidth: true
        }

        GenericListView {
            id: listView
            Layout.fillWidth: true
            Layout.fillHeight: true

            listModel: root.host.listModel
            model: root.host.listModel
            autoWireModel: true
            selectFirstOnReset: root.host.listModel.selectFirstOnReset
            detailComponent: detailPanel
            detailVisible: root.host.hasDetail

            delegate: Loader {
                id: delegateLoader
                width: ListView.view.width

                required property int index
                required property bool isSection
                required property bool isSelectable
                required property int quickAccessIndex
                required property string sectionName
                required property string title
                required property string subtitle
                required property string iconSource
                required property var itemAccessory
                required property int selectionOrder
                required property bool isPinned
                required property bool isTagged
                required property bool isDraggable

                sourceComponent: isSection ? sectionComponent : itemComponent

                Component {
                    id: sectionComponent
                    Item {
                        width: 1
                        height: 0
                    }
                }

                Component {
                    id: itemComponent
                    SelectableDelegate {
                        id: itemDelegate
                        width: delegateLoader.width
                        height: 50
                        quickAccessIndex: delegateLoader.quickAccessIndex
                        readonly property bool focusedRow: listView.currentIndex === delegateLoader.index
                        selected: focusedRow && !root.selecting
                        readonly property bool marked: delegateLoader.selectionOrder > 0
                        multiSelectable: true
                        onSelectionRequested: function (modifiers) {
                            root.host.selectEntry(delegateLoader.index, modifiers);
                            listView.currentIndex = delegateLoader.index;
                        }
                        onActivated: {
                            if (!root.selecting)
                                listView.itemActivated(delegateLoader.index);
                        }
                        draggable: delegateLoader.isDraggable
                        onDragRequested: function (source) {
                            listView.currentIndex = delegateLoader.index;
                            root.host.listModel.startDrag(delegateLoader.index, source);
                        }

                        Rectangle {
                            anchors.fill: parent
                            anchors.leftMargin: itemDelegate.appearance.rowInset
                            anchors.rightMargin: itemDelegate.appearance.rowInset
                            anchors.topMargin: 1
                            anchors.bottomMargin: 1
                            radius: itemDelegate.appearance.rowRadius
                            visible: root.selecting
                            color: itemDelegate.marked ? Config.withAlpha(Theme.accent, 0.17) : "transparent"
                            border.width: itemDelegate.focusedRow ? 2 : 0
                            border.color: Theme.accent
                        }

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 16
                            anchors.rightMargin: 16
                            spacing: 10

                            Item {
                                Layout.preferredWidth: 25
                                Layout.preferredHeight: 25

                                ViciImage {
                                    anchors.fill: parent
                                    visible: !circle.visible && delegateLoader.iconSource !== ""
                                    source: delegateLoader.iconSource
                                }

                                Rectangle {
                                    id: circle
                                    anchors.centerIn: parent
                                    height: 22
                                    width: 22
                                    radius: 11
                                    visible: root.selecting || itemDelegate.hovered || badgeMouse.containsMouse
                                    color: itemDelegate.marked ? Theme.accent : "transparent"
                                    border.width: itemDelegate.marked ? 0 : 1
                                    border.color: badgeMouse.containsMouse ? Theme.accent : Theme.textMuted
                                    Accessible.role: Accessible.CheckBox
                                    Accessible.checked: itemDelegate.marked
                                    Accessible.name: delegateLoader.title
                                    Accessible.onPressAction: itemDelegate.selectionRequested(Qt.ControlModifier)

                                    Text {
                                        anchors.centerIn: parent
                                        visible: itemDelegate.marked
                                        text: delegateLoader.selectionOrder
                                        font.bold: true
                                        font.pointSize: Theme.smallerFontSize
                                        color: Theme.accentForeground
                                    }
                                }

                                MouseArea {
                                    id: badgeMouse
                                    anchors.fill: parent
                                    hoverEnabled: true
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: mouse => itemDelegate.selectionRequested((mouse.modifiers & Qt.ShiftModifier) ? Qt.ShiftModifier : Qt.ControlModifier)
                                }
                            }

                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 2

                                Text {
                                    text: delegateLoader.title
                                    textFormat: Text.PlainText
                                    color: itemDelegate.selected ? itemDelegate.appearance.selectedText : Theme.foreground
                                    font.pointSize: Theme.regularFontSize
                                    elide: Text.ElideRight
                                    maximumLineCount: 1
                                    Layout.fillWidth: true
                                }

                                RowLayout {
                                    spacing: 5
                                    ViciImage {
                                        visible: delegateLoader.isPinned
                                        source: Img.icon(BuiltinIcon.Pin).withFillColor(Theme.danger)
                                        sourceSize.width: 14
                                        sourceSize.height: 14
                                        Layout.preferredWidth: 14
                                        Layout.preferredHeight: 14
                                    }
                                    ViciImage {
                                        visible: delegateLoader.isTagged && !delegateLoader.isPinned
                                        source: Img.icon(BuiltinIcon.Tag).withFillColor(Theme.accent)
                                        sourceSize.width: 14
                                        sourceSize.height: 14
                                        Layout.preferredWidth: 14
                                        Layout.preferredHeight: 14
                                    }
                                    Text {
                                        text: delegateLoader.subtitle
                                        color: Theme.textMuted
                                        font.pointSize: Theme.smallerFontSize
                                        elide: Text.ElideRight
                                        maximumLineCount: 1
                                        Layout.fillWidth: true
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    Component {
        id: detailPanel

        ColumnLayout {
            id: detailLayout
            StatusBarInset {
                id: orderInset
            }
            spacing: 0

            Text {
                visible: root.selecting
                Layout.leftMargin: 15
                Layout.topMargin: 10
                readonly property int order: root.host.focusedOrder
                text: order ? qsTr("Selected · %1 of %2").arg(order).arg(root.selectionCount) : qsTr("Focused · Not selected")
                color: Theme.textMuted
                font.pointSize: Theme.smallerFontSize
            }

            DetailPanel {
                Layout.fillWidth: true
                Layout.fillHeight: true
                metadata: root.selecting ? [] : [
                    {
                        label: qsTr("Type"),
                        value: root.host.detailType,
                        icon: root.host.detailEncryptionIcon
                    },
                    {
                        label: qsTr("Size"),
                        value: root.host.detailSize
                    },
                    {
                        label: qsTr("Copied at"),
                        value: root.host.detailCopiedAt
                    },
                    {
                        label: "MD5",
                        value: root.host.detailMd5
                    }
                ]

                Loader {
                    anchors.fill: parent
                    active: root.host.hasDetailError
                    visible: active
                    sourceComponent: EmptyView {
                        title: root.host.detailErrorTitle
                        description: root.host.detailErrorDescription
                        icon: Img.icon(BuiltinIcon.Key).withFillColor(Theme.danger)
                    }
                }

                Loader {
                    anchors.fill: parent
                    active: !root.host.hasDetailError && root.host.detailImageSource !== ""
                    visible: active
                    sourceComponent: ImagePreview {
                        source: root.host.detailImageSource
                        cache: false
                    }
                }

                Loader {
                    anchors.fill: parent
                    active: !root.host.hasDetailError && root.host.detailImageSource === "" && root.host.detailTextContent !== ""
                    visible: active
                    sourceComponent: TextViewer {
                        text: root.host.detailTextContent
                        monospace: true
                        highlightTerms: root.host.searchTerms
                    }
                }

                Loader {
                    anchors.fill: parent
                    active: !root.host.hasDetailError && root.host.detailImageSource === "" && root.host.detailTextContent === ""
                    visible: active
                    sourceComponent: EmptyView {
                        title: root.host.detailType
                        description: qsTr("Preview not available for this content type")
                    }
                }
            }

            ContentDivider {
                visible: root.selecting
                Layout.fillWidth: true
            }

            Text {
                visible: root.selecting
                Layout.leftMargin: 15
                Layout.topMargin: 9
                Layout.bottomMargin: 5
                text: qsTr("Paste order")
                color: Theme.textMuted
                font.pointSize: Theme.smallerFontSize
            }

            ListView {
                visible: root.selecting
                Layout.fillWidth: true
                Layout.preferredHeight: Math.min(contentHeight, 144, detailLayout.height * 0.4)
                Layout.bottomMargin: orderInset.value + 6
                clip: true
                model: root.host.selectedTitles
                delegate: RowLayout {
                    id: orderRow
                    required property string modelData
                    required property int index
                    width: ListView.view.width
                    height: 24
                    spacing: 9
                    Text {
                        Layout.leftMargin: 15
                        text: orderRow.index + 1
                        color: Theme.accent
                        font.bold: true
                    }
                    Text {
                        Layout.fillWidth: true
                        Layout.rightMargin: 12
                        text: orderRow.modelData
                        textFormat: Text.PlainText
                        color: Theme.foreground
                        maximumLineCount: 1
                        elide: Text.ElideRight
                    }
                }
            }
        }
    }
}
