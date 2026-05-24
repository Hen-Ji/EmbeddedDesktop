import QtQuick
import CustomComponents

CustomWindow {
    required property Main pluginInterface

    windowWidth: 480
    windowHeight: 360
    visible: false

    onPressed: {
        pluginInterface.activate()
    }

    onCloseEvent: {
        pluginInterface.unload()
    }

    onHideEvent: {
        pluginInterface.hide()
    }

    contentItem: Rectangle {
        id: root
        anchors.fill: parent
        color: "#DDDDDD"
        radius: 16

        Text {
            text: pluginInterface.name
            anchors.centerIn: parent
            font.pixelSize: 24
            color: "black"
        }
    }
}

