import QtQuick 2.15
import QtQuick.Controls

Item {
    id: alView
    visible: false                      // стартує схованим, без зсуву по x

    property real baseFontSize: 16

    // тло, яке ковтає кліки
    Rectangle {
        z: -1
        anchors.fill: parent
        color: "#fbfcd4"
        opacity: 0.95
        MouseArea {
            anchors.fill: parent
            hoverEnabled: true
            acceptedButtons: Qt.AllButtons
        }
    }

    EditModule {
        id: editWid
        z: 5
        visible: false
    }

    // --- Кнопки зверху (справа наліво) ---
    component TopButton: Rectangle {
        id: btn
        property alias label: lbl.text
        signal clicked()
        height: lbl.implicitHeight + alView.baseFontSize * 0.8
        width: lbl.implicitWidth + alView.baseFontSize * 1.2
        border.color: "black"
        border.width: 1
        radius: 6
        color: "#d4fcea"
        Text {
            id: lbl
            anchors.centerIn: parent
            font.pixelSize: alView.baseFontSize
            font.bold: true
        }
        MouseArea {
            anchors.fill: parent
            onClicked: btn.clicked()
        }
    }

    TopButton {
        id: closeBtn
        label: qsTr("Закрити")
        anchors { right: parent.right; top: parent.top; rightMargin: 10; topMargin: 10 }
        onClicked: alView.hide()
    }
    TopButton {
        id: updateBtn
        label: qsTr("Оновити стани")
        anchors { right: closeBtn.left; top: parent.top; rightMargin: 10; topMargin: 10 }
        onClicked: AlarmController.updateStates()
    }
    TopButton {
        id: createBtn
        label: qsTr("Створити")
        anchors { right: updateBtn.left; top: parent.top; rightMargin: 10; topMargin: 10 }
        onClicked: editWid.showNew()
    }

    // --- Хедер ---
    Item {
        id: viewHeader
        height: alView.baseFontSize * 2.5
        anchors { left: parent.left; right: parent.right; top: closeBtn.bottom; leftMargin: 15 }

        readonly property real defCol2X: alView.baseFontSize * 4
        readonly property real defCol3X: alView.baseFontSize * 13
        readonly property real defCol4X: alView.baseFontSize * 22
        readonly property real defCol5X: alView.baseFontSize * 38

        property real col1X: 0
        property real col2X: defCol2X
        property real col3X: defCol3X
        property real col4X: defCol4X
        property real col5X: defCol5X

        function resetColumns() {
            col2X = defCol2X
            col3X = defCol3X
            col4X = defCol4X
            col5X = defCol5X
        }

        Text { text: qsTr("Аварія");       x: viewHeader.col1X; anchors.verticalCenter: parent.verticalCenter; font.pixelSize: alView.baseFontSize; font.bold: true }
        Text { text: qsTr("Тег");          x: viewHeader.col2X; anchors.verticalCenter: parent.verticalCenter; font.pixelSize: alView.baseFontSize; font.bold: true }
        Text { text: qsTr("Повідомлення"); x: viewHeader.col3X; anchors.verticalCenter: parent.verticalCenter; font.pixelSize: alView.baseFontSize; font.bold: true }
        Text { text: qsTr("Значення");     x: viewHeader.col4X; anchors.verticalCenter: parent.verticalCenter; font.pixelSize: alView.baseFontSize; font.bold: true }
    }

    // --- Список ---
    ListView {
        id: listView
        clip: true
        spacing: 8
        model: AlarmController.model
        anchors {
            left: parent.left; right: parent.right
            top: viewHeader.bottom; bottom: parent.bottom
            leftMargin: 15; rightMargin: 15
        }

        Connections {
            target: listView.model
            function onModelReset() { viewHeader.resetColumns() }
        }

        delegate: Rectangle {
            id: delegateItem

            required property string tag
            required property string alarmText
            required property string valueTxt
            required property bool active
            required property string config
            required property bool ignore
            required property string timeLeft

            width: listView.width
            height: alView.baseFontSize * 2.5
            color: active ? "#ffecec" : "white"
            border.color: "#d0d0d0"
            border.width: 1
            radius: 4

            Rectangle {
                id: indRect
                height: parent.height * 0.5
                width: height
                radius: height / 2
                color: delegateItem.active ? "red" : "green"
                anchors.verticalCenter: parent.verticalCenter
                x: viewHeader.col1X + alView.baseFontSize * 0.5
            }

            Text {
                id: tagTextComp
                text: delegateItem.tag
                anchors.verticalCenter: parent.verticalCenter
                x: viewHeader.col2X
                font.pixelSize: alView.baseFontSize
            }

            Text {
                id: alTextComp
                text: delegateItem.alarmText
                anchors.verticalCenter: parent.verticalCenter
                x: viewHeader.col3X
                font.pixelSize: alView.baseFontSize
            }

            Text {
                id: valTextComp
                text: delegateItem.valueTxt
                anchors.verticalCenter: parent.verticalCenter
                x: viewHeader.col4X
                font.pixelSize: alView.baseFontSize
            }

            // Прокид значення
            Rectangle {
                id: ackBtn
                height: parent.height * 0.7
                width: ackTxt.implicitWidth + alView.baseFontSize
                radius: 4
                color: "#e0e0e0"
                border.color: "#b0b0b0"
                anchors.verticalCenter: parent.verticalCenter
                x: viewHeader.col5X

                ColorAnimation {
                    id: animColorBack
                    target: ackBtn
                    property: "color"
                    from: "#ff6b6b"
                    to: "#e0e0e0"
                    duration: 600
                }

                Text {
                    id: ackTxt
                    text: qsTr("Прокинути аварію")
                    anchors.centerIn: parent
                    font.pixelSize: alView.baseFontSize * 0.85
                }

                MouseArea {
                    anchors.fill: parent
                    onClicked: {
                        const normalized = commentEdit.text.trim().replace(',', '.')
                        if (normalized !== "" && !isNaN(Number(normalized))) {
                            AlarmController.throwState(delegateItem.tag, parseFloat(normalized))
                        } else {
                            animColorBack.stop()
                            animColorBack.start()
                        }
                    }
                }
            }

            Rectangle {
                id: textEditBg
                height: parent.height * 0.7
                width: Math.max(commentEdit.implicitWidth + 20, alView.baseFontSize * 4)
                color: "white"
                border.color: "#808080"
                radius: 3
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: ackBtn.right
                anchors.leftMargin: 10

                TextEdit {
                    id: commentEdit
                    text: "0.0"
                    anchors.fill: parent
                    anchors.margins: 4
                    font.pixelSize: alView.baseFontSize * 0.9
                    selectByMouse: true
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }

            // Редагування: форма отримує готовий JSON з ролі config
            Rectangle {
                id: editRowBtn
                height: parent.height * 0.7
                width: editRowTxt.implicitWidth + alView.baseFontSize
                radius: 4
                color: "#d4fcea"
                border.color: "#80b0a0"
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: textEditBg.right
                anchors.leftMargin: 10

                Text {
                    id: editRowTxt
                    text: qsTr("Змінити")
                    anchors.centerIn: parent
                    font.pixelSize: alView.baseFontSize * 0.85
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: editWid.showEdit(delegateItem.config)
                }
            }
            Item {
                id: muteBox
                width: alView.baseFontSize * 15
                height: parent.height * 0.7
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: editRowBtn.right
                anchors.leftMargin: 10

                readonly property int totalMinutes: hoursBox.currentIndex * 60 + minBox.currentIndex * 10

                // вибір тривалості
                Row {
                    visible: !delegateItem.ignore
                    spacing: 4
                    anchors.left: parent.left
                    anchors.verticalCenter: parent.verticalCenter
                    ComboBox {
                        id: hoursBox
                        width: alView.baseFontSize * 6
                        height: muteBox.height
                        font.pixelSize: alView.baseFontSize * 0.85
                        model: [0,1, 2,3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23]
                    }
                    Text { text: qsTr("год"); font.pixelSize: alView.baseFontSize * 0.85; anchors.verticalCenter: parent.verticalCenter }
                    ComboBox {
                        id: minBox
                        width: alView.baseFontSize * 6
                        height: muteBox.height
                        font.pixelSize: alView.baseFontSize * 0.85
                        model: [0, 10, 20, 30, 40, 50]
                    }
                    Text { text: qsTr("хв"); font.pixelSize: alView.baseFontSize * 0.85; anchors.verticalCenter: parent.verticalCenter }
                }

                // залишок часу
                Text {
                    visible: delegateItem.ignore
                    anchors.left: parent.left
                    anchors.verticalCenter: parent.verticalCenter
                    text: delegateItem.timeLeft
                    font.pixelSize: alView.baseFontSize * 0.9
                    font.bold: true
                    color: "#8a5a00"
                }

                // одна кнопка на обидві дії
                Rectangle {
                    id: muteBtn
                    anchors.left: parent.right
                    anchors.leftMargin: 8
                    anchors.verticalCenter: parent.verticalCenter
                    height: parent.height
                    width: muteBtnTxt.implicitWidth + alView.baseFontSize
                    radius: 4
                    color: delegateItem.ignore ? "#ffe3a8" : "#d4fcea"
                    border.color: "#80b0a0"
                    opacity: (delegateItem.ignore || muteBox.totalMinutes > 0) ? 1.0 : 0.5

                    Text {
                        id: muteBtnTxt
                        anchors.centerIn: parent
                        text: delegateItem.ignore ? qsTr("Зняти ігнор") : qsTr("Ігнорувати")
                        font.pixelSize: alView.baseFontSize * 0.85
                    }
                    MouseArea {
                        anchors.fill: parent
                        onClicked: {
                            if (delegateItem.ignore)
                                AlarmController.stopIgnoreAlarm(delegateItem.tag)
                            else if (muteBox.totalMinutes > 0)
                                AlarmController.initIgnoreAlarm(delegateItem.tag, muteBox.totalMinutes)
                        }
                    }
                }
            }

            // Розсуває колонки під найдовший вміст
            Component.onCompleted: {
                const padding = alView.baseFontSize * 1.5
                viewHeader.col3X = Math.max(viewHeader.col3X, tagTextComp.x + tagTextComp.implicitWidth + padding)
                viewHeader.col4X = Math.max(viewHeader.col4X, alTextComp.x + alTextComp.implicitWidth + padding)
                viewHeader.col5X = Math.max(viewHeader.col5X, valTextComp.x + valTextComp.implicitWidth + padding)
            }
        }
    }

    function show() {
        visible = true
        AlarmController.setViewActive(true)
    }

    function hide() {
        editWid.hide()
        visible = false
        AlarmController.setViewActive(false)
        AlarmController.updateStates()   // скидає прокинуті тестові значення на реальні
    }
}