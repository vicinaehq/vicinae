import QtQuick
import Vicinae

Item {
    id: root

    property color swatchColor: "transparent"
    property real ringWidth: 3
    property real checkerSize: 6

    implicitWidth: 48
    implicitHeight: 48

    onSwatchColorChanged: canvas.requestPaint()

    Rectangle {
        anchors.fill: parent
        radius: width / 2
        color: Theme.isDark ? Qt.rgba(Theme.foreground.r, Theme.foreground.g, Theme.foreground.b, 0.85) : "#ffffff"
        border.width: Theme.isDark ? 0 : 1
        border.color: Theme.divider
    }

    Canvas {
        id: canvas
        anchors.fill: parent
        anchors.margins: root.ringWidth
        onWidthChanged: requestPaint()
        onHeightChanged: requestPaint()

        onPaint: {
            const ctx = getContext("2d");
            ctx.reset();
            ctx.beginPath();
            ctx.ellipse(0, 0, width, height);
            ctx.clip();

            if (root.swatchColor.a < 1) {
                ctx.fillStyle = "#ffffff";
                ctx.fillRect(0, 0, width, height);
                ctx.fillStyle = "#cccccc";
                for (let y = 0; y < height; y += root.checkerSize) {
                    for (let x = (y / root.checkerSize) % 2 * root.checkerSize; x < width; x += root.checkerSize * 2)
                        ctx.fillRect(x, y, root.checkerSize, root.checkerSize);
                }
            }

            ctx.fillStyle = root.swatchColor;
            ctx.fillRect(0, 0, width, height);
        }
    }
}
