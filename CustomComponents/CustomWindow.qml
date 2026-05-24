import QtQuick

Rectangle {
    id: backgroundRect
    color: "#20000000"
    radius: 20

    QtObject {
        id: windowStateEnum
        readonly property int normal: 0
        readonly property int simple: 1
        readonly property int maximized: 2
        readonly property int simpleMax: 3
        readonly property int fullscreen: 4
    }

    QtObject {
        id: dragCtrl
        property real startX: 0
        property real startY: 0
        property bool active: false

        function begin(mx, my) {
            startX = mx
            startY = my
            active = false
        }

        function update(mx, my, th) {
            if(isNormalState) {
                let dx = mx - startX
                let dy = my - startY

                if (!active && dx*dx + dy*dy > th*th) {
                    active = true
                }
                if(active) {
                    windowX += mx - startX
                    windowY += my - startY
                    backgroundRect.moved(windowX, windowY)
                }
            }
            return active
        }

        function stop() {
            active = false
        }
    }

    component ActionButton: Rectangle {
        width: 80
        height: 80
        color: "#00000000"
        radius: 16

        property alias icon: iconImage.source
        signal pressed(real mx, real my)
        signal released(real mx, real my)
        signal positionChanged(real mx, real my)
        signal clicked(real mx, real my)

        Image {
            id: iconImage
            anchors.fill: parent
            fillMode: Image.PreserveAspectCrop
        }

        MouseArea {
            anchors.fill: parent
            onPressed: {
                parent.color = "#10000000"
                parent.pressed(mouseX, mouseY)
            }
            onReleased: {
                parent.color = "#00000000"
                parent.released(mouseX, mouseY)
            }
            onPositionChanged: {
                parent.positionChanged(mouseX, mouseY)
            }
            onClicked: {
                parent.clicked(mouseX, mouseY)
            }
        }
    }

    property int windowX: 0
    property int windowY: 0
    property int windowWidth: 480
    property int windowHeight: 360
    property int windowState: windowStateEnum.normal
    readonly property alias windowStateNormal: windowStateEnum.normal
    readonly property alias windowStateSimple: windowStateEnum.simple
    readonly property alias windowStateMaximized: windowStateEnum.maximized
    readonly property alias windowStateSimpleMax: windowStateEnum.simpleMax
    readonly property alias windowStateFullscreen: windowStateEnum.fullscreen
    property bool windowShow: true
    default property alias contentItem: container.data
    signal pressed(real mx, real my)
    signal released(real mx, real my)
    signal clicked(real mx, real mt)
    signal closeEvent()
    signal hideEvent()
    signal winstateChanged(int state)
    signal moved(real x, real y)
    signal resized(real w, real h)

    property int selected: -1  // -1: none; -2: 没有打开选择栏
    readonly property bool isNormalState: (windowState === windowStateEnum.normal || windowState === windowStateEnum.simple)

    x: isNormalState ? windowX : 0
    y: isNormalState ? windowY : 0
    width: isNormalState ? windowWidth : (parent ? parent.width : windowWidth)
    height: isNormalState ? windowHeight : (parent ? parent.height : windowHeight)
    visible: windowShow

    MouseArea {
        anchors.fill: parent

        onPressed: {
            dragCtrl.begin(mouseX, mouseY)
        }
        onReleased: {

        }
        onClicked: {

        }
        onPositionChanged: {
            dragCtrl.update(mouseX, mouseY, 0)
        }
    }

    Item {
        id: backgroundItem
        width: windowState === windowStateEnum.fullscreen ? parent.width : parent.width - 16
        height: windowState === windowStateEnum.fullscreen ? parent.height : parent.height - 16
        x: windowState === windowStateEnum.fullscreen ? 0 : 8
        y: windowState === windowStateEnum.fullscreen ? 0 : 8

        Rectangle {
            id: sidebarRect
            width: 96
            height: parent.height
            anchors.right: parent.right
            radius: 16
            color: "#FFFFFF"
            visible: windowState === windowStateEnum.fullscreen ? false : true

            Column {
                width: 80
                height: parent.height - 16
                x: 8
                y: 16
                spacing: 0
                clip: true

                ActionButton {
                    id: closeBtn
                    icon: Qt.resolvedUrl("../images/close.png")
                    onPressed: (mx, my) => {
                        dragCtrl.begin(mx, my)
                    }
                    onReleased: {
                        //dragCtrl.stop()
                    }
                    onPositionChanged: (mx, my) => {
                        dragCtrl.update(mx, my, 16)
                        if(dragCtrl.active && closeBtn.color !== "#00000000") {
                            closeBtn.color = "#00000000"
                        }
                    }
                    onClicked: {
                        if(dragCtrl.active === false) {
                            backgroundRect.closeEvent()
                        }
                    }
                }

                ActionButton {
                    id: showBtn
                    icon: isNormalState ? Qt.resolvedUrl("../images/maximum.png") : Qt.resolvedUrl("../images/normal.png")
                    onPressed: (mx, my) => {
                        dragCtrl.begin(mx, my)
                        selected = -2
                        showTimer.running = true
                    }
                    onReleased: {
                        showTimer.running = false

                        if(showBarRect.visible === true) {
                            showBarRect.visible = false
                            windowState = selected
                            backgroundRect.winstateChanged(windowState)
                        }
                    }
                    onPositionChanged: (mx, my) => {
                        var dx = mx - dragCtrl.startX, dy = my - dragCtrl.startY
                        if(dragCtrl.active === false && dx*dx + dy*dy > 16*16) {
                            dragCtrl.active = true
                            showBtn.color = "#00000000"
                            showTimer.running = false
                        }

                        if(dragCtrl.active === true && showBarRect.visible === false && isNormalState) {
                            windowX += mx - dragCtrl.startX
                            windowY += my - dragCtrl.startY
                            backgroundRect.moved(windowX, windowY)
                        }

                        else if(showBarRect.visible === true) {
                            var ax = mx + 8 + sidebarRect.x - showBarRect.x - 16
                            var ay = my + showBtn.y + 16 + sidebarRect.y - showBarRect.y - 16

                            if(ax < 0 || ax > 160 || ay < 0 || ay > 320) selected = -1
                            else if(ay < 80) selected = 0
                            else if(ay < 160) selected = 1
                            else if(ay < 240) selected = 2
                            else selected = 3
                        }
                    }
                    onClicked: {
                        if(dragCtrl.active === false && selected === -2) {
                            if(isNormalState) windowState = 2
                            else windowState = 0
                            backgroundRect.winstateChanged(windowState)
                        }
                    }

                    Timer {
                        id: showTimer
                        interval: 500
                        running: false
                        repeat: false
                        onTriggered: {
                            if(windowState === 0) {
                                showBarRect.y = 80
                            }
                            else if(windowState === 1) {
                                showBarRect.y = 0
                            }
                            else if(windowState === 2) {
                                showBarRect.y = -80
                            }
                            else if(windowState === 3) {
                                showBarRect.y = -160
                            }

                            selected = windowState
                            showBarRect.visible = true
                        }
                    }
                }

                ActionButton {
                    id: hideBtn
                    icon: Qt.resolvedUrl("../images/hide.png")
                    onPressed: (mx, my) => {
                        dragCtrl.begin(mx, my)
                    }
                    onReleased: {
                        //dragCtrl.stop()
                    }
                    onPositionChanged: (mx, my) => {
                        dragCtrl.update(mx, my, 16)
                        if(dragCtrl.active && hideBtn.color !== "#00000000") {
                            hideBtn.color = "#00000000"
                        }
                    }
                    onClicked: {
                        if(dragCtrl.active === false) {
                            backgroundRect.hideEvent()
                        }
                    }
                }
            }
        }

        Item {
            id: container
            objectName: "container"
            width: windowState === windowStateEnum.fullscreen ? parent.width : parent.width - sidebarRect.width
            height: parent.height
            clip: true
        }

        Rectangle {
            id: showBarRect
            width: 192
            height: 352
            color: "#FFFFFF"
            radius: 24
            border.color: "#20000000"
            border.width: 8
            anchors.right: parent.right
            anchors.rightMargin: -8

            visible: false

            Column {
                width: 160
                height: parent.height - 16
                x: 16
                y: 16
                spacing: 0

                Rectangle {
                    id: showNormalRect
                    width: 160
                    height: 80
                    color: selected === 0 ? "#10000000" : "#00000000"
                    radius: 16

                    Image {
                        width: 80
                        height: 80
                        fillMode: Image.PreserveAspectCrop
                        source: Qt.resolvedUrl("../images/normal.png")
                    }
                }

                Rectangle {
                    id: showSimpleRect
                    width: 160
                    height: 80
                    color: selected === 1 ? "#10000000" : "#00000000"
                    radius: 16

                    Image {
                        width: 80
                        height: 80
                        fillMode: Image.PreserveAspectCrop
                        source: Qt.resolvedUrl("../images/simple.png")
                    }
                }

                Rectangle {
                    id: showMaximumRect
                    width: 160
                    height: 80
                    color: selected === 2 ? "#10000000" : "#00000000"
                    radius: 16

                    Image {
                        width: 80
                        height: 80
                        fillMode: Image.PreserveAspectCrop
                        source: Qt.resolvedUrl("../images/maximum.png")
                    }
                }

                Rectangle {
                    id: showFullRect
                    width: 160
                    height: 80
                    color: selected === 3 ? "#10000000" : "#00000000"
                    radius: 16

                    Image {
                        width: 80
                        height: 80
                        fillMode: Image.PreserveAspectCrop
                        source: Qt.resolvedUrl("../images/full.png")
                    }
                }
            }
        }
    }

    property bool resizing: false

    Timer {
        id: resizeTimer
        interval: 500
        running: false
        repeat: false
        onTriggered: {
            resizing = true
        }
    }

    Rectangle {
        id: resizeMaskRect
        anchors.fill: parent
        color: "#40000000"
        radius: 20
        visible: resizing
    }

    MouseArea {
        width: 64
        height: 64
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        enabled: (windowState === 0 || windowState === 1)

        onPressed: {
            resizeTimer.running = true
            dragCtrl.begin(mouseX, mouseY)
        }

        onReleased: {
            resizeTimer.running = false
            resizing = false
            dragCtrl.stop()
        }

        onPositionChanged: {
            if(resizing === false) {
                var dx = mouseX - dragCtrl.startX, dy = mouseY - dragCtrl.startY
                if(dragCtrl.active === false && dx*dx + dy*dy > 16*16) {
                    dragCtrl.active = true
                    resizeTimer.running = false
                }
            }
            else {
                windowWidth += mouseX - dragCtrl.startX
                windowHeight += mouseY - dragCtrl.startY
                backgroundRect.resized(windowWidth, windowHeight)
            }

            if(dragCtrl.active) {
                windowX += mouseX - dragCtrl.startX
                windowY += mouseY - dragCtrl.startY
                backgroundRect.moved(windowX, windowY)
            }
        }
    }

    MouseArea {
        anchors.fill: parent
        propagateComposedEvents: true

        onPressed: (mouse) => {
            mouse.accepted = false
            parent.pressed(mouseX, mouseY)
        }
        onReleased: (mouse) => {
            mouse.accepted = false
            parent.released(mouseX, mouseY)
        }
        onClicked: (mouse) => {
            mouse.accepted = false
            parent.clicked(mouseX, mouseY)
        }
    }
}
