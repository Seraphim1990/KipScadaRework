import QtQuick

Rectangle {
    property int status_osmos: 0
    property real fontSize: 10
    property var messages: ["####", "Аварійний стоп", "Стоп", "Очікування", "Старт", "Виробництво",
        "Мийка 1", "СІР старт", "СІР", "Мийка 2", "Вимкнено", "Аварія PS1", "Аварія PS2", "Аварія PS3"
        ,"Аварія помпи", "Аварія TDC"]

    border.color: "black"
    border.width: 3
    radius: 5
    color: "#00000000"
    width: osmos_stat_txt.implicitWidth + 20
    height: osmos_stat_txt.implicitHeight + 20

    Text {
        id: osmos_stat_txt
        anchors.centerIn: parent
        // Перевіряємо, чи існує елемент в масиві за таким індексом
        text: (status_osmos >= 0 && status_osmos < messages.length) ? messages[status_osmos] : "####"
        font.pixelSize: fontSize
    }
}
