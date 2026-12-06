pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

ViewPage {
    id: root

    required property TranscribeProgress transcription

    title: transcription.title
    icon: transcription.icon
    searchInteractive: false

    actions: ActionPanel {
        preset: ActionPanel.Form

        ViewAction {
            title: qsTr("Stop & Transcribe")
            icon: Img.icon(BuiltinIcon.Stop)
            enabled: root.transcription.recording
            onTriggered: root.transcription.stop()
        }
    }

    Column {
        anchors.centerIn: parent
        spacing: 16
        width: Math.min(parent.width - 48, 280)

        AudioLevelMeter {
            width: parent.width
            height: 6
            level: root.transcription.audioLevel
            visible: !root.transcription.busy
        }

        PulsingDots {
            anchors.horizontalCenter: parent.horizontalCenter
            active: root.transcription.busy
            visible: root.transcription.busy
        }

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            visible: !root.transcription.busy
            text: root.transcription.elapsedTime
            color: Qt.rgba(Theme.foreground.r, Theme.foreground.g, Theme.foreground.b, 0.5)
            font.family: Theme.fontFamily
            font.pointSize: Theme.regularFontSize
        }

        Text {
            visible: root.transcription.errorMessage.length > 0
            anchors.horizontalCenter: parent.horizontalCenter
            text: root.transcription.errorMessage
            color: Qt.rgba(1, 0.3, 0.3, 0.9)
            font.family: Theme.fontFamily
            font.pointSize: Theme.smallerFontSize
            wrapMode: Text.Wrap
            width: parent.width
            horizontalAlignment: Text.AlignHCenter
        }
    }
}
