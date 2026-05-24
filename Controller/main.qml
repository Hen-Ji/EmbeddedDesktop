import QtQuick

Rectangle {
    id: root
    anchors.fill: parent ? parent : undefined
    color: "transparent"
    z: 1

    required property Main pluginInterface

    property real pre: 0
    property real distance: 0
    property bool dragging: false
    property bool pressed: false
    property bool isHome: false

    Rectangle {
        id: hintRect
        width: 48
        height: 48
        radius: isHome ? 20 : 24
        color: "#77000000"
        visible: parent.dragging

        Rectangle {
            width: 24
            height: 24
            radius: isHome ? 8 : 12
            anchors.centerIn: parent
            color: parent.parent.distance > 64 ? "#AAFFAA" : "#777777"
        }
    }

    MouseArea {
        width: 32
        height: parent.height - 32

        onPressed: {
            parent.pressed = true
            parent.pre = mouseX
            parent.isHome = false
        }

        onReleased: {
            parent.pressed = false
            if(parent.distance > 64) {
                pluginInterface.back()
            }
            parent.distance = 0
            parent.dragging = false
        }

        onPositionChanged: {
            parent.distance = mouseX - parent.pre
            if(parent.distance < 0) parent.distance *= -1

            if(parent.distance > 16) {
                parent.dragging = true
            }

            if(parent.dragging === true) {
                hintRect.x = mouseX - 64 - parent.pre
                if(hintRect.x > 48) hintRect.x = 48
                hintRect.y = mouseY - 24
            }
        }
    }

    MouseArea {
        width: 32
        height: parent.height - 32
        anchors.right: parent.right

        onPressed: {
            parent.pressed = true
            parent.pre = mouseX
            parent.isHome = false
        }

        onReleased: {
            parent.pressed = false
            if(parent.distance > 64) {
                pluginInterface.back()
            }
            parent.distance = 0
            parent.dragging = false
        }

        onPositionChanged: {
            parent.distance = mouseX - parent.pre
            if(parent.distance < 0) parent.distance *= -1

            if(parent.distance > 16) {
                parent.dragging = true
            }

            if(parent.dragging === true) {
                hintRect.x = x + mouseX + 48 - parent.pre
                if(hintRect.x < x - 64) hintRect.x = x - 64
                hintRect.y = mouseY - 24
            }
        }
    }

    MouseArea {
        width: parent.width
        height: 32
        anchors.bottom: parent.bottom

        onPressed: {
            parent.pressed = true
            parent.pre = mouseY
            parent.isHome = true
        }

        onReleased: {
            parent.pressed = false
            if(parent.distance > 64) {
                pluginInterface.home()
            }
            parent.distance = 0
            parent.dragging = false
        }

        onPositionChanged: {
            parent.distance = mouseY - parent.pre
            if(parent.distance < 0) parent.distance *= -1

            if(parent.distance > 16) {
                parent.dragging = true
            }

            if(parent.dragging === true) {
                hintRect.x = mouseX - 24
                hintRect.y = y + mouseY + 48 - parent.pre
                if(hintRect.y < y - 64) hintRect.y = y - 64
            }
        }
    }
}
