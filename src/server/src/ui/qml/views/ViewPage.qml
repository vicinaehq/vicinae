pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

// Base of a view written in QML. It declares what the launcher shows around the view.
Item {
    id: root

    required property ViewHost host

    // left empty, the title and icon of the command are shown
    property string title: ""
    property imageUrl icon
    property string searchPlaceholder: ""
    property bool searchInteractive: true
    property bool searchVisible: true
    // types the search text as a password
    property bool searchRedacted: false
    property bool statusBarVisible: true
    property bool backButtonVisible: true
    property bool loading: false
    // shown when no item of the view provides its own actions
    property ActionPanel actions: null
    // shown at the end of the search bar
    property Component searchAccessory: null

    readonly property string searchText: host.searchText

    function pop() {
        host.pop();
    }

    Binding {
        target: root.host
        property: "title"
        value: root.title
        when: root.title !== ""
    }

    Binding {
        target: root.host
        property: "icon"
        value: root.icon
        when: root.icon.valid
    }

    Binding {
        target: root.host
        property: "searchPlaceholder"
        value: root.searchPlaceholder
    }

    Binding {
        target: root.host
        property: "searchInteractive"
        value: root.searchInteractive
    }

    Binding {
        target: root.host
        property: "searchVisible"
        value: root.searchVisible
    }

    Binding {
        target: root.host
        property: "searchRedacted"
        value: root.searchRedacted
    }

    Binding {
        target: root.host
        property: "statusBarVisible"
        value: root.statusBarVisible
    }

    Binding {
        target: root.host
        property: "backButtonVisible"
        value: root.backButtonVisible
    }

    Binding {
        target: root.host
        property: "loading"
        value: root.loading
    }

    Binding {
        target: root.host
        property: "actions"
        value: root.actions
    }

    Binding {
        target: root.host
        property: "searchAccessory"
        value: root.searchAccessory
    }
}
