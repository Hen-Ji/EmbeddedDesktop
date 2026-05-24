import QtQuick

Item {
    id: root
    width: 512
    height: 384
    anchors.centerIn: parent ? parent : undefined

    required property PluginLoader loaderInterface

    Connections {
        target: loaderInterface
        function onCloseStateChanged() {
            if(loaderInterface.closeState) {
                closeAnimation.start()
            }
            else {
            }
        }
    }

    PropertyAnimation {
        id: closeAnimation
        target: root
        properties: "opacity"
        from: 1
        to: 0
        duration: 300
        onStopped: root.visible = false
    }

    Image {
        id: img
        width: 256
        height: 256
        anchors.horizontalCenter: parent.horizontalCenter
        smooth: true
        fillMode: Image.PreserveAspectCrop
        source: "qrc:/images/icon.png"
    }

    Rectangle {
        id: progressRect
        width: 512
        height: 16
        radius: 8
        anchors.horizontalCenter: parent ? parent.horizontalCenter : undefined
        anchors.bottom: parent ? parent.bottom : undefined
        color: "#55DDDDDD"
        border.width: 1
        border.color: "#99FFFFFF"
        visible: true

        Rectangle {
            color: "#FFFFFF"
            x: 4
            y: 4
            radius: 4
            height: 8
            width: loaderInterface ? (parent.width - 8) * loaderInterface.progress : 0
        }
    }

    Text {
        anchors.top: detailText.top
        anchors.left: detailText.left
        anchors.topMargin: 1
        anchors.leftMargin: 1
        text: detailText.text
        font.pixelSize: 14
        color: "#99000000"
    }

    Text {
        id: detailText
        anchors.left: progressRect.left
        anchors.bottom: progressRect.top
        anchors.bottomMargin: 4
        text: loaderInterface ? loaderInterface.detailText : ""
        font.pixelSize: 14
        color: "white"
    }
}
