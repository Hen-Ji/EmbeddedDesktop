import QtQuick
import CustomComponents

CustomWindow {
    required property Main pluginInterface

    windowWidth: 720
    windowHeight: 480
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

    component MyButton: Rectangle {
        width: 128
        height: 48
        radius: 24
        color: bgColor

        property string bgColor: "#FFFFFF"
        property string bgPressedColor: "#EEEEEE"
        property alias text: btnText.text
        property alias textFont: btnText.font
        property alias textColor: btnText.color
        signal clicked()

        Text {
            id: btnText
            anchors.centerIn: parent
            text: ""
            font.pixelSize: 24
            color: "#000000"
        }

        MouseArea {
            anchors.fill: parent
            onPressed: {
                parent.color = bgPressedColor
            }
            onReleased: {
                parent.color = bgColor
            }

            onClicked: {
                parent.clicked()
            }
        }
    }

    contentItem: Rectangle {
        id: root
        anchors.fill: parent
        color: "#DDDDDD"
        radius: 16

        Row {
            spacing: 24
            anchors.centerIn: parent

            MyButton {
                text: "info"
                onClicked: {
                    notification.addInfo("information message", 3000)
                }
            }
            MyButton {
                text: "warn"
                onClicked: {
                    notification.addWarning("warning message", 4000)
                }
            }
            MyButton {
                text: "error"
                onClicked: {
                    notification.addError("error message", 5000)
                }
            }
        }
    }

    CustomNotification {
        id: notification
        anchors.fill: parent
    }
}

