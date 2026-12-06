import QtQuick
import Vicinae

ViewPage {
    id: root

    // how many activations back the recalled search is, -1 when none is recalled
    property int recalled: -1
    property bool recalling: false

    searchPlaceholder: qsTr("Search for anything...")
    backButtonVisible: false

    function moveUp() {
        // wrapped navigation needs the up key at the top of the list
        if (!Config.wrapNavigation && results.selectedIndex === results.nextSelectableIndex(-1, 1) && recallSearch())
            return true;
        return list.moveUp();
    }
    function moveDown() {
        return list.moveDown();
    }
    function moveSectionUp() {
        return list.moveSectionUp();
    }
    function moveSectionDown() {
        return list.moveSectionDown();
    }

    function keyPressed(event) {
        return event.key === Qt.Key_Space && !(event.modifiers & ~Qt.ShiftModifier) && activateAlias();
    }

    function recallSearch() {
        let offset = recalled + 1;
        let search = RootItems.pastSearch(offset);

        while (search !== undefined && search === root.searchText)
            search = RootItems.pastSearch(++offset);
        if (search === undefined)
            return false;

        recalled = offset;
        recalling = true;
        root.host.searchText = search;
        recalling = false;
        return true;
    }

    // the alias of the selected item followed by a space opens it
    function activateAlias() {
        const item = RootItems.item(results.selectedItemId());

        if (item.alias === "" || item.alias !== root.searchText.toLowerCase())
            return false;

        if (Launcher.hasCompleter) {
            if (Launcher.completerValues.some(arg => arg.value !== ""))
                return false;
            Launcher.focusCompleter();
            return true;
        }

        if (!item.aliasSpaceShortcut)
            return false;
        results.activateSelected();
        return true;
    }

    onSearchTextChanged: {
        if (!recalling)
            recalled = -1;
    }

    Binding {
        target: root.host
        property: "title"
        value: clock.text
    }

    Timer {
        id: clock

        property string text: ""

        function tick() {
            if (!Config.clockEnabled) {
                text = "";
                stop();
                return;
            }

            const now = new Date();
            const period = Math.max(1, Config.clockInterval);

            text = Config.clockFormat !== "" ? now.toLocaleString(Qt.locale(), Config.clockFormat) : now.toLocaleTimeString(Qt.locale(), Locale.ShortFormat);
            interval = (period - Math.floor(now.getTime() / 1000) % period) * 1000;
            restart();
        }

        onTriggered: tick()
        Component.onCompleted: tick()
    }

    Connections {
        target: Config

        function onChanged() {
            clock.tick();
        }
    }

    Connections {
        target: root.host

        function onActionExecuting() {
            RootItems.recordActivation(root.searchText, results.selectedItemId());
        }
    }

    RootSearchModel {
        id: results
        host: root.host
    }

    RootSearchList {
        id: list
        anchors.fill: parent
        cmdModel: results
    }
}
