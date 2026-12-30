import QtQuick
import CustomComponents 1.0

Item {
    Row{
        id: ice_fans_group
        z:6
        height: mainLayer.height * 0.52
        AnimatedImage{
            source: "qrc:/cpm/Coller.png"
            fillMode: Image.PreserveAspectFit
            id: alarm_fan
            height: parent.height * 0.33
            width: height
            RotationAnimation{
                target: alarm_fan
                from: 0
                to: 360
                duration: 2000
                loops: Animation.Infinite
                running: CompressorSceneController.alarmFanStatus
            }

        }
        AnimatedImage{
            source: "qrc:/cpm/Coller.png"
            fillMode: Image.PreserveAspectFit
            id:working_fan_0
            height: parent.height * 0.33
            width: height
            transformOrigin: Item.Center
            RotationAnimationCast {
                id: rotationTransform0
                angle: 0
                duration: 1000
                centerX: working_fan_0.width / 2
                centerY: working_fan_0.height / 2
                speed: CompressorSceneController.freqIceFans
            }

            transform: [rotationTransform0]
        }
        AnimatedImage{
            source: "qrc:/cpm/Coller.png"
            fillMode: Image.PreserveAspectFit
            id: working_fan_1
            height: parent.height * 0.33
            width: height
            RotationAnimationCast {
                        id: rotationTransform1
                        angle: 0
                        duration: 2000
                        centerX: working_fan_1.width / 2
                        centerY: working_fan_1.height / 2
                        speed: CompressorSceneController.freqIceFans
                    }

                    transform: [rotationTransform1]
        }
    }
}

