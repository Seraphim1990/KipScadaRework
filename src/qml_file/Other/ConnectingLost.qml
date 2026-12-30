import QtQuick 2.15

Rectangle {
    anchors.fill: parent

    color: "black"
    opacity: 0.7

    Rectangle {
        width: parent.width / 2
        height: parent.height / 2
        anchors.centerIn: parent

        radius: width / 10

        Text {
            anchors.centerIn: parent
            text: "Відсутнє зьєднання"
            font.pixelSize: parent.width * 0.1
        }
    }
}
