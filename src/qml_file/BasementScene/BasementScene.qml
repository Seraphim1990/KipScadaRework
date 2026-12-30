import QtQuick 2.15
import "../Other"

Rectangle {
    id: basementScene
    color: "#a78663"

    ConnectingLost {
        z: 10
        visible: BasementSceneController.connectLost
    }

    Image {
        id: mainLayer
        source: "qrc:/PD/PidvalUpdate.png"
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

    Text {
        z:6
        id: dirt_lvl_txt
        anchors {
            top: mainLayer.top
            left: mainLayer.left
            topMargin: mainLayer.height * 0.2
            leftMargin: mainLayer.width * 0.065
        }
        font.pixelSize: mainLayer.height * 0.06
        font.family: "Helvetica"
        text: BasementSceneController.dirtyWaterLevelTxt
    }

    Rectangle{
        z:4
        id: level_dirt
        color: "#2880f6"
        property real level: BasementSceneController.dirtyWaterLevel
        anchors.left: mainLayer.left
        anchors.bottom: mainLayer.bottom
        anchors.bottomMargin: mainLayer.height /1080 * (1080 - 993)
        width: mainLayer.width / 1440 * (86)
        height: (mainLayer.height / 1080 * (1080 - 325)) / 200 * (level * 100)
    }

    Text {
        z:6
        id: osmos_lvl_txt
        anchors {
            top: mainLayer.top
            right: mainLayer.right
            topMargin: mainLayer.height * 0.2
            rightMargin: mainLayer.width * 0.075
        }
        font.pixelSize: mainLayer.height * 0.06
        font.family: "Helvetica"
        text: BasementSceneController.osmosWaterLevelTxt
    }

    Rectangle{
        z:4
        id: level_osmos
        color: "#71aeff"
        property real level: BasementSceneController.osmosWaterLevel
        anchors.right: mainLayer.right
        anchors.bottom: mainLayer.bottom
        anchors.bottomMargin: mainLayer.height /1080 * (1080 - 993)
        width: mainLayer.width / 1440 * (1440 - 1340)
        height: (mainLayer.height / 1080 * (1080 - 325)) / 200 * (level * 100)
    }

    FreqPump{
        id: osm_pump_1
        z:4
        width: mainLayer.paintedWidth * 0.063
        height: width
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.paintedWidth * 0.2005
        anchors.top: mainLayer.top
        anchors.topMargin: mainLayer.paintedHeight * 0.3185
        stat: BasementSceneController.osmos1Btn
        running_pump: BasementSceneController.osmos1Running
    }
    FreqPump{
        id: osm_pump_2
        z:4
        width: mainLayer.paintedWidth * 0.063
        height: width
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.paintedWidth * 0.3285
        anchors.top: mainLayer.top
        anchors.topMargin: mainLayer.paintedHeight * 0.3185
        stat: BasementSceneController.osmos2Btn
        running_pump: BasementSceneController.osmos2Running
    }

    Text {
        z:6
        id: p_before_osm
        font.family: "Helvetica"
        font.pixelSize: mainLayer.height * 0.06
        color: "black"
        anchors.top: mainLayer.top
        anchors.topMargin: mainLayer.paintedHeight * 0.14
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.paintedWidth * 0.27
        text: BasementSceneController.osmos1PressTxt
    }

    FreqPump{
        id: after_osm_pump_1
        z:4
        width: mainLayer.paintedWidth * 0.063
        height: width
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.paintedWidth * 0.69
        anchors.top: mainLayer.top
        anchors.topMargin: mainLayer.paintedHeight * 0.738
        stat: BasementSceneController.afterOsmos1Btn
        running_pump: BasementSceneController.afterOsmos1Running
    }
    FreqPump{
        id: after_osm_pump_2
        z:4
        width: mainLayer.paintedWidth * 0.063
        height: width
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.paintedWidth * 0.8183
        anchors.top: mainLayer.top
        anchors.topMargin: mainLayer.paintedHeight * 0.738
        stat: BasementSceneController.afterOsmos2Btn
        running_pump: BasementSceneController.afterOsmos2Running
    }
    Text {
        z:6
        id: p_after_osm
        text: BasementSceneController.afterOsmos1PressTxt
        font.family: "Helvetica"
        font.pixelSize: mainLayer.height * 0.06
        color: "black"
        anchors.top: mainLayer.top
        anchors.topMargin: mainLayer.paintedHeight * 0.56
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.paintedWidth * 0.71
    }
    OsmosAnim{
        id: osmos_block
        z:4
        width: mainLayer.paintedWidth * 0.115
        anchors.left: mainLayer.left
        anchors.leftMargin: mainLayer.paintedWidth * 0.516
        anchors.top: mainLayer.top
        anchors.topMargin: mainLayer.paintedHeight * 0.14
        status_osmos: BasementSceneController.osmosStatus
    }

    OsmosStatusText{
        id:osm_stat_text
        z: 6
        fontSize: mainLayer.height * 0.06
        status_osmos: BasementSceneController.osmosStatus
        anchors.bottom: osmos_block.top
        anchors.horizontalCenter: osmos_block.horizontalCenter
        anchors.bottomMargin: -mainLayer.height * 0.05
    }

    onWidthChanged: mainLayer.updateForm();
    onHeightChanged: mainLayer.updateForm();
    Component.onCompleted: mainLayer.updateForm()
}
