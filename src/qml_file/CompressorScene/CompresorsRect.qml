// CompresorsRect
import QtQuick

Item {

    property int cmp_1: 0
    property int cmp_2: 0

    Rectangle{
        id: copm_0
        width: parent.width/2
        height: parent.height
        color: cmp_1 == 0 ? "gray" : "green"
        Behavior on color {
            enabled: cmp_1 != 2
            ColorAnimation {
                duration: 1000
            }
        }
        SequentialAnimation on color {
            loops: Animation.Infinite  // Безкінечна анімація, якщо cmp_2 == 2
            running: cmp_1 == 2 // Запуск анімації лише за умови cmp_2 == 2
            ColorAnimation {
                to: "red"
                duration: 1500
            }
            ColorAnimation {
                to: "gray"
                duration: 1500
            }
        }
    }

    Rectangle{
        anchors.left: copm_0.right
        anchors.top: copm_0.top
        id: comp_1
        width: parent.width/2
        height: parent.height
        color: cmp_2 == 0 ? "gray" : "green"
        Behavior on color {
            enabled: cmp_2 != 2
            ColorAnimation {
                duration: 1000
            }
        }
        SequentialAnimation on color {
            loops: Animation.Infinite // Безкінечна анімація, якщо cmp_2 == 2
            running: cmp_2 == 2 // Запуск анімації лише за умови cmp_2 == 2
            ColorAnimation {
                to: "red"
                duration: 1500
            }
            ColorAnimation {
                to: "gray"
                duration: 1500
            }
        }
    }
}



