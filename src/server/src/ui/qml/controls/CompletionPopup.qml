pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Vicinae

Popup {
    id: root

    property var items: []
    property var sections: []
    property CompletionModel model: null
    readonly property CompletionModel _model: model ?? internalModel
    property bool showFilter: false
    property string filterPlaceholder: qsTr("Filter...")
    property string currentItemId: ""

    // When true, show as a non-activating native window (so the field driving the
    // completion keeps focus) where the platform supports it; in-scene otherwise.
    property bool nativePanel: false

    popupType: nativePanel && Platform.supports("nativePanels") ? Popup.Window : Popup.Item

    // Choose one side of the anchor and fit the list there, using the window
    // bounds for item popups and the usable screen bounds for native popups.
    property Item anchorItem: parent
    property int preferredEdge: Qt.BottomEdge
    property int anchorGap: 4
    property int maxListHeight: showFilter ? 300 : 200

    readonly property int itemRowHeight: 30
    readonly property int sectionRowHeight: 24
    readonly property int filterRowHeight: 28
    readonly property int filterRowMargin: 4
    readonly property int windowEdgeMargin: 8

    property bool _above: false
    property real _anchorOffsetY: 0
    property real _listCap: maxListHeight
    readonly property real _chromeHeight: topPadding + bottomPadding + (showFilter ? filterRowHeight + filterRowMargin : 0)

    y: _anchorOffsetY + (_above ? -height - anchorGap : (anchorItem ? anchorItem.height + anchorGap : 0))

    function _updatePlacement() {
        _above = preferredEdge === Qt.TopEdge;
        _listCap = maxListHeight;
        const win = anchorItem?.Window.window;
        if (!anchorItem || !win)
            return;
        _anchorOffsetY = anchorItem.mapToItem(parent, 0, 0).y;
        let bounds;
        let pad = windowEdgeMargin;
        if (popupType === Popup.Item) {
            const origin = anchorItem.mapFromItem(null, 0, 0);
            bounds = Qt.rect(origin.x, origin.y, win.width, win.height);
            pad += (win as LauncherWindow)?.shadowPadding ?? 0;
        } else {
            bounds = root.PopupPlacement.availableGeometry(anchorItem);
        }
        const below = bounds.y + bounds.height - pad - anchorItem.height - anchorGap;
        const above = -bounds.y - anchorGap - pad;
        const sections = _model.sectionCount;
        const natural = sections * sectionRowHeight + (count - sections) * itemRowHeight;
        const wanted = Math.min(natural, maxListHeight) + _chromeHeight;
        const preferred = _above ? above : below;
        const other = _above ? below : above;
        if (wanted > preferred && other > preferred)
            _above = !_above;
        _listCap = Math.max(0, Math.min(maxListHeight, (_above ? above : below) - _chromeHeight));
    }

    function reposition() {
        if (visible)
            _updatePlacement();
    }

    readonly property int count: _model.count
    readonly property bool hasSelection: _highlightedIndex >= 0

    onCountChanged: {
        if (_highlightedIndex >= count)
            _highlightedIndex = -1;
    }

    signal itemAccepted(var itemData)

    property int _highlightedIndex: -1

    on_HighlightedIndexChanged: {
        if (_highlightedIndex >= 0)
            completionList.positionViewAtIndex(_highlightedIndex, ListView.Contain);
    }

    padding: 4
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

    HoverResetOnShow {
        target: root
    }

    onItemsChanged: if (items.length > 0)
        internalModel.setItems(items)
    onSectionsChanged: if (sections.length > 0)
        internalModel.setSections(sections)

    onAboutToShow: {
        if (showFilter) {
            filterField.text = "";
            _model.setFilter("");
        }
        _updatePlacement();
    }
    onOpened: {
        if (showFilter) {
            _highlightCurrentOrFirst();
            filterField.forceActiveFocus();
        }
    }
    onActiveFocusChanged: {
        if (showFilter && !activeFocus && visible)
            close();
    }

    function _highlightCurrentOrFirst() {
        if (currentItemId !== "") {
            const idx = _model.indexOfItemId(currentItemId);
            if (idx >= 0) {
                _highlightedIndex = idx;
                return;
            }
        }
        const first = _model.nextSelectableIndex(-1, 1);
        _highlightedIndex = first >= 0 ? first : -1;
    }

    function filter(query) {
        _model.setFilter(query);
        const first = _model.nextSelectableIndex(-1, 1);
        _highlightedIndex = first >= 0 ? first : -1;
    }

    function moveUp() {
        HoverActivation.reset();
        _highlightedIndex = _model.nextSelectableIndex(_highlightedIndex, -1);
    }

    function moveDown() {
        HoverActivation.reset();
        _highlightedIndex = _model.nextSelectableIndex(_highlightedIndex, 1);
    }

    function acceptHighlighted() {
        if (_highlightedIndex < 0)
            return;
        const data = _model.itemDataAt(_highlightedIndex);
        if (Object.keys(data).length > 0) {
            itemAccepted(data);
            close();
        }
    }

    CompletionModel {
        id: internalModel
    }

    HoverResetOnModelChange {
        target: root._model
    }

    background: PopoverBackground {
        surfaceComponent: materialImpl.style.backgroundComponent
        popup: root

        Loader {
            active: root.nativePanel && Platform.supports("nativePanels")
            source: "qrc:/qt/qml/Vicinae/CompletionPanelMacOS.qml"
        }

        PopupMaterial {
            id: materialImpl
        }
    }

    contentItem: ColumnLayout {
        id: content
        spacing: 0

        Item {
            visible: root.showFilter
            Layout.fillWidth: true
            Layout.preferredHeight: root.filterRowHeight
            Layout.bottomMargin: root.filterRowMargin

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 8
                anchors.rightMargin: 8
                spacing: 6

                ViciImage {
                    source: Img.icon(BuiltinIcon.MagnifyingGlass).withFillColor(Theme.textMuted)
                    sourceSize.width: 12
                    sourceSize.height: 12
                    Layout.preferredWidth: 12
                    Layout.preferredHeight: 12
                    opacity: 0.7
                }

                TextInput {
                    id: filterField
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    verticalAlignment: TextInput.AlignVCenter
                    font.pointSize: Theme.smallerFontSize
                    color: Theme.foreground
                    clip: true
                    activeFocusOnTab: false

                    Text {
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        text: root.filterPlaceholder
                        color: Theme.textPlaceholder
                        font: filterField.font
                        visible: !filterField.text
                    }

                    Timer {
                        id: filterDebounce
                        interval: 16
                        onTriggered: root.filter(filterField.text)
                    }

                    onTextEdited: filterDebounce.restart()

                    Keys.onReturnPressed: root.acceptHighlighted()
                    Keys.onEscapePressed: root.close()
                    Keys.onTabPressed: event => {
                        event.accepted = true;
                    }
                    Keys.onBacktabPressed: event => {
                        event.accepted = true;
                    }

                    Keys.onPressed: function (event) {
                        const nav = Keyboard.matchNavigation(event.key, event.modifiers);
                        if (event.key === Qt.Key_Up || nav === 1) {
                            root.moveUp();
                            event.accepted = true;
                        } else if (event.key === Qt.Key_Down || nav === 2) {
                            root.moveDown();
                            event.accepted = true;
                        }
                    }
                }
            }
        }

        ListView {
            id: completionList
            Layout.fillWidth: true
            Layout.preferredHeight: Math.min(contentHeight, root._listCap)
            model: root._model
            clip: true
            boundsBehavior: Flickable.StopAtBounds

            ViciWheelHandler {
                target: completionList
            }

            ScrollBar.vertical: ViciScrollBar {
                policy: completionList.contentHeight > completionList.height ? ScrollBar.AsNeeded : ScrollBar.AlwaysOff
            }

            delegate: Item {
                id: del
                width: completionList.width
                height: itemType === "section" ? sectionRow.height : itemRow.height

                required property int index
                required property string itemType
                required property string title
                required property string iconSource
                required property var itemData

                readonly property bool _isHighlighted: index === root._highlightedIndex
                readonly property bool _isSelected: itemType === "item" && root.currentItemId !== "" && itemData && itemData.id === root.currentItemId

                Accessible.role: del.itemType === "item" ? Accessible.ListItem : Accessible.Heading
                Accessible.name: del.title
                Accessible.selectable: del.itemType === "item"
                Accessible.selected: del._isSelected || del._isHighlighted

                RowLayout {
                    id: sectionRow
                    visible: del.itemType === "section"
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.leftMargin: 8
                    anchors.rightMargin: 8
                    height: visible ? root.sectionRowHeight : 0

                    Text {
                        text: del.title
                        color: Theme.textMuted
                        font.pointSize: Theme.smallerFontSize
                        font.bold: true
                    }
                }

                // On X11, Qt forwards native popup events from the parent window, which takes over any
                // press the popup leaves unaccepted, and the passive TapHandler never accepts it, so this
                // MouseArea accepts the press after the TapHandler has seen it. It accepts no buttons
                // elsewhere: accepting the press brings back lost taps on macOS (Qt 6.11.1).
                MouseArea {
                    id: itemRow
                    acceptedButtons: Qt.platform.pluginName === "xcb" ? Qt.LeftButton : Qt.NoButton
                    visible: del.itemType === "item"
                    anchors.left: parent.left
                    anchors.right: parent.right
                    height: visible ? root.itemRowHeight : 0

                    PopupItemBackground {
                        id: itemBackground
                        style: materialImpl.style
                        anchors.fill: parent
                        anchors.leftMargin: 2
                        anchors.rightMargin: 2
                        radius: 6
                        nativeWindow: root.popupType === Popup.Window
                        selected: del._isHighlighted
                        hovered: itemHover.hovered && HoverActivation.active
                    }

                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 8
                        anchors.rightMargin: 8
                        spacing: 6

                        ViciImage {
                            visible: del.iconSource !== ""
                            source: visible ? del.iconSource : ""
                            Layout.preferredWidth: 16
                            Layout.preferredHeight: 16
                        }

                        Text {
                            text: del.title
                            color: del._isHighlighted ? itemBackground.selectedText : Theme.foreground
                            font.pointSize: Theme.smallerFontSize
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }

                        Text {
                            visible: del._isSelected
                            text: "✓"
                            color: del._isHighlighted ? itemBackground.selectedText : Theme.foreground
                            font.pointSize: Theme.smallerFontSize
                        }
                    }

                    HoverHandler {
                        id: itemHover
                        cursorShape: Qt.PointingHandCursor
                    }

                    // Keep the default DragThreshold policy: its passive grab survives the exclusive
                    // grab reset QQuickPopupWindow (Qt 6.11) does when re-delivering moves to itself,
                    // which otherwise cancels the tap on any sub-pixel jitter between press and release.
                    TapHandler {
                        onTapped: {
                            root._highlightedIndex = del.index;
                            root.acceptHighlighted();
                        }
                    }
                }
            }
        }
    }
}
