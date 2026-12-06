pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

// A view made of a searchable list. The model holds the sections, which provide the rows, the
// actions and the detail of the selected item.
ViewPage {
    id: root

    required property SectionListModel model
    property alias emptyTitle: listView.emptyTitle
    property alias emptyDescription: listView.emptyDescription
    property alias emptyIcon: listView.emptyIcon
    // replaces the detail pane the model provides for the selected item
    property Component detail: null
    property bool detailVisible: root.detail !== null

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

    Binding {
        target: root.model
        property: "host"
        value: root.host
    }

    Binding {
        target: root.actions
        property: "preset"
        value: ActionPanel.List
        when: root.actions !== null
    }

    CommandListView {
        id: listView
        anchors.fill: parent
        cmdModel: root.model
        detailComponent: root.detail ?? modelDetail
        detailVisible: root.detail ? root.detailVisible : root.model.hasDetail
    }

    Component {
        id: modelDetail

        DetailPanel {
            metadata: root.model.detailMetadata
            hasContent: root.model.detailMarkdown !== "" || root.model.detailText !== ""

            MarkdownText {
                anchors.fill: parent
                visible: root.model.detailMarkdown !== ""
                baseUrl: root.model.detailBaseUrl
                markdown: root.model.detailMarkdown
                contentPadding: 16
            }

            TextViewer {
                anchors.fill: parent
                visible: root.model.detailText !== ""
                text: root.model.detailText
            }
        }
    }
}
