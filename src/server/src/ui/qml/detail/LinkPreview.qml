pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Effects
import QtQuick.Layouts
import Vicinae

ScrollView {
    id: root

    required property string url
    property string title
    property string description
    property string imageSource

    readonly property real cornerRadius: 8
    readonly property real maxImageAspectRatio: 1

    clip: true
    contentWidth: availableWidth

    ColumnLayout {
        width: root.availableWidth
        spacing: 6

        Item {
            visible: root.imageSource !== "" && image.status !== ViciImage.Error
            Layout.fillWidth: true
            Layout.leftMargin: 12
            Layout.rightMargin: 12
            Layout.topMargin: 12
            Layout.preferredHeight: image.implicitWidth > 0 ? width * Math.min(image.implicitHeight / image.implicitWidth, root.maxImageAspectRatio) : 0

            ViciImage {
                id: image
                anchors.fill: parent
                source: root.imageSource
                fillMode: Image.PreserveAspectCrop
                visible: false
                layer.enabled: true
            }

            Rectangle {
                id: imageMask
                anchors.fill: parent
                radius: root.cornerRadius
                antialiasing: true
                visible: false
                layer.enabled: true
            }

            MultiEffect {
                anchors.fill: parent
                source: image
                maskEnabled: true
                maskThresholdMin: 0.5
                maskSpreadAtMin: 1
                maskSource: imageMask
            }
        }

        Text {
            visible: root.title !== ""
            text: root.title
            textFormat: Text.PlainText
            color: Theme.foreground
            font.pointSize: Theme.regularFontSize
            font.bold: true
            wrapMode: Text.Wrap
            maximumLineCount: 3
            elide: Text.ElideRight
            Layout.fillWidth: true
            Layout.leftMargin: 12
            Layout.rightMargin: 12
            Layout.topMargin: root.imageSource === "" ? 12 : 4
        }

        Text {
            visible: root.description !== ""
            text: root.description
            textFormat: Text.PlainText
            color: Theme.foreground
            font.pointSize: Theme.smallerFontSize
            wrapMode: Text.Wrap
            maximumLineCount: 6
            elide: Text.ElideRight
            Layout.fillWidth: true
            Layout.leftMargin: 12
            Layout.rightMargin: 12
        }

        Text {
            text: root.url
            textFormat: Text.PlainText
            color: Theme.textMuted
            font.pointSize: Theme.smallerFontSize
            elide: Text.ElideMiddle
            maximumLineCount: 1
            Layout.fillWidth: true
            Layout.leftMargin: 12
            Layout.rightMargin: 12
            Layout.bottomMargin: 12
        }
    }
}
