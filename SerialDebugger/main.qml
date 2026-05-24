import QtQuick
import CustomComponents
import QtQuick.Layouts
import QtQuick.Controls.Basic

CustomWindow {
    required property Main pluginInterface
    property string serialReceiveBuffer: ""
    property string serialParseBuffer: ""

    Connections {
        target: pluginInterface
        function onEmitSerialReceiveBuffer() { //使用增量更新
            serialReceiveBuffer += pluginInterface.serialReceiveBuffer
            if(serialReceiveBuffer.length > 10000) serialReceiveBuffer = serialReceiveBuffer.slice(-8000) //文本过长则删除一部分
        }
        function onEmitSerialParseBuffer() {
            serialParseBuffer += pluginInterface.serialParseBuffer
            if(serialParseBuffer.length > 10000) serialParseBuffer = serialParseBuffer.slice(-8000) //文本过长则删除一部分
        }
    }

    windowWidth: 1000
    windowHeight: 600
    windowState: windowStateMaximized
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

    component MyComboBox: ComboBox {
        id: control
        delegate: ItemDelegate {
            id: delegate

            required property var model
            required property int index

            width: control.width
            height: 48
            contentItem: Text {
                text: parent.model[control.textRole]
                color: "#000000"
                font.pixelSize: 20
                elide: Text.ElideRight
                verticalAlignment: Text.AlignVCenter
                font.bold: control.currentIndex === index
                height: 24
            }
        }

        contentItem: Text {
            leftPadding: 8
            rightPadding: control.indicator.width + control.spacing

            text: control.displayText
            color: "#000000"
            font.pixelSize: 20
            verticalAlignment: Text.AlignVCenter
            elide: Text.ElideRight
        }

        background: Rectangle {
            anchors.fill: parent
            color: "white"
            radius: 8
        }

        popup: Popup {
            y: control.height - 1
            width: control.width
            height: Math.min(contentItem.implicitHeight, windowHeight - topMargin - bottomMargin)
            padding: 1

            contentItem: ListView {
                clip: true
                implicitHeight: contentHeight
                model: control.popup.visible ? control.delegateModel : null
                currentIndex: control.highlightedIndex

                ScrollIndicator.vertical: ScrollIndicator { }
            }

            background: Rectangle {
                border.color: "#BBBBBB"
                border.width: 2
                radius: 4
            }
        }
    }

    component MyButton: Rectangle {
        width: 128
        height: 48
        radius: 24
        color: bgColor

        property string bgColor: "#FFFFFF"
        property string bgMaskColor: "#10000000"
        property alias text: btnText.text
        property alias textFont: btnText.font
        property alias textColor: btnText.color
        signal clicked()

        Rectangle {
            id: btnMask
            anchors.fill: parent
            radius: parent.radius
            color: bgMaskColor
            visible: false
        }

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
                btnMask.visible = true
            }
            onReleased: {
                btnMask.visible = false
            }
            onClicked: {
                parent.clicked()
            }
        }
    }

    component MyRadioButton: RadioButton {
        text: "RadioButton"
        checked: false

        indicator: Rectangle {
            implicitWidth: 48
            implicitHeight: 48
            x: parent.leftPadding
            y: parent.height / 2 - height / 2
            radius: 24
            color: parent.down ? "#EEEEEE" : "#FFFFFF"

            Rectangle {
                width: 24
                height: 24
                x: 12
                y: 12
                radius: 12
                color: parent.parent.down ? "#357abd" : "#4a90e2"
                visible: parent.parent.checked
            }
        }

        contentItem: Text {
            text: parent.text
            font.pixelSize: 20
            opacity: enabled ? 1.0 : 0.3
            color: "#000000"
            verticalAlignment: Text.AlignVCenter
            leftPadding: parent.indicator.width + parent.spacing
        }
    }

    component MyTextArea: Flickable {
        contentWidth: availableWidth ? availableWidth : undefined //只垂直滚动
        contentHeight: myText.paintedHeight + 64
        clip: true
        property alias readOnly: myText.readOnly
        property alias placeholderText: myText.placeholderText
        property alias placeholderTextColor: myText.placeholderTextColor
        property alias text: myText.text
        property alias font: myText.font
        property alias textColor: myText.color

        TextArea {
            id: myText
            width: parent.width
            wrapMode: TextEdit.Wrap
            background: Rectangle {
                visible: false
            }
        }

        ScrollBar.vertical: ScrollBar {
            active: true
        }

        onContentHeightChanged: {
           if (contentHeight > height) { //默认滚动到底部
               contentY = contentHeight - height - 32
           }
       }
    }


    contentItem: Rectangle {
        id: root
        anchors.fill: parent
        color: "#DDDDDD"
        radius: 16

        TabBar {
            id: bar
            width: parent.width - 128
            height: 64
            x: 64
            y: 32
            background: Rectangle {
                anchors.fill: parent
                color: "#FFFFFF"
                radius: 24
            }
            currentIndex: 2

            property list<string> titleList: ["主页", "调试", "设置"]

            Repeater {
                model: 3

                delegate: TabButton {
                    height: parent.height
                    anchors.verticalCenter: parent.verticalCenter
                    contentItem: Text {
                        text: bar.titleList[index]
                        height: parent.height
                        font.pixelSize: 24
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    background: Rectangle {
                        anchors.fill: parent
                        color: parent.down ? "#EEEEEE" : "#FFFFFF"
                        radius: 24

                        Rectangle {
                            width: parent.width - 2 * parent.radius
                            height: 4
                            radius: 2
                            color: "#40000000"
                            anchors.bottom: parent.bottom
                            anchors.bottomMargin: 4
                            anchors.horizontalCenter: parent.horizontalCenter
                            visible: bar.currentIndex === index
                        }
                    }
                }
            }
        }

        StackLayout {
            width: parent.width - 128
            height: parent.height -128 - 16
            x: 64
            y: 96 + 16
            currentIndex: bar.currentIndex
            Item {
                id: homeTab
                Layout.fillHeight: true
                Layout.fillWidth: true
                Row {
                    anchors.fill: parent
                    id: contentRow
                    spacing: 32

                    Column {
                        width: parent.width * 0.55
                        height: parent.height
                        spacing: 16

                        Rectangle {
                            width: parent.width
                            height: 48
                            color:"#000000"
                            radius: 24

                            Text {
                                id: keyboardText
                                font.pixelSize: 24
                                height: parent.height
                                x: 16
                                verticalAlignment: Text.AlignVCenter
                                color: "#FFFFFF"
                            }
                        }

                        GridLayout {
                            id: keyboardGrid
                            width: parent.width
                            height: parent.height - 64
                            columns: 4
                            columnSpacing : 16
                            rowSpacing : 16
                            uniformCellWidths: true
                            uniformCellHeights: true

                            Repeater {
                                model: ["7", "8", "9", "Back",
                                        "4", "5", "6", "AC",
                                        "1", "2", "3", ":",
                                        "Space", "0", ".", "Enter"]

                                delegate: MyButton {
                                    id: keyboardBtnText
                                    Layout.fillHeight: true
                                    Layout.fillWidth: true
                                    radius: 24
                                    bgColor: (modelData === "Enter" || modelData === "AC" || modelData === "Back") ? "#4a90e2" : "#FFFFFF"
                                    textColor: (modelData === "Enter" || modelData === "AC" || modelData === "Back") ? "#FFFFFF" :"#000000"
                                    text: modelData
                                    textFont.pixelSize: 24

                                    onClicked: {
                                        if(keyboardBtnText.text === "Space") keyboardText.text += ' '
                                        else if(keyboardBtnText.text === "Back") {
                                            if(keyboardText.text.length > 0) keyboardText.text = keyboardText.text.slice(0, -1)
                                        }
                                        else if(keyboardBtnText.text === "AC") keyboardText.text = ""
                                        else if(keyboardBtnText.text === "Enter") {
                                            if(keyboardText.text === "") {
                                                notification.addError("文本不能为空", 2000)
                                            }
                                            else if(pluginInterface.serialCommandString(keyboardText.text)) {
                                                keyboardText.text = ""
                                            }
                                            else {
                                                notification.addError("发送失败", 2000)
                                            }
                                        }
                                        else keyboardText.text += keyboardBtnText.text
                                    }
                                }
                            }
                        }
                    }

                    ColumnLayout {
                        id: ledColumn
                        height: parent.height

                        Repeater {
                            model: pluginInterface.ledColorList

                            delegate: Rectangle {
                                Layout.preferredWidth: 48
                                Layout.preferredHeight: 48
                                radius: 24
                                color: modelData
                            }
                        }
                    }

                    ColumnLayout {
                        width: contentRow.width - keyboardGrid.width - ledColumn.width - contentRow.spacing*2
                        height: parent.height

                        Rectangle {
                            Layout.fillHeight: true
                            Layout.fillWidth: true
                            Layout.bottomMargin: 24

                            radius: 24
                            color: "#000000"

                            MyTextArea {
                               anchors.fill: parent
                               anchors.margins: 16
                               placeholderText: "等待接收数据...\n"
                               text: serialParseBuffer
                               placeholderTextColor: "#77FFFFFF"
                               textColor: "#FFFFFF"
                               font.pixelSize: 20
                               readOnly: true
                            }

                            MyButton {
                                anchors.right: parent.right
                                anchors.bottom: parent.bottom
                                width: 150
                                anchors.margins: 8
                                anchors.rightMargin: 16
                                radius: 16
                                text: pluginInterface.useParse ? "已开启接收" : "未开启接收"
                                textFont.pixelSize: 20
                                textColor: "#FFFFFF"
                                bgColor: pluginInterface.useParse ? "#289028" : "#4A90E2"
                                onClicked: {
                                    if(pluginInterface.useParse) pluginInterface.useParse = false
                                    else pluginInterface.useParse = true
                                }
                            }
                        }

                        Rectangle {
                            property real val: Math.min(256, parent.height * 0.45)

                            Layout.preferredWidth: val
                            Layout.preferredHeight: val
                            Layout.alignment: Qt.AlignHCenter

                            radius: val/2
                            color: root.color
                            border.color: "#EEEEEE"
                            border.width: 8

                            Rectangle {
                                id: joystick
                                width: parent.val * 0.5
                                height: parent.val * 0.5
                                x: (parent.width - width) / 2
                                y: (parent.height - height) / 2
                                radius: parent.val * 0.25
                                color: "#FFFFFF"
                            }

                            MouseArea {
                                id: joystickMouseArea
                                anchors.fill: parent
                                property real preX: 0
                                property real preY: 0
                                property real realX: 0
                                property real realY: 0
                                property real r: parent.val / 2
                                property bool state: false
                                onPressed: {
                                    preX = mouseX
                                    preY = mouseY
                                    realX = 0
                                    realY = 0
                                    joystickTimer.start()
                                }

                                onReleased: {
                                    joystick.x = Qt.binding(function(){return (parent.width - joystick.width) / 2})
                                    joystick.y = Qt.binding(function(){return (parent.height - joystick.height) / 2})
                                    joystickTimer.stop()
                                    pluginInterface.serialCommandPoint(realX, realY)
                                }

                                onPositionChanged: {
                                    var rx = mouseX - parent.width/2
                                    var ry = mouseY - parent.height/2
                                    var len = Math.sqrt(rx*rx+ry*ry)
                                    if(len > r) {
                                        rx /= len / r
                                        ry /= len / r
                                    }
                                    realX = rx / r
                                    realY = ry / r

                                    joystick.x = rx + joystick.width / 2
                                    joystick.y = ry + joystick.height / 2
                                }

                                Timer {
                                    id: joystickTimer
                                    repeat: true
                                    interval: 50
                                    onTriggered: {
                                        pluginInterface.serialCommandPoint(parent.realX, parent.realY)
                                    }
                                }
                            }
                        }
                    }
                }
            }


            Item {
                id: serialTab
                Layout.fillWidth: true
                Layout.fillHeight: true

                ColumnLayout {
                    anchors.fill: parent
                    spacing: 10

                    // 接收区域
                    Item {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        Layout.preferredHeight: parent.height * 0.65 - 16
                        Layout.alignment: Qt.AlignTop

                        Rectangle {
                            id: receiveArea
                            anchors.fill: parent
                            color: "white"
                            radius: 24
                            border.color: "#d0d0d0"
                            border.width: 1

                            MyTextArea {
                                anchors.fill: parent
                                anchors.margins: 8
                                placeholderText: "等待接收数据...\n"
                                text: serialReceiveBuffer
                                textColor: "#000000"
                                font.pixelSize: 20
                                readOnly: true
                            }

                            MyButton {
                                id: removeButton
                                implicitWidth: 128
                                implicitHeight: 48
                                x: parent.width - width - 16
                                y: parent.height - height - 8
                                text: "清除"
                                textColor: "#FFFFFF"
                                textFont.pixelSize: 20
                                bgColor: "#FF4500"
                                radius: 16
                                onClicked: {
                                    serialReceiveBuffer = ""
                                }
                            }

                            // 接收区格式切换按钮
                            MyButton {
                                id: formatButtonReceive
                                implicitWidth: 128
                                implicitHeight: 48
                                x: parent.width - width - sendButton.width - 32
                                y: parent.height - height - 8
                                text: "UTF-8"
                                textColor: "#FFFFFF"
                                textFont.pixelSize: 20
                                bgColor: "#4a90e2"
                                radius: 16
                                onClicked: {
                                    if(text === "UTF-8") {
                                        text = "HEX"
                                        pluginInterface.receiveHex = true
                                    } else {
                                        text = "UTF-8"
                                        pluginInterface.receiveHex = false
                                    }
                                }
                            }
                        }
                    }

                    // 发送区域
                    Item {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        Layout.preferredHeight: parent.height * 0.35
                        Layout.alignment: Qt.AlignBottom

                        Rectangle {
                            id: sendArea
                            anchors.fill: parent
                            color: "white"
                            radius: 24
                            border.color: "#d0d0d0"
                            border.width: 1

                            MyTextArea {
                                id: sendText
                                anchors.fill: parent
                                anchors.margins: 8
                                placeholderText: "请输入文本...\n"
                                textColor: "#000000"
                                font.pixelSize: 20
                            }

                            // 发送按钮
                            MyButton {
                                id: sendButton
                                implicitWidth: 128
                                implicitHeight: 48
                                x: parent.width - width - 16
                                y: parent.height - height - 8
                                text: "发送"
                                textColor: "#FFFFFF"
                                textFont.pixelSize: 20
                                bgColor: "#5cb85c"
                                radius: 16
                                onClicked: {
                                    if(sendText.text !== "") {
                                        if(pluginInterface.serialSend(sendText.text)) {
                                            sendText.text = ""
                                        }
                                        else {
                                            notification.addError("发送失败", 2000)
                                        }
                                    }
                                    else {
                                        notification.addError("文本不能为空", 2000)
                                    }
                                }
                            }

                            // 发送区格式切换按钮
                            MyButton {
                                id: formatButtonSend
                                implicitWidth: 128
                                implicitHeight: 48
                                x: parent.width - width - sendButton.width - 32
                                y: parent.height - height - 8
                                text: "UTF-8"
                                textColor: "#FFFFFF"
                                textFont.pixelSize: 20
                                bgColor: "#4a90e2"
                                radius: 16
                                onClicked: {
                                    if(text === "UTF-8") {
                                        text = "HEX"
                                        pluginInterface.sendHex = true
                                    } else {
                                        text = "UTF-8"
                                        pluginInterface.sendHex = false
                                    }
                                }
                            }
                        }
                    }
                }
            }


            Item {
                id: settingsTab
                Layout.fillHeight: true
                Layout.fillWidth: true

                ScrollView {
                    anchors.fill: parent
                    contentWidth: availableWidth-16 //只垂直滚动
                    anchors.rightMargin: -16
                    ScrollBar.vertical.policy: availableHeight < contentHeight ? ScrollBar.AlwaysOn : ScrollBar.AlwaysOff //提示用户是否可以滚动

                    Column {
                        width: parent.width
                        spacing: 16

                        // 设置表单
                        GridLayout {
                            columns: 2
                            columnSpacing: 20
                            rowSpacing: 15
                            width: parent.width

                            // 串口号
                            Text {
                                text: "串口号:"
                                font.pixelSize: 24
                                verticalAlignment: Text.AlignVCenter
                                color: "#000000"
                            }
                            RowLayout {
                                Layout.fillWidth: true
                                Layout.preferredHeight: 48

                                MyComboBox {
                                    id: portComboBox
                                    model: pluginInterface.serialList
                                    currentIndex: 0
                                    Layout.fillWidth: true
                                    Layout.preferredHeight: 48
                                    Layout.rightMargin: 16
                                }


                                MyButton {
                                    id: portButton
                                    Layout.preferredWidth: 160
                                    Layout.preferredHeight: 48
                                    text: "扫描可用串口"
                                    textColor: "#FFFFFF"
                                    textFont.pixelSize: 20
                                    bgColor: "#4a90e2"
                                    radius: 8
                                    onClicked: {
                                        if(pluginInterface.serialSearch()) {
                                            notification.addInfo("串口扫描完成", 2000)
                                        }
                                        else {
                                            notification.addError("无可用串口", 2000)
                                        }
                                    }
                                }
                            }

                            // 波特率
                            Text {
                                text: "波特率:"
                                font.pixelSize: 24
                                verticalAlignment: Text.AlignVCenter
                                color: "#000000"
                            }
                            MyComboBox {
                                id: baudRateComboBox
                                model: ["9600", "38400", "57600", "115200", "921600", "1000000", "1500000", "2000000"]
                                currentIndex: 3 // 默认115200
                                Layout.fillWidth: true
                                Layout.preferredHeight: 48
                            }

                            // 数据位
                            Text {
                                text: "数据位:"
                                font.pixelSize: 24
                                verticalAlignment: Text.AlignVCenter
                                color: "#000000"
                            }
                            MyComboBox {
                                id: dataBitsComboBox
                                model: ["5", "6", "7", "8"]
                                currentIndex: 3 // 默认8位
                                Layout.fillWidth: true
                                Layout.preferredHeight: 48
                            }

                            // 停止位
                            Text {
                                text: "停止位:"
                                font.pixelSize: 24
                                verticalAlignment: Text.AlignVCenter
                                color: "#000000"
                            }
                            MyComboBox {
                                id: stopBitsComboBox
                                model: ["1", "1.5", "2"]
                                currentIndex: 0 // 默认1位
                                Layout.fillWidth: true
                                Layout.preferredHeight: 48
                            }

                            // 校验位
                            Text {
                                text: "校验位:"
                                font.pixelSize: 24
                                verticalAlignment: Text.AlignVCenter
                                color: "#000000"
                            }
                            MyComboBox {
                                id: parityComboBox
                                model: ["无", "奇校验", "偶校验"]
                                currentIndex: 0 // 默认无校验
                                Layout.fillWidth: true
                                Layout.preferredHeight: 48
                            }

                            // 流控制
                            Text {
                                text: "流控制:"
                                font.pixelSize: 24
                                verticalAlignment: Text.AlignVCenter
                                color: "#000000"
                            }
                            MyComboBox {
                                id: flowControlComboBox
                                model: ["无", "硬件", "软件"]
                                currentIndex: 0 // 默认无流控制
                                Layout.fillWidth: true
                                Layout.preferredHeight: 48
                            }

                            // 读写方式
                            Text {
                                text: "读写:"
                                font.pixelSize: 24
                                verticalAlignment: Text.AlignVCenter
                                color: "#000000"
                            }

                            ButtonGroup {
                                buttons: rwRow.children
                            }

                            RowLayout {
                                Layout.fillWidth: true
                                Layout.preferredHeight: 48
                                spacing: 48
                                id: rwRow
                                MyRadioButton {
                                    id: readWriteButton
                                    Layout.fillWidth: true
                                    Layout.preferredHeight: 48
                                    checked: true
                                    text: "读写"
                                }
                                MyRadioButton {
                                    id: readOnlyButton
                                    Layout.fillWidth: true
                                    Layout.preferredHeight: 48
                                    text: "只读"
                                }
                                MyRadioButton {
                                    id: writeOnlyButton
                                    Layout.fillWidth: true
                                    Layout.preferredHeight: 48
                                    text: "只写"
                                }
                            }
                        }

                        RowLayout {
                            width: parent.width
                            spacing: 24

                            MyButton {
                                id: openButton
                                Layout.fillWidth: true
                                Layout.preferredHeight: 64
                                text: "开启串口"
                                textColor: "#FFFFFF"
                                textFont.pixelSize: 20
                                bgColor: "#4a90e2"
                                radius: 12
                                onClicked: {
                                    if(pluginInterface.serialList.length === 0 || portComboBox.currentIndex === -1) {
                                        notification.addError("没有选中串口", 2000)
                                        console.log("no serial available")
                                        return
                                    }

                                    var info = {
                                        "name": pluginInterface.serialList[portComboBox.currentIndex],
                                        "baudRate": Number(baudRateComboBox.currentText),
                                        "dataBits": dataBitsComboBox.currentIndex,
                                        "parity": parityComboBox.currentIndex,
                                        "stopBits": stopBitsComboBox.currentIndex,
                                        "flowControl": flowControlComboBox.currentIndex,
                                        "readWrite": readWriteButton.checked ? 0 : (readOnlyButton.checked ? 1 : (writeOnlyButton.checked ? 2 : 3))
                                    }

                                    if(!pluginInterface.serialOpen(info)) {
                                        notification.addError("串口打开失败", 2000)
                                    }
                                    else {
                                        notification.addInfo("串口打开成功", 2000)
                                    }
                                }
                            }

                            MyButton {
                                id: closeButton
                                Layout.fillWidth: true
                                Layout.preferredHeight: 64
                                text: "关闭串口"
                                textColor: "#FFFFFF"
                                textFont.pixelSize: 20
                                bgColor: "#FF4500"
                                radius: 12
                                onClicked: {
                                    if(pluginInterface.serialClose()) {
                                        notification.addInfo("串口关闭成功", 2000)
                                    }
                                    else {
                                        notification.addError("串口已经关闭", 2000)
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    Rectangle {
        width: 24
        height: 24
        radius: 12
        color: pluginInterface.serialOpened ? "#00EE00" : "#777777"
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.margins: 16
    }

    CustomNotification {
        id: notification
        anchors.fill: parent
    }
}
