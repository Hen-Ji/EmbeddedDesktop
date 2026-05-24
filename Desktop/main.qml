import QtQuick

Rectangle {
    id: root
    anchors.fill: parent ? parent : undefined
    color: "#777777"
    visible: true
    required property Main pluginInterface

    Image {
        id: bgImage
        anchors.fill: parent
        smooth: true
        fillMode: Image.PreserveAspectCrop
        source: pluginInterface.bgPath === "" ? "" : ("file:///" + pluginInterface.bgPath)
    }

    Flow {
        x: 12
        y: 32
        height: parent.height - 180
        flow: Flow.TopToBottom
        spacing: 0
        Repeater {
            model: pluginInterface.appList

            delegate: Item {
                width: 168
                height: 180

                Rectangle {
                    id: shadowRect
                    width: parent.width - 16
                    height: parent.height - 8
                    anchors.top: parent.top
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.topMargin: -8
                    color: "#22FFFFFF"
                    visible: false
                    radius: 16
                }

                Image {
                    id: appIconImage
                    width: 96
                    height: 96
                    anchors.top: parent.top
                    anchors.horizontalCenter: parent.horizontalCenter
                    fillMode: Image.PreserveAspectCrop
                    source: "file:///" + modelData[0]
                }

                Text {
                    anchors.verticalCenter: appNameText.verticalCenter
                    anchors.horizontalCenter: appNameText.horizontalCenter
                    anchors.verticalCenterOffset: 1
                    anchors.horizontalCenterOffset: 1
                    text: modelData[1]
                    font.pixelSize: 24
                    color: "#99000000"
                    width: shadowRect.width
                    wrapMode: Text.WordWrap
                    horizontalAlignment: Text.AlignHCenter
                }

                Text {
                    id: appNameText
                    anchors.top: appIconImage.bottom
                    anchors.topMargin: 8
                    anchors.horizontalCenter: parent.horizontalCenter
                    text: modelData[1]
                    font.pixelSize: 24
                    color: "white"
                    width: shadowRect.width
                    wrapMode: Text.WordWrap
                    horizontalAlignment: Text.AlignHCenter
                }

                MouseArea {
                    anchors.fill: appIconImage
                    hoverEnabled: true

                    onPressed: {
                        shadowRect.visible = true
                    }

                    onReleased: {
                        shadowRect.visible = false
                    }

                    onClicked: {
                        pluginInterface.open(modelData[2])
                    }
                }
            }
        }
    }
}

