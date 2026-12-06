pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

ListPage {
    searchPlaceholder: qsTr("Search players...")

    model: SectionListModel {
        Section {
            name: qsTr("Players")
            items: Media.players

            row: player => ({
                        id: player.id,
                        title: player.title || player.identity,
                        subtitle: player.artist,
                        icon: player.icon,
                        keywords: [player.title,
                            {
                                text: player.artist,
                                weight: 0.8
                            },
                            {
                                text: player.identity,
                                weight: 0.6
                            }
                        ],
                        accessories: player.playing ? [
                            {
                                text: qsTr("Playing"),
                                color: "green",
                                icon: Img.icon(BuiltinIcon.PlayFilled)
                            }
                        ] : player.paused ? [
                            {
                                text: qsTr("Paused"),
                                icon: Img.icon(BuiltinIcon.PauseFilled)
                            }
                        ] : []
                    })

            actions: ActionPanel {
                id: panel

                required property var item

                ViewAction {
                    title: panel.item.playing ? qsTr("Pause") : qsTr("Play")
                    icon: Img.icon(panel.item.playing ? BuiltinIcon.Pause : BuiltinIcon.Play)
                    onTriggered: Media.playPause(panel.item.id)
                }

                ViewAction {
                    enabled: panel.item.canGoNext
                    title: qsTr("Next Track")
                    icon: Img.icon(BuiltinIcon.Forward)
                    onTriggered: Media.next(panel.item.id)
                }

                ViewAction {
                    enabled: panel.item.canGoPrevious
                    title: qsTr("Previous Track")
                    icon: Img.icon(BuiltinIcon.Rewind)
                    onTriggered: Media.previous(panel.item.id)
                }
            }
        }
    }
}
