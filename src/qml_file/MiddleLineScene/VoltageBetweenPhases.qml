import QtQuick 2.15

Rectangle {
    width: Math.min(parent.width, parent.height) * 0.15
    height: width
    radius: width / 2
    property string txt: ""
    property color col: "black"
    property int phaseVoltage: 0
    property int phaseVoltageForCustomer: 0

    property int myXCenter: 0
    property int myYCenter: 0

    x: myXCenter - width / 2
    y: myYCenter - height / 2

    Text {
        anchors.centerIn: parent
        text: parent.txt
        font.pixelSize: parent.width * 0.25
        color: parent.col
    }
    border.color: "black"
    border.width: 3
    color: "#c8d0fa"
}
