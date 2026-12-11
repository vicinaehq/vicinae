import QtQuick
import Vicinae

Item {
    id: root

    property color swatchColor: "transparent"
    property real radius: 8
    property real checkerSize: 6

    onSwatchColorChanged: canvas.requestPaint()

    Canvas {
        id: canvas
        anchors.fill: parent
        onWidthChanged: requestPaint()
        onHeightChanged: requestPaint()

        onPaint: {
            const ctx = getContext("2d");
            ctx.reset();
            ctx.beginPath();
            ctx.roundedRect(0, 0, width, height, root.radius, root.radius);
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

    Rectangle {
        anchors.fill: parent
        radius: root.radius
        color: "transparent"
        border.width: 1
        border.color: Theme.divider
    }
}
