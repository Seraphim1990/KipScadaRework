import QtQuick

Rectangle {
    property color state: "red"
    Behavior on color {
            ColorAnimation {
                duration: 5000 // Тривалість анімації в мілісекундах
            }
        }
}
