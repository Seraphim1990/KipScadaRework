import QtQuick 2.15
import QtQuick.Controls
Column {
    property real fontRealSize: Math.min(parent.width, parent.height) * 0.06


    Text {
        id: powerLabel
        text: MiddleLineController.totalPowerTxt
        color: "black"
        font.pixelSize: fontRealSize
    }
    Text {
        id: reactiveLabel
        text: MiddleLineController.totalKVarTxt
        color: MiddleLineController.totalKVarAlarm ? "red" : "black"
        font.pixelSize: fontRealSize
    }
    Text {
        id: cosPhsLabel
        text: MiddleLineController.totalPhiTxt
        color: MiddleLineController.totalPhiAlarm ? "red" : "black"
        font.pixelSize: fontRealSize
    }
    Text {
        id: freqLabel
        text: MiddleLineController.frequencyTxt
        color: "black"
        font.pixelSize: fontRealSize
    }
}
