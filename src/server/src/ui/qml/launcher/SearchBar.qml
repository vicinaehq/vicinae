pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import Vicinae

Item {
    id: root
    required property Item commandView
    property int horizontalPadding: 16
    property real textSize: Theme.regularFontSize * 1.2
    property bool flatAccessories: false

    function focusInput() {
        if (!Launcher.searchInteractive || !Launcher.searchVisible)
            return;
        searchInput.forceActiveFocus();
        searchInput.selectAll();
    }

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: root.horizontalPadding
        anchors.rightMargin: root.horizontalPadding
        spacing: Launcher.hasCompleter ? 4 : 12

        ViciImage {
            id: backButton
            visible: Launcher.showBackButton
            Layout.preferredWidth: 22
            Layout.preferredHeight: 22
            Layout.alignment: Qt.AlignVCenter
            source: Img.icon(BuiltinIcon.ChevronLeft).withFillColor(Theme.textMuted)
            opacity: backHover.hovered ? 0.6 : 1.0

            HoverHandler {
                id: backHover
            }

            TapHandler {
                onTapped: Launcher.goBack()
            }
        }

        Item {
            id: searchInputContainer
            Layout.fillWidth: !Launcher.hasCompleter
            Layout.preferredWidth: Launcher.hasCompleter ? searchInputMetrics.advanceWidth : -1
            Layout.fillHeight: true

            TextMetrics {
                id: searchInputMetrics
                font: searchInput.font
                text: searchInput.text || " "
            }

            TextInput {
                id: searchInput
                Accessible.name: "search-input"
                Accessible.description: Launcher.searchPlaceholder
                anchors.fill: parent
                verticalAlignment: TextInput.AlignVCenter
                font.family: Theme.fontFamily
                font.pointSize: root.textSize
                color: Theme.foreground
                selectionColor: Theme.textSelectionBg
                selectedTextColor: Theme.textSelectionFg
                clip: true
                readOnly: !Launcher.searchInteractive
                echoMode: Launcher.searchRedacted ? TextInput.Password : TextInput.Normal

                HoverHandler {
                    cursorShape: Qt.IBeamCursor
                }

                Text {
                    anchors.fill: parent
                    verticalAlignment: Text.AlignVCenter
                    text: Launcher.hasCompleter ? "..." : Launcher.searchPlaceholder
                    color: Theme.textPlaceholder
                    font: searchInput.font
                    visible: !searchInput.displayText && Launcher.searchInteractive
                }

                Timer {
                    id: searchDebounce
                    interval: 16
                    onTriggered: searchInput._syncSearchText()
                }

                onTextEdited: {
                    if (Config.considerPreedit)
                        return false;

                    searchDebounce.restart();
                }

                onDisplayTextChanged: {
                    if (!Config.considerPreedit)
                        return false;

                    searchDebounce.restart();
                }

                function _wordBoundaryBackward(text, pos) {
                    let i = pos - 1;
                    while (i > 0 && /\s/.test(text[i]))
                        i--;
                    while (i > 0 && !/\s/.test(text[i - 1]))
                        i--;
                    return Math.max(0, i);
                }

                function _wordBoundaryForward(text, pos) {
                    let i = pos;
                    while (i < text.length && !/\s/.test(text[i]))
                        i++;
                    while (i < text.length && /\s/.test(text[i]))
                        i++;
                    return i;
                }

                function _deleteToLineStart() {
                    const pos = searchInput.cursorPosition;
                    searchInput.text = searchInput.text.substring(pos);
                    searchInput.cursorPosition = 0;
                    _syncSearchText();
                }

                function _syncSearchText() {
                    const value = Config.considerPreedit ? searchInput.displayText : searchInput.text;
                    Launcher.forwardSearchText(value);
                }

                function _handleEmacsEditing(event) {
                    if (!Config.emacsMode)
                        return false;

                    const ctrl = (event.modifiers & Keyboard.physicalCtrlModifier);
                    const alt = (event.modifiers & Qt.AltModifier);
                    const noOther = !(event.modifiers & ~(Keyboard.physicalCtrlModifier | Qt.AltModifier | Qt.KeypadModifier | Qt.GroupSwitchModifier));

                    if (ctrl && !alt && noOther) {
                        switch (event.key) {
                        case Qt.Key_A:
                            searchInput.cursorPosition = 0;
                            return true;
                        case Qt.Key_E:
                            searchInput.cursorPosition = searchInput.text.length;
                            return true;
                        case Qt.Key_B:
                            if (searchInput.cursorPosition > 0)
                                searchInput.cursorPosition--;
                            return true;
                        case Qt.Key_F:
                            if (searchInput.cursorPosition < searchInput.text.length)
                                searchInput.cursorPosition++;
                            return true;
                        case Qt.Key_K:
                            {
                                searchInput.text = searchInput.text.substring(0, searchInput.cursorPosition);
                                _syncSearchText();
                                return true;
                            }
                        case Qt.Key_U:
                            {
                                _deleteToLineStart();
                                return true;
                            }
                        }
                    }

                    if (alt && !ctrl && noOther) {
                        switch (event.key) {
                        case Qt.Key_B:
                            {
                                searchInput.cursorPosition = _wordBoundaryBackward(searchInput.text, searchInput.cursorPosition);
                                return true;
                            }
                        case Qt.Key_F:
                            {
                                searchInput.cursorPosition = _wordBoundaryForward(searchInput.text, searchInput.cursorPosition);
                                return true;
                            }
                        case Qt.Key_Backspace:
                            {
                                const pos = searchInput.cursorPosition;
                                const boundary = _wordBoundaryBackward(searchInput.text, pos);
                                searchInput.text = searchInput.text.substring(0, boundary) + searchInput.text.substring(pos);
                                searchInput.cursorPosition = boundary;
                                _syncSearchText();
                                return true;
                            }
                        case Qt.Key_D:
                            {
                                const pos = searchInput.cursorPosition;
                                const boundary = _wordBoundaryForward(searchInput.text, pos);
                                searchInput.text = searchInput.text.substring(0, pos) + searchInput.text.substring(boundary);
                                searchInput.cursorPosition = pos;
                                _syncSearchText();
                                return true;
                            }
                        }
                    }

                    return false;
                }

                function _handleMacDeleteToLineStart(event) {
                    if (Qt.platform.os !== "osx")
                        return false;
                    if (event.key !== Qt.Key_Backspace || event.modifiers !== Qt.ControlModifier)
                        return false;
                    if (searchInput.cursorPosition === 0)
                        return false;
                    _deleteToLineStart();
                    return true;
                }

                function _handleNavigation(event) {
                    const nav = Keyboard.matchNavigation(event.key, event.modifiers);
                    if (nav === 0)
                        return false;

                    if (Launcher.compacted) {
                        Launcher.expand();
                        return true;
                    }

                    if (nav === 1) {
                        // qmllint disable missing-property
                        root.commandView.moveUp();
                    } else if (nav === 2) {
                        root.commandView.moveDown();
                    } else if (nav === 3) {
                        if (root.commandView && typeof root.commandView.moveLeft === "function")
                            root.commandView.moveLeft();
                    } else if (nav === 4) {
                        if (root.commandView && typeof root.commandView.moveRight === "function")
                            root.commandView.moveRight();
                        // qmllint enable missing-property
                    }
                    return true;
                }

                Keys.onUpPressed: event => {
                    if (Launcher.compacted) {
                        Launcher.expand();
                        return;
                    }

                    const ctrl = event.modifiers == Qt.ControlModifier;
                    // qmllint disable missing-property
                    const navigatable = typeof root.commandView.moveUp === "function";

                    if (navigatable && (ctrl || event.modifiers == Qt.NoModifier)) {
                        event.accepted = ctrl ? (typeof root.commandView.moveSectionUp === "function" && root.commandView.moveSectionUp()) : root.commandView.moveUp();
                        // qmllint enable missing-property
                    } else {
                        event.accepted = Launcher.forwardKey(event.key, event.modifiers, event.nativeScanCode);
                    }
                }
                Keys.onDownPressed: event => {
                    if (Launcher.compacted) {
                        Launcher.expand();
                        return;
                    }

                    // qmllint disable missing-property
                    const navigatable = typeof root.commandView.moveDown === "function";
                    // qmllint enable missing-property
                    const ctrl = event.modifiers == Qt.ControlModifier;

                    if (navigatable && (ctrl || event.modifiers == Qt.NoModifier)) {
                        // qmllint disable missing-property
                        event.accepted = ctrl ? (typeof root.commandView.moveSectionDown === "function" && root.commandView.moveSectionDown()) : root.commandView.moveDown();
                        // qmllint enable missing-property
                    } else {
                        event.accepted = Launcher.forwardKey(event.key, event.modifiers, event.nativeScanCode);
                    }
                }
                Keys.onLeftPressed: event => {
                    if (Launcher.compacted) {
                        Launcher.expand();
                        return;
                    }

                    // qmllint disable missing-property
                    const navigatable = typeof root.commandView.moveLeft === "function";

                    if (navigatable && event.modifiers == Qt.NoModifier) {
                        event.accepted = root.commandView.moveLeft();
                        // qmllint enable missing-property
                    } else {
                        event.accepted = Launcher.forwardKey(event.key, event.modifiers, event.nativeScanCode);
                    }
                }
                Keys.onRightPressed: event => {
                    if (Launcher.compacted) {
                        Launcher.expand();
                        return;
                    }

                    // qmllint disable missing-property
                    const navigatable = typeof root.commandView.moveRight === "function";

                    if (navigatable && event.modifiers == Qt.NoModifier) {
                        event.accepted = root.commandView.moveRight();
                        // qmllint enable missing-property
                    } else {
                        event.accepted = Launcher.forwardKey(event.key, event.modifiers, event.nativeScanCode);
                    }
                }
                Keys.onBacktabPressed: event => {
                    event.accepted = false;
                }
                Keys.onTabPressed: event => {
                    if (Launcher.canAskAI) {
                        Launcher.handleTab();
                        event.accepted = true;
                    } else {
                        event.accepted = false;
                    }
                }
                Keys.onPressed: event => {
                    // qmllint disable missing-property
                    if (typeof root.commandView.keyPressed === "function" && root.commandView.keyPressed(event)) {
                        // qmllint enable missing-property
                        event.accepted = true;
                    } else if (_handleEmacsEditing(event)) {
                        event.accepted = true;
                    } else if (_handleNavigation(event)) {
                        event.accepted = true;
                    } else if (event.key === Qt.Key_Backspace && searchInput.text === "" && !event.isAutoRepeat && Launcher.showBackButton && Launcher.popOnBackspace) {
                        Launcher.goBack();
                        event.accepted = true;
                    } else if (_handleMacDeleteToLineStart(event)) {
                        event.accepted = true;
                    } else if (Launcher.forwardKey(event.key, event.modifiers, event.nativeScanCode)) {
                        if (Launcher.compacted)
                            Launcher.expand();
                        event.accepted = true;
                    }
                }
            }
        }

        ArgCompleter {
            id: argCompleter
            commandView: root.commandView
            visible: Launcher.hasCompleter
            args: Launcher.completerArgs
            icon: Launcher.completerIcon
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.alignment: Qt.AlignVCenter

            onValueChanged: (index, value) => {
                Launcher.setCompleterValue(index, value);
            }
            onFocusSearchInput: searchInput.forceActiveFocus()
        }

        Row {
            id: tabHint
            visible: Launcher.canAskAI

            spacing: 6
            Layout.alignment: Qt.AlignVCenter

            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Ask AI")
                font.family: Theme.fontFamily
                font.pointSize: Theme.smallerFontSize
                color: Theme.textMuted
            }

            ShortcutBadge {
                anchors.verticalCenter: parent.verticalCenter
                tokens: Launcher.askAITokens
            }
        }

        Loader {
            id: accessoryLoader
            // declared by the view itself, or named by the host of an extension view
            readonly property Component viewAccessory: (Launcher.commandViewHost as ViewHost)?.searchAccessory ?? null
            active: viewAccessory !== null || Launcher.searchAccessoryUrl.toString() !== ""
            visible: active
            Layout.alignment: Qt.AlignVCenter
            Layout.preferredWidth: root.flatAccessories && item instanceof SearchableDropdown ? Math.min(200, (item as SearchableDropdown).preferredWidth) : 200
        }

        Binding {
            target: accessoryLoader
            property: "sourceComponent"
            value: accessoryLoader.viewAccessory
            when: accessoryLoader.viewAccessory !== null
        }

        Binding {
            target: accessoryLoader
            property: "source"
            value: Launcher.searchAccessoryUrl
            when: accessoryLoader.viewAccessory === null
        }

        Binding {
            target: accessoryLoader.item
            property: "flat"
            value: root.flatAccessories
            when: accessoryLoader.item instanceof SearchableDropdown
        }

        Shortcut {
            sequence: Keybinds.openSearchAccessorySequence
            enabled: !!accessoryLoader.item
            onActivated: (accessoryLoader.item as SearchableDropdown)?.open()
        }

        Connections {
            target: accessoryLoader.item
            ignoreUnknownSignals: true
            function onPopupClosed() {
                searchInput.forceActiveFocus();
            }
        }
    }

    Connections {
        target: Launcher
        function onSearchVisibleChanged() {
            if (Launcher.searchVisible && Launcher.searchInteractive)
                searchInput.forceActiveFocus();
        }
        function onSearchInteractiveChanged() {
            if (Launcher.searchInteractive && Launcher.searchVisible)
                searchInput.forceActiveFocus();
        }
        function onSearchTextUpdated(text) {
            if (searchInput.text !== text)
                searchInput.text = text;
        }
        function onViewNavigatedBack() {
            root.focusInput();
        }
        function onCompleterChanged() {
            if (Launcher.searchVisible && !Launcher.hasCompleter && !searchInput.activeFocus) {
                searchInput.forceActiveFocus();
            }
        }
        function onCompleterFocusRequested() {
            if (Launcher.hasCompleter)
                argCompleter.focusFirst();
        }
        function onCompleterValidationFailed() {
            argCompleter.validate();
        }
        function onCompleterValuesChanged() {
            if (Launcher.hasCompleter)
                argCompleter.setValues(Launcher.completerValues);
        }
    }
}
