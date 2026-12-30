import QtQuick 2.15
import "../Other"

Item {
    Rectangle{
        // фон
        z:0
        color: "#eaf7c7"
        anchors.fill: parent
    }
    ConnectingLost {
        z: 10
        visible: CompressorSceneController.connectLost
    }

    Image {
        id: mainLayer
        source: "qrc:/cpm/main_item.png" // TODO зробити нормальні шляхи, довбана QML
        fillMode: Image.PreserveAspectFit

        anchors.centerIn: parent
        z: 5
        property real contetnScaleFactor: sourceSize.width / sourceSize.height


        function updateForm() : void {
            if (parent.height <= 0 || parent.width <= 0 || sourceSize.height <= 0) return;

            if (parent.height * contetnScaleFactor > parent.width) {
                width = parent.width;
                height = width / contetnScaleFactor;
            } else {
                height = parent.height;
                width = height * contetnScaleFactor;
            }
        }
        onStatusChanged: {
            if (status === Image.Ready) updateForm();
        }
    }
    // фронтальний блок
    IceCoolersGroup{
        id: ice_fans_group
        z:6
        height: mainLayer.height
        anchors.top: mainLayer.top
        anchors.topMargin: mainLayer.height * 200 / 1075
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.width * 551 / 1430
    }

    ChillerCollerGroup{
        id: chiller_cooler_group
        z:6
        height: mainLayer.height * 0.085
        anchors.top: mainLayer.top
        anchors.topMargin: mainLayer.height * 200 / 1075
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.width * 87 / 1430
    }

    FanStatusText{
        // чіллер
        sizeForFont: mainLayer.height / 50
        z:6
        id: chiller_fans_status
        anchors.bottom: mainLayer.bottom
        anchors.bottomMargin: mainLayer.height * (1075 - 230) / 1075
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.width * 412 / 1430
        frequency: CompressorSceneController.freqChillFansTxt
        pressure: CompressorSceneController.pFreonChillerTxt
        current: CompressorSceneController.currentChillerFansTxt
    }

    FanStatusText{
        // чіллер
        sizeForFont: mainLayer.height / 50
        z:6
        id: ice_fans_status
        anchors.bottom: mainLayer.bottom
        anchors.bottomMargin: mainLayer.height * (1075 - 230) / 1075
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.width * 1125 / 1430
        frequency: CompressorSceneController.freqIceFansTxt
        pressure: CompressorSceneController.pFreonIceTxt
        current: CompressorSceneController.currentIceFansTxt
    }

    Text{
        id: chiller_temperature
        z: 6
        text: CompressorSceneController.chillWaterTTxt
        font.pixelSize: mainLayer.width / 40
        font.family: "Helvetica"
        color: "black"
        anchors.top: mainLayer.top
        anchors.topMargin: mainLayer.height * 956 / 1075
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.width * 208 / 1430
    }

    Text{
        id: icer_temperature
        z: 6
        text: CompressorSceneController.iceWaterTTxt
        font.pixelSize: mainLayer.width / 40
        font.family: "Helvetica"
        color: "black"
        anchors.top: mainLayer.top
        anchors.topMargin: mainLayer.height * 956 / 1075
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.width * 850 / 1430
    }
    Grabber{
        z:6
        width: mainLayer.width / 15
    }

    // тиловий блок

    WaterPump{
        // насос ціркуляції, може колись заведем на скаду
        z: 4
        width: mainLayer.width * (1358 - 1310) / 1430
        height: width
        anchors.top: mainLayer.top
        anchors.topMargin: mainLayer.height * 882 / 1075
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.width * 1299 / 1430
    }
    TempertureRectangle{
        z:3
        cold_color: CompressorSceneController.iceWaterTColor
        hot_color: CompressorSceneController.chillWaterTColor
        anchors.left: mainLayer.left
        anchors.right: mainLayer.right
        anchors.top: mainLayer.top
        anchors.topMargin: mainLayer.height * 730 / 1075
        anchors.bottom: mainLayer.bottom
    }

    CompresorsRect{
        id: ice_compressor
        z: 4
        width: mainLayer.width * (945 - 850) / 1430 * 2
        height: mainLayer.width * (510 - 439) / 1075
        anchors.top: mainLayer.top
        anchors.topMargin: mainLayer.height * 434 / 1075
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.width * 860 / 1430
        cmp_1: CompressorSceneController.iceCmp1State
        cmp_2: CompressorSceneController.iceCmp2State
    }
    CpmStateRect {
        z: 6
        txt: CompressorSceneController.iceCmp1StateTxt
        anchors {
            right: ice_compressor.left
            rightMargin: mainLayer.width * 0.017
            verticalCenter: ice_compressor.verticalCenter
        }
    }
    CpmStateRect {
        z: 6
        txt: CompressorSceneController.iceCmp2StateTxt
        anchors {
            left: ice_compressor.right
            verticalCenter: ice_compressor.verticalCenter
        }
    }

    CompresorsRect{
        id: chill_compressor
        z: 4
        width: mainLayer.width * (945 - 850) / 1430 * 2
        height: mainLayer.width * (510 - 439) / 1075
        anchors.top: mainLayer.top
        anchors.topMargin: mainLayer.height * 0.4
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.width * 0.1
        cmp_1: CompressorSceneController.chillCmp1State
        cmp_2: CompressorSceneController.chillCmp2State
    }
    CpmStateRect {
        z: 6
        txt: CompressorSceneController.chillCmp1StateTxt
        anchors {
            right: chill_compressor.left
            rightMargin: mainLayer.width * 0.01
            verticalCenter: chill_compressor.verticalCenter
        }
    }
    CpmStateRect {
        z: 6
        txt: CompressorSceneController.chillCmp2StateTxt
        anchors {
            left: chill_compressor.right
            verticalCenter: chill_compressor.verticalCenter
        }
    }

    ChillerPlate{
        id: chiller_palte
        z:4
        color: (chill_compressor.cmp_1 == 1 || chill_compressor.cmp_2 == 1) ? "blue" : "gray"
        width: mainLayer.width * (376 - 100) / 1430
        height: mainLayer.height * (695 - 540) / 1075
        anchors.top: mainLayer.top
        anchors.topMargin: mainLayer.height * 540 / 1075
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.width * 100 / 1430
    }

    IcePlates{
        cmp_1: ice_compressor.cmp_1
        cmp_2: ice_compressor.cmp_2
        id:ice_plates
        z: 4
        width: mainLayer.width * (1094 - 820) / 1430
        height: mainLayer.height * (699 - 539) / 1075
        anchors.top: mainLayer.top
        anchors.topMargin: mainLayer.height * 537 / 1075
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.width * 810 / 1430
    }

    onWidthChanged: mainLayer.updateForm();
    onHeightChanged: mainLayer.updateForm();
    Component.onCompleted: mainLayer.updateForm()
}
