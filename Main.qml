import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic
import "src/qml_file"
import "src/qml_file/SupItems/ServerErr"
import "src/qml_file/SupItems/AlarmScreen"
import "src/qml_file/AlarmModule/MainModule"

ApplicationWindow {
    width: 1024
    height: 768
    visible: true
    title: qsTr("Программа опитування")
    id: mainWindow

    MainViev { // я знаю, опечатка!
        z: 1
        anchors.fill: parent
    }

    Rectangle {
        z: 2
        id: alCountView
        height: parent.height * 0.1
        width: height
        radius: height/2
        anchors {
            top: parent.top
            left: parent.left
            topMargin: 5
            leftMargin: 5
        }

        property int alCount: AlarmController.alarmCount
        color: alCount > 0 ? "#fa4682" : "#81f78c"
        Text {
            id: alCountText
            text: alCountView.alCount
            font.pixelSize: parent.height * 0.7
            wrapMode: Text.WordWrap
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            color: "black"
            anchors {
                horizontalCenter: alCountView.horizontalCenter
                bottom: alCountView.bottom
                bottomMargin: alCountView.height * 0.07
            }
        }
        MouseArea {
            anchors.fill: parent
            hoverEnabled: true
            onClicked: {
                alMdl.show()
            }
        }
    }
    AlarmModelView {
        z: 3
        id: alMdl
        width: parent.width
        height: parent.height
    }

    ServerErr {
        z: 5
        isAct: APIClient.serverErr
    }

    AlarmScreen {
        z: 5
        id: alarmScreen
        alTxt: AlarmController.alarmTxt
        Connections {
            target: AlarmController
            function onAlarm() {
                alarmScreen.riseAlarm();
            }
        }
    }

    Component.onCompleted: {
        showMaximized();
        APIClient.runAPISWorker();
        // alMdl.hide()
    }
}