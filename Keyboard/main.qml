import QtQuick
import CustomComponents
import QtQuick.VirtualKeyboard

Item {
    required property Main pluginInterface

    anchors.fill: parent ? parent : undefined
    visible: true

    property bool showKeyboard: false

    Rectangle {
        id: btnRect
        x: parent.width - width - 32
        y: (parent.height - height) / 2
        width: 80
        height: 80
        color: "#44FFFFFF"
        border.width: 4
        border.color: "#20000000"
        radius: 40

        Image {
            source: Qt.resolvedUrl("../images/keyboard.png")
            fillMode: Image.PreserveAspectCrop
            width: 48
            height: 48
            opacity: 0.6
            anchors.centerIn: parent
        }

        MouseArea {
            anchors.fill: parent

            property real preX: 0
            property real preY: 0
            property bool dragging: false

            onPressed: {
                preX = mouseX
                preY = mouseY
                parent.color = "#66FFFFFF"
                dragging = false
            }

            onReleased: {
                parent.color = "#44FFFFFF"
            }

            onPositionChanged: {
                var rx = mouseX - preX, ry = mouseY - preY
                if(rx*rx+ry*ry > 16*16) {
                    dragging = true
                    parent.color = "#44FFFFFF"
                }

                if(dragging) {
                    parent.x += rx
                    parent.y += ry
                }
            }

            onClicked: {
                if(!dragging) {
                    showKeyboard = !showKeyboard
                }
            }
        }
    }

    Rectangle {
        id: keyboardRect
        width: 1100
        height: keyboardPane.height + 16
        anchors.right: btnRect.right
        anchors.top: btnRect.bottom
        anchors.topMargin: 32
        radius: 8
        color: "#20000000"
        visible: showKeyboard

        InputPanel {
            id: keyboardPane
            x: 8
            y: 8
            width: parent.width - 16
        }

        MouseArea {
            width: 64
            height: 64
            anchors.bottom: parent.bottom

            property real preX: 0
            property real preY: 0
            onPressed: {
                preX = mouseX
                preY = mouseY
            }
            onPositionChanged: {
                btnRect.x += mouseX - preX
                btnRect.y += mouseY - preY
            }
        }

        MouseArea {
            width: 64
            height: 64
            anchors.bottom: parent.bottom
            anchors.right: parent.right

            property real preX: 0
            property real preY: 0
            onPressed: {
                preX = mouseX
                preY = mouseY
            }
            onPositionChanged: {
                btnRect.x += mouseX - preX
                btnRect.y += mouseY - preY
            }
        }
    }
}

