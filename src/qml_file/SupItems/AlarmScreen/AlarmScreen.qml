import QtQuick
import QtMultimedia

Rectangle {
    property string alTxt: ""
    id: alarmWid

    // Початковий стан: прихований за правим краєм батьківського елемента
    x: parent ? parent.width : 0
    y: 0
    width: parent ? parent.width : 0
    height: parent ? parent.height : 0
    visible: false

    color: Qt.rgba(0.5, 0, 0, 0.3) // Виправлено діапазон Qt.rgba (0.0 - 1.0)

    // Клік поза центральним вікном — квитанція аварії (скидання)
    MouseArea {
        z: 2
        anchors.fill: parent
        preventStealing: true
        onClicked: {
            ackAlarm();
        }
    }

    Rectangle {
            width: parent.width * 0.75
            height: parent.height * 0.75
            color: "#87CEEB"
            anchors.centerIn: parent
            border.color: "black"
            border.width: 0.5
            radius: 6

            Text {
                // Заповнюємо весь внутрішній простір прямокутника з невеликими відступами
                anchors.fill: parent
                anchors.margins: 10

                text: alarmWid.alTxt
                font.family: "Helvetica"

                // Налаштування автомасштабування і перенесення
                fontSizeMode: Text.Fit
                minimumPixelSize: 10    // Мінімальний розмір шрифту, нижче якого не опускатиметься
                font.pixelSize: 100     // Бажаний максимальний стартовий розмір (двигунок сам зменшить до Fit)

                wrapMode: Text.WordWrap
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                color: "black"
            }
        }

    MediaPlayer {
        id: playMusic
        source: "qrc:/alarm/Alarm.wav"
        loops: MediaPlayer.Infinite
        audioOutput: AudioOutput {}
    }

    SequentialAnimation on color {
        id: alAnimation
        loops: Animation.Infinite
        running: false
        ColorAnimation {
            to: Qt.rgba(1.0, 0, 0, 0.7) // Повний червоний з прозорістю
            duration: 333
        }
        ColorAnimation {
            to: Qt.rgba(0.1, 0, 0, 0.1)
            duration: 333
        }
    }

    // --- Функція активації аварії (на весь екран) ---
    function riseAlarm() {
        visible = true;
        x = 0; // Повертаємо на екран (розгортаємо на всю ширину)
        playMusic.play();
        alAnimation.running = true;
    }

    // --- Функція квитанції/закриття (хочемо сховати за правий бік) ---
    function ackAlarm() {
        playMusic.stop();
        alAnimation.running = false;
        x = parent ? parent.width : 0; // Зсуваємо лівим боком до правого боку батька (ховаємо праворуч)
        visible = false; // Робимо невидимим, щоб не перекривало інші елементи
    }
}