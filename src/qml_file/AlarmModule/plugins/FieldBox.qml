import QtQuick 2.15

Rectangle {
    property alias label: lbl.text
    default property alias content: holder.data

    anchors.left: parent.left
    anchors.right: parent.right
    anchors.margins: 8
    height: 40
    color: "#f0f0f0"
    border.color: "#999"
    border.width: 1
    radius: 4

    Text {
        id: lbl
        anchors.left: parent.left
        anchors.leftMargin: 8
        anchors.verticalCenter: parent.verticalCenter
        width: 90
        elide: Text.ElideRight
    }
    Item {
        id: holder
        anchors.left: lbl.right
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom
    }
}