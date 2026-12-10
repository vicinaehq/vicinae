pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Item {
    id: root

    required property int index
    required property int units
    required property string cardState
    required property var content
    required property var pageItems
    required property int page
    required property int pageCount
    required property int perPage
    required property bool selected
    required property string widgetTitle
    required property string icon

    property real rowWidth: 0
    // a preview in the settings: its own texts, and clicks go to whoever shows it
    property bool preview: false
    property bool interactive: true
    signal activated

    readonly property string kind: root.content.kind ?? ""
    readonly property bool hasContent: root.kind !== ""
    readonly property bool isEmpty: root.content.isEmpty ?? false
    // the empty state only shows once the widget has loaded
    readonly property bool loading: !root.hasContent || (root.isEmpty && (root.content.isLoading ?? false))
    readonly property bool showsMessage: root.cardState === "setup" || root.cardState === "failed" || root.loading || root.isEmpty || root.kind === "status"

    width: root.rowWidth * root.units / 12

    LauncherAppearance {
        id: appearance
    }

    Rectangle {
        anchors.fill: parent
        radius: 12
        color: root.selected ? appearance.selectionFill : cardHover.hovered ? appearance.hoverFill : Config.withAlpha(Theme.foreground, 0.04)
    }

    HoverHandler {
        id: cardHover
    }

    TapHandler {
        enabled: root.interactive
        onTapped: root.activated()
    }

    Loader {
        id: body
        anchors.fill: parent
        anchors.rightMargin: dots.visible ? 8 : 0
        sourceComponent: {
            if (root.showsMessage)
                return messageComponent;
            switch (root.kind) {
            case "charts":
                return chartsComponent;
            case "gauges":
                return gaugesComponent;
            case "list":
                return listComponent;
            case "media":
                return mediaComponent;
            case "stats":
                return statsComponent;
            case "timer":
                return timerComponent;
            }
            return messageComponent;
        }
    }

    WidgetPageDots {
        id: dots
        anchors.right: parent.right
        anchors.rightMargin: 6
        anchors.verticalCenter: parent.verticalCenter
        count: root.pageCount
        current: root.page
        visible: root.pageCount > 1 && !root.showsMessage
    }

    Component {
        id: messageComponent
        WidgetMessage {
            lines: {
                switch (root.cardState) {
                case "setup":
                    return [qsTr("Set Up Extension"), qsTr("Complete setup to see live data.")];
                case "failed":
                    if (root.preview)
                        return [qsTr("Preview unavailable"), qsTr("Couldn't refresh. Try again.")];
                    return [qsTr("%1 unavailable").arg(root.widgetTitle), qsTr("Couldn't refresh. Try again.")];
                }
                if (root.loading)
                    return [root.widgetTitle, qsTr("Loading…")];
                if (root.kind === "status")
                    return [root.content.title ?? "", root.content.subtitle ?? ""];
                if (root.content.emptyTitle)
                    return [root.content.emptyTitle, root.content.emptySubtitle ?? ""];
                return [root.widgetTitle, qsTr("Nothing here yet")];
            }
            icon: root.loading && root.cardState !== "setup" && root.cardState !== "failed" ? "" : root.icon
        }
    }

    Component {
        id: chartsComponent
        WidgetCharts {
            items: root.pageItems
            cardIndex: root.index
            firstPosition: root.page * root.perPage
        }
    }

    Component {
        id: gaugesComponent
        WidgetGauges {
            items: root.pageItems
            cardIndex: root.index
            dial: root.content.variant === "dial"
        }
    }

    Component {
        id: listComponent
        WidgetList {
            items: root.pageItems
            cardIndex: root.index
            rows: root.content.variant === "rows"
            perPage: root.perPage
        }
    }

    Component {
        id: mediaComponent
        WidgetMedia {
            media: root.content.media ?? ({})
            units: root.units
            cardIndex: root.index
            canToggle: root.content.canTogglePlayback ?? false
        }
    }

    Component {
        id: statsComponent
        WidgetStats {
            items: root.pageItems
            cardIndex: root.index
            ringPalette: root.content.palette ?? []
            staleIcon: root.content.staleIcon ?? ""
        }
    }

    Component {
        id: timerComponent
        WidgetTimer {
            content: root.content
        }
    }

    MouseArea {
        anchors.fill: parent
        visible: !root.interactive
        hoverEnabled: false
        onClicked: root.activated()
    }
}
