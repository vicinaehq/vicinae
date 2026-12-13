pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Effects
import QtQuick.Layouts
import Vicinae

FocusScope {
    id: root

    readonly property alias inputItem: editor.inputItem
    property alias text: editor.text
    property alias placeholder: editor.placeholder
    property alias font: editor.font
    property var modelItems: []
    property var currentModel: null
    property var reasoningItems: []
    property var currentReasoning: null
    property bool supportsFastMode: false
    property bool fastMode: false
    property string fastModeWarning: ""
    property AttachmentModel attachments: null
    property bool submissionEnabled: true
    property string message: ""
    property bool busy: false
    property bool compact: true
    property bool floating: false
    property int maxRows: compact ? 6 : 10
    property var toolApproval: null
    readonly property bool _awaitingApproval: toolApproval !== null && toolApproval !== undefined

    signal submitted(string text)
    signal previewRequested(var content)
    signal cancelled
    signal modelActivated(var item)
    signal reasoningActivated(var item)
    signal fastModeToggled
    signal toolApproved(bool always)
    signal toolDeclined

    readonly property bool canSubmit: !busy && submissionEnabled && (attachments?.ready ?? true) && (editor.text.trim().length > 0 || (attachments?.count ?? 0) > 0)
    readonly property real lineHeight: Math.ceil(fontMetrics.height)
    readonly property real _verticalPadding: compact ? 9 : 12
    readonly property real _leftPadding: compact ? 18 : 16
    readonly property real _rightPadding: compact ? 8 : 12
    readonly property real _controlHeight: compact ? 28 : 32
    readonly property real _spacing: compact ? 6 : 10
    readonly property real _radius: compact ? Math.min(height / 2, 24) : 18
    readonly property real _editorHeight: Math.max(lineHeight, Math.min(editor.contentHeight, lineHeight * maxRows))
    readonly property real _inlineEditorWidth: width - _leftPadding - _rightPadding - controls.width - _spacing
    readonly property bool expanded: !compact || (editor.text.length > 0 && (editor.text.includes("\n") || textMetrics.advanceWidth > _inlineEditorWidth))
    readonly property real _approvalHeight: approvalPanel.visible ? approvalPanel.implicitHeight + _spacing * 2 : 0
    readonly property real _attachmentHeight: attachmentList.visible ? attachmentList.implicitHeight + _spacing : 0
    readonly property real _messageHeight: notice.visible ? notice.implicitHeight + _spacing : 0
    implicitHeight: _approvalHeight + _attachmentHeight + _messageHeight + (expanded ? _editorHeight + _spacing + _controlHeight : Math.max(_editorHeight, _controlHeight)) + _verticalPadding * 2

    function forceActiveFocus() {
        editor.forceActiveFocus();
    }

    function submit() {
        if (root._awaitingApproval) {
            if (editor.text.trim() === "")
                root.toolApproved(false);
            return;
        }
        if (!root.canSubmit)
            return;
        const text = editor.text.trim();
        root.submitted(text);
    }

    Keys.onShortcutOverride: event => event.accepted = root._awaitingApproval && event.key === Qt.Key_Escape
    Keys.onEscapePressed: event => {
        event.accepted = root._awaitingApproval;
        if (root._awaitingApproval)
            root.toolDeclined();
    }

    Shortcut {
        sequence: Keybinds.openSearchAccessorySequence
        enabled: root.visible
        onActivated: modelSelector.open()
    }

    FontMetrics {
        id: fontMetrics
        font: editor.font
    }

    TextMetrics {
        id: textMetrics
        font: editor.font
        text: editor.text
    }

    RectangularShadow {
        anchors.fill: parent
        visible: root.floating
        radius: root._radius
        blur: 16
        offset.y: 3
        color: Qt.rgba(0, 0, 0, Theme.isDark ? 0.18 : 0.06)
    }

    FormInputFrame {
        anchors.fill: parent
        visible: !root.floating
        filled: true
        focused: editor.editing
        radius: root._radius
        opaque: true
    }

    Rectangle {
        anchors.fill: parent
        visible: root.floating
        radius: root._radius
        color: Qt.tint(Theme.background, Config.withAlpha(Theme.foreground, 0.045))
        border.width: 1
        border.color: Config.withAlpha(Theme.foreground, editor.editing ? 0.24 : 0.12)

        Behavior on border.color {
            ColorAnimation {
                duration: 140
            }
        }
    }

    MouseArea {
        anchors.fill: parent
        enabled: root.floating
        acceptedButtons: Qt.LeftButton | Qt.RightButton
        onPressed: root.forceActiveFocus()
        onWheel: wheel => wheel.accepted = false
    }

    ToolApprovalPanel {
        id: approvalPanel
        x: root._leftPadding
        y: root._verticalPadding
        width: root.width - root._leftPadding - root._rightPadding - root._spacing
        visible: root._awaitingApproval
        approval: root.toolApproval ?? {}
        onAccepted: always => root.toolApproved(always)
        onDeclined: root.toolDeclined()
    }

    AttachmentList {
        id: attachmentList
        x: root._leftPadding
        y: root._verticalPadding + root._approvalHeight
        width: root.width - root._leftPadding * 2
        visible: (root.attachments?.count ?? 0) > 0
        attachments: root.attachments?.items ?? []
        removable: true
        onRemoveRequested: attachmentId => root.attachments.remove(attachmentId)
        onPreviewRequested: content => root.previewRequested(content)
    }

    Text {
        id: notice
        x: root._leftPadding
        y: root._verticalPadding + root._approvalHeight + root._attachmentHeight
        width: root.width - root._leftPadding * 2
        visible: root.message.length > 0
        text: root.message
        textFormat: Text.PlainText
        wrapMode: Text.Wrap
        color: Theme.danger
        font.family: Theme.fontFamily
        font.pointSize: Theme.smallerFontSize
    }

    AttachmentPasteHandler {
        model: root.attachments
        target: editor.inputItem
        enabled: !root.busy
    }

    FilePickerDialog {
        id: picker
        multiple: true
        onAccepted: paths => root.attachments?.addFiles(paths)
        onClosed: editor.forceActiveFocus()
    }

    FormTextEditor {
        id: editor
        x: root._leftPadding
        y: root._verticalPadding + root._approvalHeight + root._attachmentHeight + root._messageHeight + (root.expanded ? 0 : (Math.max(root._editorHeight, root._controlHeight) - root._editorHeight) / 2)
        width: root.expanded ? root.width - root._leftPadding * 2 : root._inlineEditorWidth
        height: root._editorHeight
        multiline: true
        submitOnReturn: true
        onAccepted: root.submit()
        onEscaped: event => event.accepted = false
    }

    AttachmentDropArea {
        anchors.fill: parent
        attachmentModel: root.attachments
        enabled: root.attachments !== null && !root.busy
        z: 1
    }

    RowLayout {
        id: controls
        anchors.right: parent.right
        anchors.rightMargin: root._rightPadding
        anchors.bottom: parent.bottom
        anchors.bottomMargin: root._verticalPadding
        width: root.compact ? implicitWidth : root.width - root._rightPadding * 2
        height: root._controlHeight
        spacing: root._spacing

        ViciButton {
            id: attachButton
            visible: root.attachments !== null
            enabled: !root.busy
            implicitWidth: root._controlHeight
            implicitHeight: root._controlHeight
            iconSize: 16
            iconSource: Img.icon(BuiltinIcon.Paperclip).withFillColor(Theme.textMuted)
            accessibleName: qsTr("Attach images or text files")
            activeFocusOnTab: true
            onClicked: picker.open()
            ToolTip.visible: hovered
            ToolTip.text: accessibleName
            ToolTip.delay: 600
        }

        SearchableDropdown {
            id: modelSelector
            Layout.preferredWidth: Math.min(preferredWidth, (root.width - (fastButton.visible ? root._controlHeight + root._spacing : 0)) * (reasoningSelector.visible ? 0.36 : 0.55))
            Layout.alignment: Qt.AlignVCenter
            compact: true
            flat: true
            activeFocusOnTab: true
            preferredPopupEdge: Qt.TopEdge
            popupAnchor: root
            popupSurface: "modelSelector"
            popupFollowsTrigger: true
            popupMinimumWidth: Math.min(320, root.width)
            placeholder: qsTr("Choose a model")
            items: root.modelItems
            currentItem: root.currentModel
            onActivated: item => root.modelActivated(item)
            onPopupClosed: editor.forceActiveFocus()
        }

        SearchableDropdown {
            id: reasoningSelector
            visible: root.reasoningItems.length > 0
            Layout.preferredWidth: Math.min(preferredWidth, root.width * 0.23)
            Layout.alignment: Qt.AlignVCenter
            compact: true
            flat: true
            readOnly: root.busy
            activeFocusOnTab: true
            preferredPopupEdge: Qt.TopEdge
            popupAnchor: root
            popupSurface: "modelSelector"
            popupFollowsTrigger: true
            popupMinimumWidth: Math.min(240, root.width)
            placeholder: qsTr("Reasoning")
            Accessible.name: qsTr("Reasoning effort: %1").arg(root.currentReasoning?.displayName ?? "")
            items: root.reasoningItems
            currentItem: root.currentReasoning
            onActivated: item => root.reasoningActivated(item)
            onPopupClosed: editor.forceActiveFocus()
        }

        ViciButton {
            id: fastButton
            readonly property bool warning: root.fastModeWarning !== ""
            visible: root.supportsFastMode || warning
            enabled: !root.busy
            activeFocusOnTab: true
            Layout.alignment: Qt.AlignVCenter
            implicitHeight: root._controlHeight
            variant: root.fastMode && !warning ? "tinted" : "ghost"
            foreground: warning ? Theme.danger : root.fastMode ? Theme.accent : Theme.textMuted
            iconSource: Img.icon(warning ? BuiltinIcon.BoltDisabled : BuiltinIcon.Bolt).withFillColor(foreground)
            accessibleName: qsTr("Fast mode")
            Accessible.checkable: true
            Accessible.checked: root.fastMode
            Accessible.description: ToolTip.text
            ToolTip.visible: hovered || activeFocus
            ToolTip.delay: 400
            ToolTip.text: warning ? root.fastModeWarning : root.fastMode ? qsTr("Disable Fast mode") : qsTr("Enable Fast mode. This may use more credits.")
            onClicked: {
                root.fastModeToggled();
                editor.forceActiveFocus();
            }
        }

        Item {
            visible: !root.compact
            Layout.fillWidth: true
        }

        ViciButton {
            Layout.alignment: Qt.AlignVCenter
            implicitWidth: root._controlHeight
            implicitHeight: root._controlHeight
            radius: root._controlHeight / 2
            enabled: root.busy || root.canSubmit
            color: enabled ? Theme.foreground : Config.withAlpha(Theme.foreground, 0.25)
            iconSize: 14
            iconSource: Img.icon(root.busy ? BuiltinIcon.Stop : BuiltinIcon.ArrowUp).withFillColor(Theme.background)
            accessibleName: root.busy ? qsTr("Stop response") : qsTr("Send message")
            activeFocusOnTab: true
            onClicked: root.busy ? root.cancelled() : root.submit()
            ToolTip.visible: hovered
            ToolTip.text: accessibleName
            ToolTip.delay: 600
        }
    }
}
