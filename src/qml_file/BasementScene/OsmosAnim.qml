import QtQuick

Rectangle{
    property int status_osmos: 10
    height: width / 156 * 800
    color: {
        if (status_osmos === 5) return "#6cf341"                  // Зелений тільки для 5
        if (status_osmos >= 11 && status_osmos <= 15) return "#ff0f57" // Червоний для аварій (11-15)
        if (status_osmos <= 10) return "#c0c0c0"                  // Сірий для всіх інших до 10 (включно з 6)
        return "#ff0f57"                                          // За замовчуванням вище 10
    }
    Behavior on color {
        ColorAnimation {
            duration: 333
        }
    }

    SequentialAnimation on color {
        loops: Animation.Infinite
        running: status_osmos >= 11 && status_osmos <= 15
        ColorAnimation {
            to: "#c0c0c0"
            duration: 1500
        }
        ColorAnimation {
            to: "#ff0f57"
            duration: 1500
        }
    }

    AnimatedImage{
        visible: status_osmos >= 5 && status_osmos <= 9
        id:arrow_queue
        source: "qrc:/PD/ArrowQeue.png"
        width: parent.width
        height: parent.height
        y:0
        NumberAnimation on y {
                    from: 0
                    to: parent.height * 0.059
                    duration: 1000
                    running: status_osmos >= 5 && status_osmos <= 9
                    loops: Animation.Infinite
                }
    }
}
