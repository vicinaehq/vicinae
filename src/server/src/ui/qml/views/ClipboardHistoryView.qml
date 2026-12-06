pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import Vicinae

ViewPage {
    id: root

    searchPlaceholder: qsTr("Browse clipboard history...")
    searchAccessory: CategoryFilterAccessory {
        filterSource: history
    }

    ClipboardHistoryModel {
        id: history
        host: root.host
    }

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
                text: history.totalCount === undefined ? qsTr("Loading...") : qsTr("%n Items", "", history.totalCount)
                color: Theme.foreground
                font.pointSize: Theme.regularFontSize
            }

            Item {
                Layout.fillWidth: true
            }

            Text {
                text: !Clipboard.canMonitor ? qsTr("Clipboard monitoring unavailable") : Clipboard.monitoring ? qsTr("Pause clipboard") : qsTr("Resume clipboard")
                color: Theme.textMuted
                font.pointSize: Theme.smallerFontSize
            }

            Item {
                Layout.preferredWidth: 20
                Layout.preferredHeight: 20
                opacity: statusMouseArea.containsMouse ? 1.0 : 0.6

                ViciImage {
                    anchors.fill: parent
                    source: !Clipboard.canMonitor ? Img.icon(BuiltinIcon.Warning).withFillColor(Theme.toastDanger) : Clipboard.monitoring ? Img.icon(BuiltinIcon.PauseFilled).withFillColor(Theme.accent) : Img.icon(BuiltinIcon.PlayFilled).withFillColor(Theme.toastSuccess)
                    sourceSize.width: 20
                    sourceSize.height: 20
                }

                MouseArea {
                    id: statusMouseArea
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Clipboard.canMonitor ? Qt.PointingHandCursor : Qt.ArrowCursor
                    enabled: Clipboard.canMonitor
                    onClicked: Clipboard.monitoring = !Clipboard.monitoring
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

            listModel: history
            model: history
            autoWireModel: true
            selectFirstOnReset: history.selectFirstOnReset
            detailComponent: detailPanel
            detailVisible: history.hasDetail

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
                        onClicked: listView.currentIndex = delegateLoader.index
                        onActivated: listView.itemActivated(delegateLoader.index)
                        draggable: delegateLoader.isDraggable
                        onDragRequested: function (source) {
                            listView.currentIndex = delegateLoader.index;
                            history.startDrag(delegateLoader.index, source);
                        }

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 16
                            anchors.rightMargin: 16
                            spacing: 10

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
                    value: history.detailType,
                    icon: history.detailEncryptionIcon
                },
                {
                    label: qsTr("Size"),
                    value: history.detailSize
                },
                {
                    label: qsTr("Copied at"),
                    value: history.detailCopiedAt
                },
                {
                    label: "MD5",
                    value: history.detailMd5
                }
            ]

            Loader {
                anchors.fill: parent
                active: history.hasDetailError
                visible: active
                sourceComponent: EmptyView {
                    title: history.detailErrorTitle
                    description: history.detailErrorDescription
                    icon: Img.icon(BuiltinIcon.Key).withFillColor(Theme.danger)
                }
            }

            Loader {
                anchors.fill: parent
                active: !history.hasDetailError && history.detailImageSource !== ""
                visible: active
                sourceComponent: ImagePreview {
                    source: history.detailImageSource
                    cache: false
                }
            }

            Loader {
                anchors.fill: parent
                active: !history.hasDetailError && history.detailImageSource === "" && history.detailTextContent !== ""
                visible: active
                sourceComponent: TextViewer {
                    text: history.detailTextContent
                    monospace: true
                    highlightTerms: history.searchTerms
                }
            }

            Loader {
                anchors.fill: parent
                active: !history.hasDetailError && history.detailImageSource === "" && history.detailTextContent === ""
                visible: active
                sourceComponent: EmptyView {
                    title: history.detailType
                    description: qsTr("Preview not available for this content type")
                }
            }
        }
    }
}
