import QtQuick 2.15
import QtQuick.Controls

import "../plugins"

Item {
    id: editAlItem
    anchors.fill: parent
    visible: false
    focus: visible
    Keys.onEscapePressed: hide()

    // "new" або "edit"
    property string mode: "new"
    property string errorMsg: ""
    readonly property var form: formLoader.item

    // --- затемнення, яке ковтає кліки ---
    Rectangle {
        z: -1
        anchors.fill: parent
        color: "black"
        opacity: 0.8
        MouseArea {
            anchors.fill: parent
            hoverEnabled: true
            acceptedButtons: Qt.AllButtons
        }
    }

    component ActionButton: Rectangle {
        id: btn
        property alias label: lbl.text
        property color baseColor: "#bdb5f7"
        property color hoverColor: "#8472f7"
        signal clicked()
        height: 40
        radius: 5
        color: area.containsMouse ? hoverColor : baseColor
        Text {
            id: lbl
            anchors.fill: parent
            anchors.margins: 10
            font.family: "Helvetica"
            fontSizeMode: Text.Fit
            minimumPixelSize: 10
            font.pixelSize: 100
            wrapMode: Text.WordWrap
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            color: "black"
        }
        MouseArea {
            id: area
            anchors.fill: parent
            hoverEnabled: true
            onClicked: btn.clicked()
        }
    }

    Rectangle {
        id: panel
        anchors.centerIn: parent
        width: 400
        height: 600
        radius: 5
        color: "#e0dcfc"

        ComboBox {
            id: combo
            anchors.top: parent.top
            width: parent.width
            model: ["Не вибрано", "Рівність", "Гістерезис", "Осмос", "Середнє"]
            enabled: editAlItem.mode === "new"
        }

        Component { id: equalForm;      EqualAlarm {} }
        Component { id: hysteresisForm; HysteresisAlarm {} }
        Component { id: osmosForm;      OsmosAlarm {} }
        Component { id: averageForm;      AverageAlarm {} }

        Loader {
            id: formLoader
            anchors {
                top: combo.bottom
                left: parent.left
                right: parent.right
                bottom: errorText.top
            }
            active: combo.currentIndex > 0
            sourceComponent: combo.currentIndex === 1 ? equalForm
                           : combo.currentIndex === 2 ? hysteresisForm
                           : combo.currentIndex === 3 ? osmosForm
                           : combo.currentIndex === 4 ? averageForm
                           : null
        }

        Text {
            id: errorText
            anchors {
                left: parent.left
                right: parent.right
                bottom: buttonRow.top
                margins: 8
            }
            height: text === "" ? 0 : implicitHeight
            text: editAlItem.errorMsg
            color: "#b00020"
            wrapMode: Text.WordWrap
            horizontalAlignment: Text.AlignHCenter
        }

        Row {
            id: buttonRow
            anchors {
                bottom: parent.bottom
                left: parent.left
                right: parent.right
            }
            height: 40

            readonly property int count: editAlItem.mode === "edit" ? 3 : 2

            ActionButton {
                id: submBtn
                width: buttonRow.width / buttonRow.count
                label: editAlItem.mode === "new" ? qsTr("Створити") : qsTr("Зберегти")
                opacity: (editAlItem.form && editAlItem.form.valid) ? 1.0 : 0.5
                onClicked: editAlItem.save()
            }

            ActionButton {
                id: cancelBtn
                width: buttonRow.width / buttonRow.count
                label: qsTr("Скасувати")
                baseColor: "#d9d9d9"
                hoverColor: "#b5b5b5"
                onClicked: editAlItem.hide()
            }

            ActionButton {
                id: delBtn
                visible: editAlItem.mode === "edit"
                width: visible ? buttonRow.width / buttonRow.count : 0
                label: confirmTimer.running ? qsTr("Точно видалити?") : qsTr("Видалити")
                baseColor: confirmTimer.running ? "#f7a5a5" : "#bdb5f7"
                hoverColor: confirmTimer.running ? "#f46b6b" : "#8472f7"
                onClicked: editAlItem.remove()
            }
        }

        // другий клік по «Видалити» треба зробити за 3 секунди
        Timer {
            id: confirmTimer
            interval: 3000
        }
    }

    // ---------- логіка ----------

    function save() {
        if (!form) {
            errorMsg = qsTr("Оберіть тип аварії")
            return
        }
        if (!form.valid) {
            errorMsg = qsTr("Перевірте заповнення полів")
            return
        }
        if (AlarmController.submit(JSON.stringify(form.toJson()))) {
            hide()
        } else {
            errorMsg = qsTr("Не вдалося зберегти, деталі в логах")
        }
    }

    function remove() {
        if (!form) return
        if (!confirmTimer.running) {        // перший клік: просимо підтвердження
            confirmTimer.start()
            return
        }
        confirmTimer.stop()
        const req = JSON.stringify({ "action": "remove", "tag": form.tag })
        if (AlarmController.submit(req)) {
            hide()
        } else {
            errorMsg = qsTr("Не вдалося видалити, деталі в логах")
        }
    }

    function showNew() {
        mode = "new"
        errorMsg = ""
        confirmTimer.stop()
        combo.currentIndex = 0
        visible = true
        if (form) form.reset()
    }

    function showEdit(configJson) {
        mode = "edit"
        errorMsg = ""
        confirmTimer.stop()

        let type = ""
        try { type = JSON.parse(configJson).type } catch (e) {}
        const types = { "EQUAL": 1, "HYSTERESIS": 2, "OSMOS": 3, "AVERAGE": 4 }
        combo.currentIndex = types[type] || 0

        visible = true
        // Loader міг ще не створити форму: заповнюємо після оновлення біндінгів
        Qt.callLater(function() {
            if (form) {
                form.reset()
                form.fromJson(configJson)
                form.tagLocked = true
            }
        })
    }

    function hide() {
        confirmTimer.stop()
        visible = false
    }
}