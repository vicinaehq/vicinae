pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Vicinae

Item {
    id: root

    property bool nativeSurface: false
    property real topInset: 0
    property color selectionFill: Theme.listItemSelectionBg
    property color selectionText: Theme.listItemSelectionFg
    property color hoverFill: Config.withAlpha(Theme.listItemHoverBg, 1)

    readonly property real _searchZoneHeight: topInset + 46
    readonly property real _edgeHeight: _searchZoneHeight - 6
    readonly property real _edgeInset: Style.sidebarContentInset

    property string _selectedKey: ""
    readonly property bool _searching: extSearchField.text.length > 0
    readonly property string _activeKey: _searching ? _selectedKey : Settings.currentPage

    function _activate(key) {
        const model = Settings.sidebarModel;
        const idx = model.indexOfKey(key);
        if (idx < 0)
            return;
        const wasSearching = _searching;
        const kind = model.kindAt(idx);
        if (kind === "command")
            Settings.selectExtension(key);
        else if (kind === "tool")
            Settings.selectTool(model.pageAt(idx), key);
        else
            Settings.currentPage = model.pageAt(idx);
        extSearchField.text = "";
        if (wasSearching)
            Qt.callLater(() => {
                const i = Settings.sidebarModel.indexOfKey(Settings.currentPage);
                if (i >= 0)
                    navList.positionViewAtIndex(i, ListView.Beginning);
            });
    }

    function _move(delta) {
        const model = Settings.sidebarModel;
        const next = model.stepRow(model.indexOfKey(_activeKey), delta);
        if (next < 0)
            return;
        const key = model.keyAt(next);
        if (root._searching)
            root._selectedKey = key;
        else
            Settings.currentPage = key;
        navList.positionViewAtIndex(next, ListView.Contain);
    }

    Item {
        anchors.fill: parent
        opacity: !root.nativeSurface || root.Window.active ? 1 : 0.55
        Behavior on opacity {
            NumberAnimation {
                duration: 150
            }
        }

        Item {
            id: searchZone
            z: 1
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: root._searchZoneHeight

            SettingsScrollEdge {
                anchors.fill: parent
                active: root.nativeSurface
                flickable: navList
                edgeHeight: root._edgeHeight
            }

            SourceBlendRect {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.leftMargin: root._edgeInset
                anchors.rightMargin: root._edgeInset
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 6
                height: 34
                radius: 10
                backgroundColor: root.nativeSurface ? "transparent" : Theme.background
                color: Theme.secondaryBackground
                borderWidth: root.nativeSurface ? 1 : 0
                borderColor: Config.withAlpha(Theme.foreground, 0.09)

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 10
                    anchors.rightMargin: 10
                    spacing: 6

                    ViciImage {
                        source: Img.icon(BuiltinIcon.MagnifyingGlass).withFillColor(Theme.textMuted)
                        sourceSize.width: 14
                        sourceSize.height: 14
                        Layout.preferredWidth: 14
                        Layout.preferredHeight: 14
                    }

                    TextInput {
                        id: extSearchField
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        verticalAlignment: TextInput.AlignVCenter
                        font.pointSize: Theme.regularFontSize
                        color: Theme.foreground
                        clip: true
                        focus: true
                        activeFocusOnTab: true

                        Connections {
                            target: Settings
                            function onDefaultFocusRequested() {
                                extSearchField.forceActiveFocus();
                            }
                        }

                        Text {
                            anchors.fill: parent
                            verticalAlignment: Text.AlignVCenter
                            text: qsTr("Search...")
                            color: Theme.textPlaceholder
                            font: extSearchField.font
                            visible: !extSearchField.text
                        }

                        onTextChanged: {
                            HoverActivation.reset();
                            Settings.sidebarModel.setQuery(text);
                            root._selectedKey = text.length > 0 ? Settings.sidebarModel.keyAt(Settings.sidebarModel.firstSelectableRow()) : "";
                        }

                        Keys.onUpPressed: root._move(-1)
                        Keys.onDownPressed: root._move(1)
                        Keys.onReturnPressed: root._activate(root._activeKey)
                        Keys.onEnterPressed: root._activate(root._activeKey)
                        Keys.onPressed: event => {
                            if (event.key === Qt.Key_Escape && text) {
                                text = "";
                                event.accepted = true;
                            }
                        }
                    }
                }
            }
        }

        ListView {
            id: navList
            anchors.fill: parent
            anchors.topMargin: root.nativeSurface ? root._edgeHeight : root._searchZoneHeight
            clip: true
            bottomMargin: 8
            topMargin: root.nativeSurface ? 10 : 2
            displayMarginBeginning: root.nativeSurface ? root._edgeHeight : 0
            boundsBehavior: Flickable.StopAtBounds
            model: Settings.sidebarModel

            ViciWheelHandler {
                target: navList
            }

            ScrollBar.vertical: ViciScrollBar {
                bottomPadding: 16
                policy: navList.contentHeight > navList.height ? ScrollBar.AsNeeded : ScrollBar.AlwaysOff
            }

            delegate: Item {
                id: navItem
                required property var model
                width: navList.width
                height: navItem.model.kind === "divider" ? 18 : 32

                readonly property string _key: navItem.model.key
                readonly property bool _isCommand: navItem.model.kind === "command" || navItem.model.kind === "tool"
                readonly property bool _selected: root._activeKey === navItem._key
                readonly property bool _enabled: navItem.model.enabled !== false

                Accessible.ignored: navItem.model.kind === "divider"
                Accessible.role: Accessible.ListItem
                Accessible.name: navItem.model.label ?? ""
                Accessible.selectable: true
                Accessible.selected: navItem._selected

                ViciDivider {
                    visible: navItem.model.kind === "divider"
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.leftMargin: 14
                    anchors.rightMargin: 14
                    anchors.verticalCenter: parent.verticalCenter
                }

                SourceBlendRect {
                    visible: navItem.model.kind !== "divider"
                    anchors.fill: parent
                    anchors.leftMargin: root._edgeInset
                    anchors.rightMargin: root._edgeInset
                    anchors.topMargin: 1
                    anchors.bottomMargin: 1
                    radius: 8
                    backgroundColor: root.nativeSurface ? "transparent" : Theme.background
                    color: {
                        if (navItem._selected)
                            return root.selectionFill;
                        if (itemHover.hovered && HoverActivation.active)
                            return root.hoverFill;
                        return root.nativeSurface ? "transparent" : Theme.background;
                    }

                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 8 + (navItem._isCommand ? 8 : 0)
                        anchors.rightMargin: 8
                        spacing: 10
                        opacity: navItem._enabled ? 1.0 : 0.5

                        ViciImage {
                            source: navItem.model.kind === "core" ? Img.icon(navItem.model.icon).withFillColor(navItem._selected ? root.selectionText : Theme.textMuted) : navItem.model.iconSource
                            Layout.preferredWidth: 18
                            Layout.preferredHeight: 18
                        }

                        Text {
                            text: navItem.model.label
                            color: navItem._selected ? root.selectionText : Theme.foreground
                            font.pointSize: Theme.regularFontSize
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                    }

                    HoverHandler {
                        id: itemHover
                    }
                    TapHandler {
                        onTapped: root._activate(navItem._key)
                    }
                }
            }
        }
    }
}
