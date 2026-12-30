import QtQuick 2.15

Rectangle {
    width: Math.min(parent.width, parent.height) * 0.15
    height: width
    radius: width / 2
    property string txt: ""
    property color col: "black"

    property int myXCenter: 0
    property int myYCenter: 0

    x: myXCenter - width / 2
    y: myYCenter - height / 2

    Text {
        anchors.centerIn: parent
        text: parent.txt
        font.pixelSize: parent.width * 0.2
        color: parent.col
        z: 2
    }
    border.color: "black"
    border.width: 3
}
