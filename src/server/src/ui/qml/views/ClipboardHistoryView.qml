pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import Vicinae

Item {
    id: root
    required property ClipboardHistoryViewHost host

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
                        selected: listView.currentIndex === delegateLoader.index
                        multiSelectable: true
                        onSelectionRequested: function (modifiers) {
                            root.host.selectEntry(delegateLoader.index, modifiers);
                            listView.currentIndex = delegateLoader.index;
                        }
                        onActivated: listView.itemActivated(delegateLoader.index)
                        draggable: delegateLoader.isDraggable
                        onDragRequested: function (source) {
                            listView.currentIndex = delegateLoader.index;
                            root.host.listModel.startDrag(delegateLoader.index, source);
                        }

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 16
                            anchors.rightMargin: 16
                            spacing: 10

                            Text {
                                visible: delegateLoader.selectionOrder > 0
                                text: delegateLoader.selectionOrder
                                color: Theme.accent
                                font.bold: true
                            }

                            ViciImage {
                                visible: delegateLoader.iconSource !== ""
                                source: delegateLoader.iconSource
                                Layout.preferredWidth: 25
                                Layout.preferredHeight: 25
                                Layout.alignment: Qt.AlignVCenter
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

        DetailPanel {
            metadata: [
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
    }
}
