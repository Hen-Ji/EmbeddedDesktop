import QtQuick

Rectangle {
    id: root
    x: 24
    anchors.bottom: parent ? parent.bottom : undefined
    anchors.bottomMargin: 24
    width: parent ? (parent.width - 48) : undefined
    height: 128
    color: "#44FFFFFF"
    border.color: "#77FFFFFF"
    border.width: 2
    radius: 32
    visible: true

    required property Main pluginInterface

    Row {
        x: 16
        spacing: 0

        Repeater {
            model: pluginInterface.appList

            delegate: Item {
                width: 128
                height: 128

                property real preX: 0
                property real preY: 0
                property real distance: 0
                property bool dragging: false
                property bool pressed: false

                Rectangle {
                    id: shadowRect
                    anchors.centerIn: parent
                    anchors.verticalCenterOffset: 4
                    width: 112
                    height: 120
                    radius: 32
                    color: "#44FFFFFF"
                    visible: false
                }

                Rectangle {
                    id: stateRect
                    width: 64
                    height: 6
                    radius: 3
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 2
                    anchors.horizontalCenter: parent.horizontalCenter
                    color: modelData.pid === pluginInterface.activatedIcon ? "#DD87CEEB" : "#44FFFFFF"
                    visible: modelData.show
                }

                Image {
                    id: appIconImage
                    width: 96
                    height: 96
                    anchors.centerIn: parent
                    fillMode: Image.PreserveAspectCrop
                    source: "file:///" + modelData.iconPath
                }

                Image {
                    id: appIconDragImage
                    width: 96
                    height: 96
                    fillMode: Image.PreserveAspectCrop
                    source: "file:///" + modelData.iconPath
                    visible: false
                }

                MouseArea {
                    anchors.centerIn: appIconImage
                    width: appIconImage.width
                    height: appIconImage.height
                    hoverEnabled: true

                    onPressed: {
                        shadowRect.visible = true
                        parent.preX = mouseX
                        parent.preY = mouseY
                        parent.pressed = true
                    }

                    onReleased: {
                        shadowRect.visible = false
                        parent.pressed = false
                        parent.dragging = false
                        appIconImage.visible = true
                        appIconDragImage.visible = false

                        if(parent.distance > 128*128) {
                            pluginInterface.close(modelData.pid)
                        }
                    }

                    onClicked: {
                        if(parent.distance < 32*32) {
                            pluginInterface.show(modelData.pid)
                        }
                    }

                    onPositionChanged: {
                        if(parent.pressed === true) {
                            parent.distance = (parent.preX - mouseX) * (parent.preX - mouseX) + (parent.preY - mouseY) * (parent.preY - mouseY)
                            if(parent.distance > 32*32 && parent.dragging === false) {
                                parent.dragging = true
                                appIconImage.visible = false
                                appIconDragImage.visible = true
                            }

                            if(dragging) {
                                appIconDragImage.x = mouseX - parent.preX + appIconImage.x
                                appIconDragImage.y = mouseY - parent.preY + appIconImage.y
                            }
                        }
                    }
                }
            }
        }
    }
}
