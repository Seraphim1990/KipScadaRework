import QtQuick

Row {
    property int cmp_1: 0
    property int cmp_2: 0

    property color on_working: (cmp_1 === 1 || cmp_2 === 1) ? "blue" : "gray"
    property int switch_color: 10000
    Rectangle{
        property bool status: CompressorSceneController.icePlate1Hot
        height: parent.height
        width: parent.width * 1/5
        color:status ? "red" : on_working
        Behavior on color {
                ColorAnimation {
                    duration: switch_color // Тривалість анімації в мілісекундах
                }
            }
    }
    Rectangle{
        property bool status: CompressorSceneController.icePlate2Hot
        height: parent.height
        width: parent.width * 1/5
        color:status ? "red" : on_working
        Behavior on color {
                ColorAnimation {
                    duration: switch_color // Тривалість анімації в мілісекундах
                }
            }
    }
    Rectangle{
        property bool status: CompressorSceneController.icePlate3Hot
        height: parent.height
        width: parent.width * 1/5
        color:status ? "red" : on_working
        Behavior on color {
                ColorAnimation {
                    duration: switch_color // Тривалість анімації в мілісекундах
                }
            }
    }
    Rectangle{
        property bool status: CompressorSceneController.icePlate4Hot
        height: parent.height
        width: parent.width * 1/5
        color:status ? "red" : on_working
        Behavior on color {
                ColorAnimation {
                    duration: switch_color // Тривалість анімації в мілісекундах
                }
            }
    }
    Rectangle{
        property bool status: CompressorSceneController.icePlate5Hot
        height: parent.height
        width: parent.width * 1/5
        color:status ? "red" : on_working
        Behavior on color {
                ColorAnimation {
                    duration: switch_color // Тривалість анімації в мілісекундах
                }
            }
    }
}
