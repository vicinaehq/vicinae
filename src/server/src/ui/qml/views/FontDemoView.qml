pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

ViewPage {
    id: root

    required property string family
    required property string specimen

    title: family
    searchInteractive: false

    function moveUp() {
        mdContent.scrollUp();
        return true;
    }
    function moveDown() {
        mdContent.scrollDown();
        return true;
    }

    MarkdownText {
        id: mdContent
        anchors.fill: parent
        markdown: root.specimen
        fontFamily: root.family
    }
}
