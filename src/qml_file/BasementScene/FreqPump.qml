import QtQuick 2.15

Rectangle {
    property int stat: 0
    property bool running_pump: false

    color: stat === 1 ? "green": "gray"

    AnimatedImage {
        id: pump
        source: "qrc:/watbas/Pump_ring.png"
        anchors.fill: parent
        fillMode: Image.PreserveAspectFit

        RotationAnimation {
            target: pump
            from: 0
            to: 360
            duration: 2000
            loops: Animation.Infinite
            running: running_pump
        }
    }

    SequentialAnimation {
        id: colorAnim
        loops: Animation.Infinite
        running: stat === 2
        ColorAnimation {
            target: parent
            to: "red"
            duration: 1500
        }
        ColorAnimation {
            target: parent
            to: "gray"
            duration: 1500
        }
    }
}
