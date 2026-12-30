import QtQuick 2.15
import QtQuick.Controls
import "../Other"


Rectangle {
    id: middleScene
    gradient: Gradient {
        GradientStop { position: 0.0; color: "#FBF1F5" }
        GradientStop { position: 1.0; color: "#ADA6A9" }
    }

    ConnectingLost {
        z: 10
        visible: MiddleLineController.connectLost
    }

    OtherMiddleLineData {
        id: otherSceneData
        x: width * 0.01
        y: height * 0.01
        z:10
        anchors.left: middleScene.left
        anchors.top: middleScene.top
        anchors.topMargin: middleScene.width * 0.08
    }

    MiddleVoltageCanvas {
        id: middleCanvas
    }

    PhaseCurrent {
        id: currenPhaseOne
        myXCenter: middleCanvas.lOnePointX
        myYCenter: middleCanvas.lOnePointY
        txt: MiddleLineController.l1CurrentTxt
        col: MiddleLineController.l1CurrentAlarm ? "red" : "black"
        color: "#f0f029"
    }
    Text {
        id: phaseOneLabel
        text: "L1"
        anchors {
            bottom: currenPhaseOne.top
            horizontalCenter: currenPhaseOne.horizontalCenter
        }
        font.pixelSize: Math.min(middleScene.width, middleScene.height) * 0.06
    }
    PhaseCurrent {
        id: currenPhaseTwo
        myXCenter: middleCanvas.lTwoPointX
        myYCenter: middleCanvas.lTwoPointY
        txt: MiddleLineController.l2CurrentTxt
        col: MiddleLineController.l2CurrentAlarm ? "red" : "black"
        color: "#14d94f"
    }
    Text {
        id: phaseTwoLabel
        text: "L2"
        anchors {
            top: currenPhaseTwo.bottom
            horizontalCenter: currenPhaseTwo.horizontalCenter
        }
        font.pixelSize: Math.min(middleScene.width, middleScene.height) * 0.06
    }

    PhaseCurrent {
        id: currenPhaseThree
        myXCenter: middleCanvas.lThreePointX
        myYCenter: middleCanvas.lThreePointY
        txt: MiddleLineController.l3CurrentTxt
        col: MiddleLineController.l3CurrentAlarm ? "red" : "black"
        color: "#f04e18"
    }
    Text {
        id: phaseThreeLabel
        text: "L3"
        anchors {
            top: currenPhaseThree.bottom
            horizontalCenter: currenPhaseThree.horizontalCenter
        }
        font.pixelSize: Math.min(middleScene.width, middleScene.height) * 0.06
    }

    VoltageBetweenPhases {
        id: voltageBetweenL1L2
        myXCenter: middleCanvas.lTwoPointX + (middleCanvas.lOnePointX - middleCanvas.lTwoPointX) / 2
        myYCenter: middleCanvas.lTwoPointY - (middleCanvas.lTwoPointY - middleCanvas.lOnePointY) / 2
        txt: MiddleLineController.v1Txt
        col: MiddleLineController.v1Alarm ? "red" : "black"
    }
    VoltageBetweenPhases {
        id: voltageBetweenL2L3
        myXCenter: middleCanvas.lTwoPointX + (middleCanvas.lThreePointX - middleCanvas.lTwoPointX) / 2
        myYCenter: middleCanvas.lTwoPointY
        txt: MiddleLineController.v2Txt
        col: MiddleLineController.v2Alarm ? "red" : "black"
    }
    VoltageBetweenPhases {
        id: voltageBetweenL3L1
        myXCenter: middleCanvas.lOnePointX + (middleCanvas.lThreePointX - middleCanvas.lOnePointX) / 2
        myYCenter: middleCanvas.lThreePointY - (middleCanvas.lThreePointY - middleCanvas.lOnePointY) / 2
        txt: MiddleLineController.v3Txt
        col: MiddleLineController.v3Alarm ? "red" : "black"
    }
}
