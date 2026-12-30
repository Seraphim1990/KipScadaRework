import QtQuick

// FanStatusText
Column {
    property string frequency: "111"//"####"
    property string current: "222"//"####"
    property string pressure: "333"//"####"

    property real sizeForFont: 16

    height: frequency_txt.height + current_txt.height + pressure_txt.height

    Text {
        id: frequency_txt
        text: frequency
        font.family: "Helvetica"
        font.pixelSize: sizeForFont
        color: "black"

    }

    Text {
        id: current_txt
        text: current
        font.family: "Helvetica"
        font.pixelSize: sizeForFont
        color: "black"
    }

    Text {
        id: pressure_txt
        text: pressure
        font.family: "Helvetica"
        font.pixelSize: sizeForFont
        color: "black"
    }
}
