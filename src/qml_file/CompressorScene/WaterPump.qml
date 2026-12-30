import QtQuick

Rectangle {
    color: "green"
    AnimatedImage{
        id:pump
        source: "qrc:/cpm/Pump_ring.png"
        anchors.fill: parent

        RotationAnimation{
            target: pump
            from: 0
            to: 360
            duration: 2000
            loops: Animation.Infinite
            running: true
        }
    }
}
