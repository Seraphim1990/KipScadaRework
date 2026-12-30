import QtQuick 2.15
import "../Other"
Rectangle{
    id:bastScene
    //background
    gradient: Gradient{
        orientation: Gradient.Vertical
        GradientStop{position: 0.0; color: "#ffffff"}
        GradientStop{position: 182/882; color: "#f3fbfe"}
        GradientStop{position: 340/882; color: "#e1f1fb"}
        GradientStop{position: 630/882; color: "#dbeffd"}
        GradientStop{position: 674/882; color: "#e2f4fd"}
        GradientStop{position: 822/882; color: "#fdfdfd"}
        GradientStop{position: 823/882; color: "#3b7632"}
        GradientStop{position: 827/882; color: "#9dd169"}
        GradientStop{position: 830/882; color: "#435d30"}
        GradientStop{position: 831/882; color: "#140f11"}
        GradientStop{position: 1.0; color: "#322927"}
    }
    ConnectingLost {
        z: 10
        visible: WaterBastController.connectLost
    }

    Image {
        id: mainLayer
        source: "qrc:/watbas/Water_bast.png" // TODO зробити нормальні шляхи, довбана QML
        fillMode: Image.PreserveAspectFit

        anchors.centerIn: parent
        z: 5
        property real contetnScaleFactor: sourceSize.width / sourceSize.height


        function updateForm() : void {
            if (parent.height <= 0 || parent.width <= 0 || sourceSize.height <= 0) return;

            if (parent.height * contetnScaleFactor > parent.width) {
                width = parent.width;
                height = width / contetnScaleFactor;
            } else {
                height = parent.height;
                width = height * contetnScaleFactor;
            }
        }
        onStatusChanged: {
            if (status === Image.Ready) updateForm();
        }
    }
    Rectangle {
        // рівень в башні
        id: rectLevel

        property real factLevel: WaterBastController.waterBastLevel

        property color topColor: "#3ca5fa"
        property color bottomColor: "#185485"
        property real pixel: mainLayer.height / 882
        property real norm_step:(pixel * 598) + ((pixel * 170) * (factLevel - 11) / 2)
        property real semi_morm_step: (pixel * 543) + ((pixel * 54) * (factLevel - 10))
        property real alarm_step: (pixel * 543) * (factLevel / 10)
        height: factLevel >= 10 ? norm_step :  (factLevel < 10 && factLevel >= 9) ? semi_morm_step : alarm_step
        width: mainLayer.width / 734 * 162

        anchors {
            bottom: mainLayer.bottom
            bottomMargin: mainLayer.height / 882 * 52
            right: mainLayer.right
            rightMargin: mainLayer.width / 734 * 102
        }

        gradient: Gradient{
            orientation: Gradient.Vertical
            GradientStop{position: 0.0; color: rectLevel.topColor}
            GradientStop{position: 1.0; color: rectLevel.bottomColor}
        }
        Behavior on height {
                NumberAnimation {
                    duration: 1000
                    easing.type: Easing.InOutQuad
                }
            }
    }
    Rectangle{
        // врхня заглушкадля рівня
        z:4
        id: rectLevelBrush
        width: rectLevel.width
        anchors.left: rectLevel.left
        anchors.bottom: rectLevel.top
        anchors.top: mainLayer.top
        gradient: Gradient{
            orientation: Gradient.Vertical
            GradientStop{position: 0.0; color: "#34382d"}
            GradientStop{position: 1.0; color: "#262a1f"}
        }
    }
    Rectangle{
        // числовий показник рівня
        width: mainLayer.width / 734 * 200
        height: mainLayer.height / 882 * 60
        color: "#5eb9e9"
        border.color: "black"
        border.width:2
        radius: 6
        z:6

        y: rectLevel.y >= 0 ? rectLevel.y : 0
        x: rectLevel.x - width
        property real levelSize: 0

        Text {
            anchors.centerIn: parent
            text: WaterBastController.waterBastLevelText
            font.family: "Helvetica"
            font.pointSize: Math.max(1, parent.height / 2)
            color: "black"
        }
    }
    Rectangle{
        // насос води
        id: pump
        property int pumpStatus: WaterBastController.waterPumpStatus // TODO
        width: mainLayer.width / 734 * 51
        height: width
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.width / 734 * 162
        anchors.bottom: mainLayer.bottom
        anchors.bottomMargin: mainLayer.height / 882 * 95

        color: pumpStatus === 1 ? "green" : "gray"

        Behavior on color {
            enabled: pump.pumpStatus !== 2
            ColorAnimation {
                duration: 1000
            }
        }
        AnimatedImage{
            id:pumpAnim
            source: "qrc:/watbas/Pump_ring.png" // TODO зробити нормальні шляхи, довбана QML
            anchors.fill: parent
            fillMode: Image.PreserveAspectFit

            RotationAnimation{
                target: pumpAnim
                from: 0
                to: 360
                duration: 2000
                loops: Animation.Infinite
                running: pump.pumpStatus === 1
            }
        }
        SequentialAnimation on color {
            loops: Animation.Infinite
            running: pump.pumpStatus  === 2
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
    Rectangle {
        z:6
        height: pumpStatusTxt.implicitHeight
        width: pumpStatusTxt.implicitWidth * 1.2
        anchors {

            bottom: pump.top
            horizontalCenter: pump.horizontalCenter
        }
        color: "gray"
        radius: mainLayer.width / 50
        border {
            color: "black"
            width: mainLayer.width / 300
        }

        Text {
            id: pumpStatusTxt
            text: WaterBastController.waterPumpStatusTxt
            font.pixelSize: mainLayer.width * 0.05
            anchors.centerIn: parent
            color: text === "Аварія" ? "red" : "black"
        }
    }
    onWidthChanged: mainLayer.updateForm();
    onHeightChanged: mainLayer.updateForm();
    Component.onCompleted: mainLayer.updateForm()
}