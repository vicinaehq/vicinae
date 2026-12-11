pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Effects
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

    // a preview in the settings: its own texts, and clicks go to whoever shows it
    property bool preview: false
    property bool interactive: true
    // while the row is being resized: the cards show only their icon, and their content fades back after
    property bool blank: false
    // lifted by the pointer: drawn opaque over the cards it passes
    property bool lifted: false
    // the row is being dragged or resized: the content neither highlights, shows tooltips nor takes clicks
    property bool pointerBusy: false
    property bool wheelLocked: false
    // the numbers shown while the row's modifiers are held: per item of the page, or one for a card without items
    property var itemNumbers: []
    property int cardNumber: 0
    // how far the current wheel or trackpad gesture has gone without turning a page
    property real wheelTravel: 0
    property real pageBlur: 0
    signal activated
    // an item of the current page was clicked
    signal itemActivated(int position)
    signal contextRequested
    // the wheel asks for a page: `direction` is 1 for the next one
    signal pageRequested(int page, int direction)

    // the wheel's pages rise into place and come into focus, as in Raycast (measured: half a card, 300 ms, easing
    // out); keyboard paging is instant
    function slidePage(direction: int) {
        slide.from = direction * root.height * 0.5;
        pageIn.restart();
    }

    readonly property string kind: root.content.kind ?? ""
    readonly property bool hasContent: root.kind !== ""
    readonly property bool isEmpty: root.content.isEmpty ?? false
    // the empty state only shows once the widget has loaded
    readonly property bool loading: !root.hasContent || (root.isEmpty && (root.content.isLoading ?? false))
    readonly property bool showsMessage: root.cardState === "setup" || root.cardState === "failed" || root.loading || root.isEmpty || root.kind === "status"

    // the content stays inside the card, also when a large font makes it taller than the card
    clip: true

    Rectangle {
        visible: root.lifted
        anchors.fill: parent
        radius: 12
        color: Theme.background
    }

    // a neutral lift of the background, as in Raycast, so the window's material still shows through
    Rectangle {
        anchors.fill: parent
        radius: 12
        color: Config.withAlpha(Theme.foreground, root.selected ? 0.1 : cardHover.hovered ? 0.07 : 0.04)
    }

    HoverHandler {
        id: cardHover
    }

    // a press that turns into a drag of the card is not a click; a preview takes clicks as a whole
    TapHandler {
        gesturePolicy: TapHandler.ReleaseWithinBounds
        onTapped: root.activated()
    }

    TapHandler {
        enabled: root.interactive
        acceptedButtons: Qt.RightButton
        onTapped: root.contextRequested()
    }

    // one page per notch or per swipe, momentum included, without wrapping. Some compositors report every wheel
    // as a touchpad; a trackpad's swipe (it has phases) has to travel a little before it turns the page.
    WheelHandler {
        enabled: root.interactive && root.pageCount > 1 && !root.showsMessage
        acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad
        target: null
        onWheel: event => {
            wheelIdle.restart();
            if (root.wheelLocked)
                return;
            const pixels = event.phase !== Qt.NoScrollPhase && event.pixelDelta.y !== 0;
            root.wheelTravel += pixels ? event.pixelDelta.y : event.angleDelta.y;
            if (Math.abs(root.wheelTravel) < (pixels ? 24 : 60))
                return;
            const direction = root.wheelTravel < 0 ? 1 : -1;
            root.wheelTravel = 0;
            const next = root.page + direction;
            if (next < 0 || next >= root.pageCount)
                return;
            root.wheelLocked = true;
            root.pageRequested(next, direction);
        }
    }

    Timer {
        id: wheelIdle
        interval: 250
        onTriggered: {
            root.wheelLocked = false;
            root.wheelTravel = 0;
        }
    }

    ParallelAnimation {
        id: pageIn
        NumberAnimation {
            id: slide
            target: bodySlide
            property: "y"
            to: 0
            duration: 300
            easing.type: Easing.OutQuad
        }
        NumberAnimation {
            target: root
            property: "pageBlur"
            from: 1
            to: 0
            duration: 350
            easing.type: Easing.OutCubic
        }
    }

    Loader {
        id: body
        anchors.fill: parent
        anchors.rightMargin: dots.visible ? 8 : 0
        // a preview's items neither highlight nor take clicks
        enabled: root.interactive && !root.pointerBusy
        visible: !root.blank
        opacity: root.blank ? 0 : 1
        // as in Raycast, content comes back as one cross-fade with the placeholder icon
        Behavior on opacity {
            NumberAnimation {
                duration: 400
            }
        }
        transform: Translate {
            id: bodySlide
        }
        layer.enabled: pageIn.running
        layer.effect: MultiEffect {
            autoPaddingEnabled: false
            blurEnabled: true
            blurMax: 16
            blur: root.pageBlur
        }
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

    ViciImage {
        visible: opacity > 0
        opacity: root.blank ? 1 : 0
        Behavior on opacity {
            enabled: !root.blank
            NumberAnimation {
                duration: 200
            }
        }
        anchors.centerIn: parent
        width: 20
        height: 20
        source: root.icon
    }

    WidgetPageDots {
        id: dots
        anchors.right: parent.right
        anchors.rightMargin: 6
        anchors.verticalCenter: parent.verticalCenter
        count: root.pageCount
        current: root.page
        visible: root.pageCount > 1 && !root.showsMessage && !root.blank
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
            number: root.cardNumber
        }
    }

    Component {
        id: chartsComponent
        WidgetCharts {
            items: root.pageItems
            numbers: root.itemNumbers
            onItemActivated: position => root.itemActivated(position)
        }
    }

    Component {
        id: gaugesComponent
        WidgetGauges {
            items: root.pageItems
            numbers: root.itemNumbers
            onItemActivated: position => root.itemActivated(position)
            dial: root.content.variant === "dial"
        }
    }

    Component {
        id: listComponent
        WidgetList {
            items: root.pageItems
            numbers: root.itemNumbers
            onItemActivated: position => root.itemActivated(position)
            rows: root.content.variant === "rows"
            perPage: root.perPage
        }
    }

    Component {
        id: mediaComponent
        WidgetMedia {
            media: root.content.media ?? ({})
            number: root.cardNumber
            units: root.units
            canToggle: root.content.canTogglePlayback ?? false
        }
    }

    Component {
        id: statsComponent
        WidgetStats {
            items: root.pageItems
            numbers: root.itemNumbers
            onItemActivated: position => root.itemActivated(position)
            ringPalette: root.content.palette ?? []
            staleIcon: root.content.staleIcon ?? ""
        }
    }

    Component {
        id: timerComponent
        WidgetTimer {
            content: root.content
            number: root.cardNumber
        }
    }
}
