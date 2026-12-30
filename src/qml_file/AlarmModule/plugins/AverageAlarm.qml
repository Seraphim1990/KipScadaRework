import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    id: editMenu
    implicitWidth: 320
    implicitHeight: 340

    property string type: "AVERAGE"
    property string tag: ""
    property string alarmTxt: ""
    property real setPoint: 0.0
    property real delta: 0.0
    property int window: 20
    property bool tagLocked: false
    property bool setpointOk: true
    property bool deltaOk: true
    property bool windowOk: true

    readonly property string mode: modeCombo.currentIndex === 0 ? "HEATER" : "COOLER"
    readonly property bool valid: tag.trim() !== "" && alarmTxt.trim() !== ""
                                  && setpointOk && deltaOk && windowOk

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

    FieldBox {
        id: modeBox
        anchors.top: alarmBox.bottom
        label: qsTr("Режим:")
        ComboBox {
            id: modeCombo
            anchors.fill: parent
            anchors.margins: 6
            model: [qsTr("Мало (нижче)"), qsTr("Багато (вище)")]
        }
    }

    FieldBox {
        id: setpointBox
        anchors.top: modeBox.bottom
        label: qsTr("Уставка:")
        TextField {
            id: setpointEdit
            anchors.fill: parent
            anchors.margins: 6
            placeholderText: "0.0"
            inputMethodHints: Qt.ImhFormattedNumbersOnly
            color: editMenu.setpointOk ? "black" : "red"
            onTextChanged: {
                const n = text.trim().replace(',', '.')
                const ok = n !== "" && !isNaN(Number(n))
                editMenu.setpointOk = ok
                if (ok) editMenu.setPoint = parseFloat(n)
            }
        }
    }

    FieldBox {
        id: deltaBox
        anchors.top: setpointBox.bottom
        label: qsTr("Дельта:")
        TextField {
            id: deltaEdit
            anchors.fill: parent
            anchors.margins: 6
            placeholderText: "0.0"
            inputMethodHints: Qt.ImhFormattedNumbersOnly
            color: editMenu.deltaOk ? "black" : "red"
            onTextChanged: {
                const n = text.trim().replace(',', '.')
                const v = Number(n)
                const ok = n !== "" && !isNaN(v) && v >= 0
                editMenu.deltaOk = ok
                if (ok) editMenu.delta = v
            }
        }
    }

    FieldBox {
        id: windowBox
        anchors.top: deltaBox.bottom
        label: qsTr("Вимірів:")
        TextField {
            id: windowEdit
            anchors.fill: parent
            anchors.margins: 6
            placeholderText: "20"
            inputMethodHints: Qt.ImhDigitsOnly
            color: editMenu.windowOk ? "black" : "red"
            onTextChanged: {
                const v = Number(text.trim())
                const ok = text.trim() !== "" && Number.isInteger(v) && v >= 1 && v <= 1000
                editMenu.windowOk = ok
                if (ok) editMenu.window = v
            }
        }
    }

    Text {
        anchors.top: windowBox.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.margins: 12
        wrapMode: Text.WordWrap
        font.pixelSize: 12
        color: "#555"
        visible: editMenu.setpointOk && editMenu.deltaOk && editMenu.windowOk
        text: {
            const lo = (editMenu.setPoint - editMenu.delta).toFixed(2)
            const hi = (editMenu.setPoint + editMenu.delta).toFixed(2)
            const base = editMenu.mode === "HEATER"
                ? qsTr("Аварія, коли середнє < %1, скидання при > %2").arg(lo).arg(hi)
                : qsTr("Аварія, коли середнє > %1, скидання при < %2").arg(hi).arg(lo)
            return base + qsTr(". Середнє за %1 вимірів; до заповнення вікна аварія не спрацьовує.").arg(editMenu.window)
        }
    }

    function toJson() {
        return {
            "type": type,
            "tag": tag.trim(),
            "alarmTxt": alarmTxt.trim(),
            "mode": mode,
            "setPoint": setPoint,
            "delta": delta,
            "window": window
        }
    }

    function reset() {
        tagLocked = false
        tagEdit.text = ""
        alarmEdit.text = ""
        modeCombo.currentIndex = 0
        setpointEdit.text = "0.0"
        deltaEdit.text = "0.0"
        windowEdit.text = "20"
    }

    function fromJson(jsonString) {
        let data
        try {
            data = JSON.parse(jsonString)
        } catch (e) {
            console.warn("AverageAlarm.fromJson: невалідний JSON", e)
            return false
        }
        if (data.tag !== undefined)      tagEdit.text = data.tag
        if (data.alarmTxt !== undefined) alarmEdit.text = data.alarmTxt
        if (data.mode !== undefined)     modeCombo.currentIndex = data.mode === "COOLER" ? 1 : 0
        if (data.setPoint !== undefined) setpointEdit.text = String(data.setPoint)
        if (data.delta !== undefined)    deltaEdit.text = String(data.delta)
        if (data.window !== undefined)   windowEdit.text = String(data.window)
        return true
    }
}