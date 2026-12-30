import QtQuick 2.15

Canvas {
    id: canvas
    anchors.fill: parent

    // Властивості для координат вершин
    property real sideLength: Math.min(width, height) * 0.7 // Довжина сторони (90% від меншого розміру)
    property real centerX: width * 0.55
    property real centerY: height *0.6
    property real radius: sideLength / Math.sqrt(3) // Радіус описаного кола

    property real lOnePointX: centerX // Вершина A (вгорі)
    property real lOnePointY: centerY - radius
    property real lTwoPointX: centerX - radius * Math.cos(Math.PI / 6) // Вершина B (лівий низ), 30° = π/6
    property real lTwoPointY: centerY + radius * Math.sin(Math.PI / 6)
    property real lThreePointX: centerX + radius * Math.cos(Math.PI / 6) // Вершина C (правий низ)
    property real lThreePointY: centerY + radius * Math.sin(Math.PI / 6)

    property color colorL1L2: "blue"
    property color colorL2L3: "blue"
    property color colorL3L1: "blue"

    onPaint: {
        var ctx = canvas.getContext("2d")
        ctx.reset()

        // Білий фон
        //ctx.fillStyle = "white"
        //ctx.fillRect(0, 0, canvas.width, canvas.height)

        // Лінія AB (червона)
        ctx.beginPath()
        ctx.moveTo(lOnePointX, lOnePointY)  // Вершина A
        ctx.lineTo(lTwoPointX, lTwoPointY)  // Вершина B
        ctx.strokeStyle = colorL1L2
        ctx.lineWidth = 3
        ctx.stroke()

        // Лінія BC (зелена)
        ctx.beginPath()
        ctx.moveTo(lTwoPointX, lTwoPointY)  // Вершина B
        ctx.lineTo(lThreePointX, lThreePointY) // Вершина C
        ctx.strokeStyle = colorL2L3
        ctx.lineWidth = 3
        ctx.stroke()

        // Лінія CA (синя)
        ctx.beginPath()
        ctx.moveTo(lThreePointX, lThreePointY) // Вершина C
        ctx.lineTo(lOnePointX, lOnePointY)  // Вершина A
        ctx.strokeStyle = colorL3L1
        ctx.lineWidth = 3
        ctx.stroke()
    }
}
