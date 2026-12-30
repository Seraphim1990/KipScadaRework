import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    id: editMenu
    implicitWidth: 320
    implicitHeight: 280

    property string type: "OSMOS"
    property string tag: ""
    property string alarmTxt: ""
    property bool tagLocked: false

    readonly property bool valid: tag.trim() !== "" && alarmTxt.trim() !== ""

    FieldBox {
        id: tagBox
        anchors.top: parent.top
        label: qsTr("Тег:")
        TextField {
            id: tagEdit
            anchors.fill: parent
            anchors.margins: 6
            placeholderText: qsTr("введіть тег")
            readOnly: editMenu.tagLocked
            opacity: readOnly ? 0.6 : 1.0
            onTextChanged: editMenu.tag = text
        }
    }

    FieldBox {
        id: alarmBox
        anchors.top: tagBox.bottom
        label: qsTr("Текст аварії:")
        TextField {
            id: alarmEdit
            anchors.fill: parent
            anchors.margins: 6
            placeholderText: qsTr("текст аварії")
            onTextChanged: editMenu.alarmTxt = text
        }
    }

    Text {
        anchors.top: alarmBox.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.margins: 12
        wrapMode: Text.WordWrap
        font.pixelSize: 13
        color: "#555"
        text: qsTr("Унікальний тип аварії з фіксованою логікою, налаштувань немає. "
                   + "Щоб застосувати його до іншого тега, видаліть цю аварію "
                   + "і створіть нову для потрібного тега.")
    }

    function toJson() {
        return { "type": type, "tag": tag.trim(), "alarmTxt": alarmTxt.trim() }
    }

    function reset() {
        tagLocked = false
        tagEdit.text = ""
        alarmEdit.text = ""
    }

    function fromJson(jsonString) {
        let data
        try {
            data = JSON.parse(jsonString)
        } catch (e) {
            console.warn("OsmosAlarm.fromJson: невалідний JSON", e)
            return false
        }
        if (data.tag !== undefined)      tagEdit.text = data.tag
        if (data.alarmTxt !== undefined) alarmEdit.text = data.alarmTxt
        return true
    }
}