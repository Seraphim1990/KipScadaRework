import QtQuick 2.15

Item {
    // статус зьєднання з сервером

    width: parent.width
    height: parent.height
    anchors.top: parent.top
    x: 0

    property bool isAct: true
    id: servEr

    z:6
    Rectangle {
        z:0
        anchors.fill: parent
        color: "black"
        opacity: 0.6
    }

    Rectangle {
        z: 1
        width: parent.width / 2
        height: parent.height / 2
        radius: width / 30
        anchors.centerIn: parent
        color: "#b2b4b8"

        Text {
            text: "Відсутнє з'єднання з сервером"
            font.pixelSize: parent.width / 10
            width: parent.width - 20
            wrapMode: Text.WordWrap
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            anchors.centerIn: parent
        }
    }
    MouseArea {
        anchors.fill: parent
        onDoubleClicked: {parent.hide()}
    }

    function show() {
        servEr.visible = true;
        servEr.x = 0;
    }
    function hide() {
        servEr.visible = false;
        servEr.x = parent.width + 1;
    }
    onIsActChanged: {
        if (isAct) servEr.show()
        else servEr.hide()
    }
}