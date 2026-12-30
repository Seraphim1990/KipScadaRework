import QtQuick

Rectangle {

    property real first_svіtch: 437 / 1430
    property real second_svitch: 517 / 1430
    property color hot_color: "blue"//compreccor_cscene.chill_water_color //властивість із с++, потім додам
    property color cold_color: "blue"//compreccor_cscene.ice_water_color // властивість із с++, потім додам

    gradient: Gradient{
        orientation: Gradient.Horizontal
        GradientStop{position: 0.0; color: hot_color}
        GradientStop{position: first_svіtch; color: hot_color}
        GradientStop{position: second_svitch; color: cold_color}
        GradientStop{position: 1.0; color: cold_color}
    }
}
