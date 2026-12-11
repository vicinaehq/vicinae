pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

Item {
    id: root

    property var media: ({})
    property int number: 0
    property int units: 12
    property bool canToggle: false
    property real now: Date.now()

    // the narrowest card stacks the button above the text
    readonly property bool compact: root.units <= 3
    readonly property bool playing: root.media.isPlaying ?? false
    readonly property var duration: root.media.duration
    readonly property bool hasDuration: root.duration !== undefined && root.duration !== null && root.duration > 0
    // the position advances from its sample while playing
    readonly property real position: {
        const base = root.media.position ?? 0;
        const elapsed = root.playing ? Math.max(0, (root.now - (root.media.observedAt ?? root.now)) / 1000) : 0;
        const current = base + elapsed;
        return root.hasDuration ? Math.min(current, root.duration) : current;
    }

    function format(seconds: real): string {
        const total = Math.max(0, Math.floor(seconds));
        const h = Math.floor(total / 3600);
        const m = Math.floor((total % 3600) / 60);
        const s = String(total % 60).padStart(2, "0");
        return h > 0 ? `${h}:${String(m).padStart(2, "0")}:${s}` : `${m}:${s}`;
    }

    Timer {
        interval: 1000
        repeat: true
        running: root.playing && root.visible
        triggeredOnStart: true
        onTriggered: root.now = Date.now()
    }

    ViciImage {
        id: playButton
        visible: root.canToggle
        anchors.left: parent.left
        anchors.leftMargin: root.compact ? 10 : 12
        y: root.compact ? 10 : Math.round((root.height - height) / 2)
        width: root.compact ? 16 : 22
        height: width
        // a click goes to the card, as in Raycast: playback is Ctrl+P
        source: root.playing ? (root.media.pauseIcon ?? "") : (root.media.playIcon ?? "")
    }

    Column {
        anchors.left: playButton.visible && !root.compact ? playButton.right : parent.left
        anchors.leftMargin: root.compact ? 10 : playButton.visible ? 10 : 12
        anchors.right: artwork.left
        anchors.rightMargin: root.compact ? 6 : 10
        // compact: at the bottom as in Raycast, but never over the play button; otherwise centred. A position rather
        // than anchors that come and go, which Qt doesn't re-apply when the card changes size.
        y: root.compact ? Math.max(playButton.y + playButton.height + 2, root.height - 8 - implicitHeight) : Math.round((root.height - implicitHeight) / 2)
        spacing: 1

        Text {
            visible: text !== ""
            width: parent.width
            text: root.media.artist ?? ""
            color: Theme.textMuted
            font.pointSize: Theme.smallerFontSize
            elide: Text.ElideRight
            maximumLineCount: 1
        }

        Text {
            width: Math.min(implicitWidth, parent.width - (mediaNumber.visible ? mediaNumber.width + 6 : 0))
            text: root.media.title ?? ""
            color: Theme.foreground
            font.pointSize: Theme.regularFontSize * 0.9
            font.weight: Font.DemiBold
            elide: Text.ElideRight
            maximumLineCount: 1

            // as in Raycast, the number follows the title, which makes room
            WidgetNumberBadge {
                id: mediaNumber
                x: parent.width + 6
                anchors.verticalCenter: parent.verticalCenter
                number: root.number
            }
        }

        Row {
            visible: root.hasDuration && root.units >= 6
            width: parent.width
            spacing: 6
            topPadding: 5

            Rectangle {
                anchors.verticalCenter: parent.verticalCenter
                width: parent.width - (remaining.visible ? remaining.width + 6 : 0)
                height: 2
                radius: 1
                color: Config.withAlpha(Theme.foreground, 0.15)

                Rectangle {
                    width: root.hasDuration ? parent.width * root.position / root.duration : 0
                    height: parent.height
                    radius: 1
                    color: Theme.foreground
                }
            }

            Text {
                id: remaining
                visible: root.units >= 8
                anchors.verticalCenter: parent.verticalCenter
                text: root.hasDuration ? `-${root.format(root.duration - root.position)}` : ""
                color: Theme.textMuted
                font.pointSize: Theme.smallerFontSize * 0.95
                font.features: {
                    "tnum": 1
                }
            }
        }
    }

    Rectangle {
        id: artwork
        anchors.right: parent.right
        anchors.rightMargin: root.compact ? 8 : 10
        anchors.verticalCenter: parent.verticalCenter
        width: root.compact ? 46 : 44
        height: width
        radius: 6
        color: Config.withAlpha(Theme.foreground, 0.08)
        clip: true

        ViciImage {
            id: artworkImage
            anchors.fill: parent
            source: root.media.artwork ?? ""
            fillMode: Image.PreserveAspectCrop
            visible: (root.media.artwork ?? "") !== "" && status !== ViciImage.Error
        }

        ViciImage {
            visible: !artworkImage.visible
            anchors.centerIn: parent
            width: 18
            height: 18
            source: root.media.placeholder ?? ""
        }
    }

    ViciImage {
        visible: (root.media.appIcon ?? "") !== ""
        anchors.horizontalCenter: artwork.right
        anchors.verticalCenter: artwork.top
        anchors.horizontalCenterOffset: -3
        anchors.verticalCenterOffset: 3
        width: 14
        height: 14
        source: root.media.appIcon ?? ""
    }
}
