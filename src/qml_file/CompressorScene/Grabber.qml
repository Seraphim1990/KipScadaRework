import QtQuick

Image {
    property real x_pos_start: mainLayer.width * 0.13
    property real step_length: (x_pos_start - (mainLayer.width * 0.57)) / 13
    property int step: CompressorSceneController.graberPos
    property int step_before: 0
    property int anim_time: 0

    // start =  mainLayer.width * 0.13
    // stop = mainLayer.width * 0.57

    anchors {
        bottom: mainLayer.bottom
        right: mainLayer.right
        bottomMargin: mainLayer.height * 0.265
        rightMargin: mainLayer.width * 0.13
    }

    id: grabber
    source: "qrc:/cpm/Grabarka.png"
    fillMode: Image.PreserveAspectFit
    Behavior on anchors.rightMargin {
        PropertyAnimation{
            duration: anim_time
            easing.type: Easing.Linear
        }
    }
    onStepChanged: {
        anim_time = Math.abs(step - step_before) * 3000
        step_before = step
        anchors.rightMargin = x_pos_start - step * step_length
    }
    Rectangle{
        id: grabAlarmRect
        property bool graber_alarm: CompressorSceneController.graberAlarm
        property bool end_switch_alarm: CompressorSceneController.endSwitchGraberAlarm
        anchors.fill: grabber
        visible: grabAlarmRect.graber_alarm || grabAlarmRect.end_switch_alarm
        SequentialAnimation on color {
            loops: Animation.Infinite
            running: grabAlarmRect.graber_alarm || grabAlarmRect.end_switch_alarm
            ColorAnimation {
                to: Qt.rgba(255, 0, 0, 0.7)
                duration: 333
            }
            ColorAnimation {
                to: Qt.rgba(25, 0, 0, 0.1)
                duration: 333
            }
        }
    }
}
