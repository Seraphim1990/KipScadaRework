import QtQuick

Rectangle {
    property string txt: ""
    z:6
    height: cmpStatusTxt.implicitHeight
    width: cmpStatusTxt.implicitWidth * 1.2
    color: "#cad4af"
    radius: cmpStatusTxt.implicitHeight * 0.2
    border {
        color: "black"
        width: cmpStatusTxt.implicitHeight * 0.01
    }

    Text {
        id: cmpStatusTxt
        text: parent.txt
        font.pixelSize: mainLayer.width * 0.03
        anchors.centerIn: parent
        color: text === "Аварія" ? "red" : "black"
    }
}