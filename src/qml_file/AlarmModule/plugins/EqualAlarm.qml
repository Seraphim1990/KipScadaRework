import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    id: editMenu
    implicitWidth: 320
    implicitHeight: 280

    property string type: "EQUAL"
    property string tag: ""
    property string alarmTxt: ""
    property real setPoint: 0.0
    property bool tagLocked: false
    property bool setpointOk: true

    readonly property string logic: logicCombo.currentIndex === 0 ? "EQ" : "NOT_EQ"
    readonly property bool valid: tag.trim() !== "" && alarmTxt.trim() !== "" && setpointOk

    // Рядок форми: підпис ліворуч, вміст праворуч
    component FieldBox: Rectangle {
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
        }
        Item {
            id: holder
            anchors.left: lbl.right
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.bottom: parent.bottom
        }
    }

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
        id: logicBox
        anchors.top: alarmBox.bottom
        label: qsTr("Логіка:")
        ComboBox {
            id: logicCombo
            anchors.fill: parent
            anchors.margins: 6
            model: [qsTr("Рівність"), qsTr("Нерівність")]

            background: Rectangle {
                color: "#ffffff"
                border.color: logicCombo.hovered || logicCombo.down ? "#666" : "#999"
                border.width: 1
                radius: 3
            }
            contentItem: Text {
                leftPadding: 8
                rightPadding: logicCombo.indicator.width + 8
                text: logicCombo.displayText
                color: "#222"
                verticalAlignment: Text.AlignVCenter
                elide: Text.ElideRight
            }
            indicator: Canvas {
                x: logicCombo.width - width - 8
                y: (logicCombo.height - height) / 2
                width: 12
                height: 8
                onPaint: {
                    var ctx = getContext("2d")
                    ctx.reset()
                    ctx.moveTo(0, 0)
                    ctx.lineTo(width, 0)
                    ctx.lineTo(width / 2, height)
                    ctx.closePath()
                    ctx.fillStyle = "#555"
                    ctx.fill()
                }
            }
            popup: Popup {
                y: logicCombo.height
                width: logicCombo.width
                implicitHeight: contentItem.implicitHeight
                padding: 1
                contentItem: ListView {
                    clip: true
                    implicitHeight: contentHeight
                    model: logicCombo.popup.visible ? logicCombo.delegateModel : null
                    currentIndex: logicCombo.highlightedIndex
                    ScrollIndicator.vertical: ScrollIndicator { }
                }
                background: Rectangle {
                    color: "#ffffff"
                    border.color: "#999"
                    border.width: 1
                    radius: 3
                }
            }
            delegate: ItemDelegate {
                id: comboItem
                required property string modelData
                required property int index
                width: logicCombo.width
                height: 32
                highlighted: logicCombo.highlightedIndex === index
                contentItem: Text {
                    text: comboItem.modelData
                    color: "#222"
                    elide: Text.ElideRight
                    verticalAlignment: Text.AlignVCenter
                    leftPadding: 8
                }
                background: Rectangle {
                    color: comboItem.highlighted ? "#e0e0e0" : "transparent"
                    radius: 2
                }
            }
        }
    }

    FieldBox {
        id: setpointBox
        anchors.top: logicBox.bottom
        label: qsTr("Уставка:")
        TextField {
            id: setpointEdit
            anchors.fill: parent
            anchors.margins: 6
            placeholderText: "0.0"
            inputMethodHints: Qt.ImhFormattedNumbersOnly
            color: editMenu.setpointOk ? "black" : "red"

            onTextChanged: {
                const normalized = text.trim().replace(',', '.')
                const ok = normalized !== "" && !isNaN(Number(normalized))
                editMenu.setpointOk = ok
                if (ok) editMenu.setPoint = parseFloat(normalized)
            }
        }
    }

    function toJson() {
        return {
            "type": type,
            "tag": tag.trim(),
            "alarmTxt": alarmTxt.trim(),
            "logic": logic,
            "setPoint": setPoint
        }
    }

    function reset() {
        tagLocked = false
        tagEdit.text = ""
        alarmEdit.text = ""
        logicCombo.currentIndex = 0
        setpointEdit.text = "0.0"
    }

    function fromJson(jsonString) {
        let data
        try {
            data = JSON.parse(jsonString)
        } catch (e) {
            console.warn("EqualAlarm.fromJson: невалідний JSON", e)
            return false
        }
        if (data.tag !== undefined)      tagEdit.text = data.tag
        if (data.alarmTxt !== undefined) alarmEdit.text = data.alarmTxt
        if (data.logic !== undefined)    logicCombo.currentIndex = data.logic === "NOT_EQ" ? 1 : 0
        if (data.setPoint !== undefined) setpointEdit.text = String(data.setPoint)
        return true
    }
}