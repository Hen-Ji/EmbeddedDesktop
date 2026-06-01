import QtQuick

Rectangle {
    id: backgroundRect
    color: "#20000000"
    radius: 20

    // ---------- 原有枚举、状态定义 ----------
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

    // 按钮组件（未变）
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

    // 原有窗口属性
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

    // 全局拖拽区域（未变）
    MouseArea {
        anchors.fill: parent
        onPressed: dragCtrl.begin(mouseX, mouseY)
        onReleased: { }
        onClicked: { }
        onPositionChanged: dragCtrl.update(mouseX, mouseY, 0)
    }

    Item {
        id: backgroundItem
        width: windowState === windowStateEnum.fullscreen ? parent.width : parent.width - 16
        height: windowState === windowStateEnum.fullscreen ? parent.height : parent.height - 16
        x: windowState === windowStateEnum.fullscreen ? 0 : 8
        y: windowState === windowStateEnum.fullscreen ? 0 : 8

        // ---------- 新顶部栏（替代原右侧栏） ----------
        Rectangle {
            id: topBarRect
            width: parent.width
            height: 96
            color: "#FFFFFF"
            radius: 16
            visible: windowState !== windowStateEnum.fullscreen   // 全屏时隐藏

            // 按钮横向排列，靠右对齐
            Row {
                id: buttonRow
                spacing: 8
                anchors {
                    right: parent.right
                    rightMargin: 16
                    verticalCenter: parent.verticalCenter
                }
                
                // 隐藏（最小化）按钮
                ActionButton {
                    id: hideBtn
                    icon: Qt.resolvedUrl("../images/hide.png")
                    onPressed: (mx, my) => dragCtrl.begin(mx, my)
                    onReleased: { }
                    onPositionChanged: (mx, my) => dragCtrl.update(mx, my, 16)
                    onClicked: {
                        if(!dragCtrl.active)
                            backgroundRect.hideEvent()
                    }
                }

                // 最大化/还原按钮（长按弹出状态选择栏）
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
                        if(showBarRect.visible) {
                            showBarRect.visible = false
                            windowState = selected
                            backgroundRect.winstateChanged(windowState)
                        }
                    }
                    onPositionChanged: (mx, my) => {
                        let dx = mx - dragCtrl.startX, dy = my - dragCtrl.startY
                        // 拖动超过阈值则激活窗口拖拽，取消弹出栏
                        if(!dragCtrl.active && dx*dx + dy*dy > 16*16) {
                            dragCtrl.active = true
                            showBtn.color = "#00000000"
                            showTimer.running = false
                            if(showBarRect.visible)
                                showBarRect.visible = false
                        }
                        // 正常拖拽窗口
                        if(dragCtrl.active && showBarRect.visible === false && isNormalState) {
                            windowX += mx - dragCtrl.startX
                            windowY += my - dragCtrl.startY
                            backgroundRect.moved(windowX, windowY)
                        }
                        // 弹出栏可见时，根据鼠标位置更新选中的状态
                        else if(showBarRect.visible) {
                            // 将鼠标坐标转换到 showBarRect 的局部坐标系
                            let point = backgroundItem.mapFromItem(showBtn, mx, my)
                            let local = showBarRect.mapFromItem(backgroundItem, point.x, point.y)
                            let ax = local.x, ay = local.y
                            if(ax < 0 || ax > showBarRect.width || ay < 0 || ay > showBarRect.height)
                                selected = -1
                            else if(ay < 80) selected = 0
                            else if(ay < 160) selected = 1
                            else if(ay < 240) selected = 2
                            else selected = 3
                        }
                    }
                    onClicked: {
                        if(!dragCtrl.active && selected === -2) {
                            if(isNormalState) windowState = 2
                            else windowState = 0
                            backgroundRect.winstateChanged(windowState)
                        }
                    }

                    Timer {
                        id: showTimer
                        interval: 500
                        repeat: false
                        onTriggered: {
                            // 根据当前状态，设置弹出栏的初始选中项
                            if(windowState === 0)      showBarRect.startOffset = 80
                            else if(windowState === 1) showBarRect.startOffset = 0
                            else if(windowState === 2) showBarRect.startOffset = -80
                            else if(windowState === 3) showBarRect.startOffset = -160
                            selected = windowState
                            // 计算弹出栏位置：显示在 showBtn 下方，水平居中
                            let btnGlobal = showBtn.mapToItem(backgroundItem, 0, 0)
                            showBarRect.x = btnGlobal.x + (showBtn.width - showBarRect.width) / 2
                            showBarRect.y = btnGlobal.y + showBtn.height
                            showBarRect.visible = true
                        }
                    }
                }

                // 关闭按钮
                ActionButton {
                    id: closeBtn
                    icon: Qt.resolvedUrl("../images/close.png")
                    onPressed: (mx, my) => dragCtrl.begin(mx, my)
                    onReleased: { }
                    onPositionChanged: (mx, my) => dragCtrl.update(mx, my, 16)
                    onClicked: {
                        if(!dragCtrl.active)
                            backgroundRect.closeEvent()
                    }
                }
            }
        }

        // 内容区域（移除右侧栏占用宽度，改为占满顶部栏以下空间）
        Item {
            id: container
            objectName: "container"
            width: parent.width
            height: parent.height - (windowState === windowStateEnum.fullscreen ? 0 : topBarRect.height)
            y: (windowState === windowStateEnum.fullscreen ? 0 : topBarRect.height)
            clip: true
        }

        // 状态选择弹出栏（改为悬浮出现在 showBtn 下方）
        Rectangle {
            id: showBarRect
            width: 192
            height: 352
            color: "#FFFFFF"
            radius: 24
            border.color: "#20000000"
            border.width: 8
            visible: false
            z: 10   // 确保显示在最上层

            property int startOffset: 0   // 用于动画初始偏移（保留原逻辑，实际未使用动画）

            Column {
                width: 160
                height: parent.height - 16
                x: 16
                y: 16
                spacing: 0

                Rectangle {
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

    // ---------- 窗口大小调整功能（未变） ----------
    property bool resizing: false
    Timer {
        id: resizeTimer
        interval: 500
        repeat: false
        onTriggered: resizing = true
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
            if(!resizing) {
                let dx = mouseX - dragCtrl.startX, dy = mouseY - dragCtrl.startY
                if(!dragCtrl.active && dx*dx + dy*dy > 16*16) {
                    dragCtrl.active = true
                    resizeTimer.running = false
                }
            } else {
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

    // 顶层事件透传（未变）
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