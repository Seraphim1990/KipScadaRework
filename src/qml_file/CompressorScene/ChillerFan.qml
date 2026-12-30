//RotatedFan.qml
import QtQuick
import CustomComponents 1.0

Item{
    AnimatedImage{
        id: fan
        //property int factSpeed: 0
        source: "qrc:/cpm/Coller.png"
        fillMode: Image.PreserveAspectFit
        anchors.centerIn: parent
        width: parent.width
        height: parent.height
        transformOrigin: Item.Center
        RotationAnimationCast {
            id: rotationTransform
            angle: 0
            duration: 2000
            speed: CompressorSceneController.freqChillFans
            centerX: fan.width / 2
            centerY: fan.height / 2
        }
        transform: [rotationTransform]
    }
}

