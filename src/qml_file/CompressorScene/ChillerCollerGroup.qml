import QtQuick

Item {
    Row{
        id:chil_fan_row_0
        height: mainLayer.paintedHeight * 0.085
        spacing: mainLayer.paintedWidth * 0.013

        ChillerFan{
            id: chiller_fan_0
            height: chil_fan_row_0.height
            width: height
        }
        ChillerFan{
            id: chiller_fan_1
            height: chil_fan_row_0.height
            width: height
        }
        ChillerFan{
            id: chiller_fan_2
            height: chil_fan_row_0.height
            width: height
        }
    }
    Row{
        id:chil_fan_row_1
        height: chil_fan_row_0.height
        anchors.top:chil_fan_row_0.bottom
        anchors.horizontalCenter: chil_fan_row_0.horizontalCenter
        spacing: mainLayer.paintedWidth * 0.013
        ChillerFan{
            id: chiller_fan_3
            height: chil_fan_row_1.height
            width: height
        }
        ChillerFan{
            id: chiller_fan_4
            height: chil_fan_row_1.height
            width: height
        }
        ChillerFan{
            id: chiller_fan_5
            height: chil_fan_row_1.height
            width: height
        }
    }
}
