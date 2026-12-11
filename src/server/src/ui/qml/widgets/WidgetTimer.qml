pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

// A countdown to `endsAt` or a stopwatch from `startedAt`, ticking every second.
Item {
    id: root

    property var content: ({})
    property int number: 0
    property real now: Date.now()

    function has(value: var): bool {
        return value !== undefined && value !== null;
    }

    readonly property bool countdown: root.has(root.content.endsAt)
    readonly property bool paused: root.has(root.content.pausedAt)
    readonly property real at: root.paused ? root.content.pausedAt : root.now
    readonly property real milliseconds: root.countdown ? Math.max(0, root.content.endsAt - root.at) : Math.max(0, root.at - (root.content.startedAt ?? root.at))
    readonly property bool hasBar: root.countdown && root.has(root.content.duration) && root.content.duration > 0
    readonly property real progress: root.hasBar ? Math.min(1, Math.max(0, 1 - root.milliseconds / root.content.duration)) : 0

    function format(ms: real): string {
        // a countdown shows the second it's in, so it reaches 0:00 when it ends
        const total = root.countdown ? Math.ceil(ms / 1000) : Math.floor(ms / 1000);
        const h = Math.floor(total / 3600);
        const m = Math.floor((total % 3600) / 60);
        const s = String(total % 60).padStart(2, "0");
        return h > 0 ? `${h}:${String(m).padStart(2, "0")}:${s}` : `${m}:${s}`;
    }

    readonly property bool ended: root.countdown && root.milliseconds === 0

    // ticks when the shown second changes, and stops once a countdown is over
    Timer {
        id: tick
        repeat: true
        running: !root.paused && !root.ended && root.visible
        triggeredOnStart: true
        onTriggered: {
            root.now = Date.now();
            const into = root.milliseconds % 1000;
            tick.interval = root.countdown ? (into || 1000) : 1000 - into;
        }
    }

    Text {
        id: time
        anchors.right: parent.right
        anchors.rightMargin: 12
        anchors.top: parent.top
        anchors.topMargin: 11
        text: root.format(root.milliseconds)
        color: root.paused ? Theme.textMuted : Theme.foreground
        font.pointSize: Theme.regularFontSize * 0.95
        font.weight: Font.DemiBold
        font.features: {
            "tnum": 1
        }
    }

    Text {
        anchors.left: parent.left
        anchors.leftMargin: 12
        anchors.baseline: time.baseline
        width: Math.min(implicitWidth, time.x - 8 - 12 - (timerNumber.visible ? timerNumber.width + 6 : 0))
        text: root.content.title ?? ""
        color: Theme.foreground
        font.pointSize: Theme.regularFontSize * 0.9
        font.weight: Font.Medium
        elide: Text.ElideRight
        maximumLineCount: 1

        // as in Raycast, the number follows the title, which makes room
        WidgetNumberBadge {
            id: timerNumber
            x: parent.width + 6
            anchors.verticalCenter: parent.verticalCenter
            number: root.number
        }
    }

    Text {
        visible: text !== ""
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.leftMargin: 12
        anchors.rightMargin: 12
        anchors.top: time.bottom
        anchors.topMargin: 1
        text: root.content.subtitle ?? ""
        color: Theme.textMuted
        font.pointSize: Theme.smallerFontSize
        elide: Text.ElideRight
        maximumLineCount: 1
    }

    Rectangle {
        visible: root.hasBar
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.leftMargin: 12
        anchors.rightMargin: 12
        anchors.bottomMargin: 10
        height: 4
        radius: 2
        color: Config.withAlpha(root.content.color || Theme.accent, 0.2)

        Rectangle {
            width: parent.width * root.progress
            height: parent.height
            radius: 2
            color: root.content.color || Theme.accent
        }
    }
}
