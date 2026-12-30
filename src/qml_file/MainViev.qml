import QtQuick
import "WaterBastScene"
import "CompressorScene"
import "BasementScene"
import "MiddleLineScene"

Item {
    id: root
    width: 800
    height: 600

    state: "GRID"

    states: [
        State { name: "GRID" },
        State { name: "W_BAST" },
        State { name: "CMP" },
        State { name: "OSMOS" },
        State { name: "M_V" }
    ]

    // --- 1. WaterBastSceneMain (Праворуч зверху) ---
    WaterBastSceneMain {
        id: w_bast
        width: parent.width / 2
        height: parent.height / 2
        z: 1

        anchors {
            top: parent.top
            right: parent.right
        }

        states: [
            State {
                name: "MAXIMIZED"
                when: root.state === "W_BAST"
                AnchorChanges {
                    target: w_bast
                    anchors.top: root.top
                    anchors.bottom: root.bottom
                    anchors.left: root.left
                    anchors.right: root.right
                }
                PropertyChanges {
                    target: w_bast
                    width: undefined
                    height: undefined
                    z: 2
                }
                PropertyChanges {
                    target: mist_w_bast
                    opacity: 0.0 // Примусово скидаємо opacity в максимумі
                }
            },
            State {
                name: "HIDDEN"
                when: root.state !== "GRID" && root.state !== "W_BAST"
                PropertyChanges {
                    target: w_bast
                    visible: false
                    z: 1
                }
            }
        ]
        Rectangle {
            id: mist_w_bast
            anchors.fill: parent
            color: "black"
            opacity: 0.0
            z: 999
        }

        MouseArea {
            hoverEnabled: true
            anchors.fill: parent
            onClicked: root.state = (root.state === "W_BAST" ? "GRID" : "W_BAST")

            onEntered: {
                if (root.state === "GRID") mist_w_bast.opacity = 0.2
            }
            onExited: mist_w_bast.opacity = 0.0
        }
    }

    // --- 2. CompressorScene (Ліворуч зверху) ---
    CompressorScene {
        id: cmp
        width: parent.width / 2
        height: parent.height / 2
        z: 1

        anchors {
            top: parent.top
            left: parent.left
        }

        states: [
            State {
                name: "MAXIMIZED"
                when: root.state === "CMP"
                AnchorChanges {
                    target: cmp
                    anchors.top: root.top
                    anchors.bottom: root.bottom
                    anchors.left: root.left
                    anchors.right: root.right
                }
                PropertyChanges {
                    target: cmp
                    width: undefined
                    height: undefined
                    z: 2
                }
                PropertyChanges {
                    target: mist_cmp
                    opacity: 0.0
                }
            },
            State {
                name: "HIDDEN"
                when: root.state !== "GRID" && root.state !== "CMP"
                PropertyChanges {
                    target: cmp
                    visible: false
                    z: 1
                }
            }
        ]
        Rectangle {
            id: mist_cmp
            anchors.fill: parent
            color: "black"
            opacity: 0.0
            z: 999
        }

        MouseArea {
            hoverEnabled: true
            anchors.fill: parent
            onClicked: root.state = (root.state === "CMP" ? "GRID" : "CMP")

            onEntered: {
                if (root.state === "GRID") mist_cmp.opacity = 0.2
            }
            onExited: mist_cmp.opacity = 0.0
        }
    }

    // --- 3. BasementScene / osmos (Ліворуч знизу) ---
    BasementScene {
        id: osmos
        width: parent.width / 2
        height: parent.height / 2
        z: 1

        anchors {
            bottom: parent.bottom
            left: parent.left
        }

        states: [
            State {
                name: "MAXIMIZED"
                when: root.state === "OSMOS"
                AnchorChanges {
                    target: osmos
                    anchors.top: root.top
                    anchors.bottom: root.bottom
                    anchors.left: root.left
                    anchors.right: root.right
                }
                PropertyChanges {
                    target: osmos
                    width: undefined
                    height: undefined
                    z: 2
                }
                PropertyChanges {
                    target: mist_osmos
                    opacity: 0.0
                }
            },
            State {
                name: "HIDDEN"
                when: root.state !== "GRID" && root.state !== "OSMOS"
                PropertyChanges {
                    target: osmos
                    visible: false
                    z: 1
                }
            }
        ]
        Rectangle {
            id: mist_osmos
            anchors.fill: parent
            color: "black"
            opacity: 0.0
            z: 999
        }

        MouseArea {
            hoverEnabled: true
            anchors.fill: parent
            onClicked: root.state = (root.state === "OSMOS" ? "GRID" : "OSMOS")

            onEntered: {
                if (root.state === "GRID") mist_osmos.opacity = 0.2
            }
            onExited: mist_osmos.opacity = 0.0
        }
    }

    // --- 4. MiddleVoltageScene (Праворуч знизу) ---
    MiddleVoltageScene {
        id: m_v
        width: parent.width / 2
        height: parent.height / 2
        z: 1

        anchors {
            bottom: parent.bottom
            right: parent.right
        }

        states: [
            State {
                name: "MAXIMIZED"
                when: root.state === "M_V"
                AnchorChanges {
                    target: m_v
                    anchors.top: root.top
                    anchors.bottom: root.bottom
                    anchors.left: root.left
                    anchors.right: root.right
                }
                PropertyChanges {
                    target: m_v
                    width: undefined
                    height: undefined
                    z: 2
                }
                PropertyChanges {
                    target: mist_m_v
                    opacity: 0.0
                }
            },
            State {
                name: "HIDDEN"
                when: root.state !== "GRID" && root.state !== "M_V"
                PropertyChanges {
                    target: m_v
                    visible: false
                    z: 1
                }
            }
        ]
        Rectangle {
            id: mist_m_v
            anchors.fill: parent
            color: "black"
            opacity: 0.0
            z: 999
        }

        MouseArea {
            hoverEnabled: true
            anchors.fill: parent
            onClicked: root.state = (root.state === "M_V" ? "GRID" : "M_V")

            onEntered: {
                if (root.state === "GRID") mist_m_v.opacity = 0.2
            }
            onExited: mist_m_v.opacity = 0.0
        }
    }
}