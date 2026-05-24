import QtQuick
import CustomComponents
import QtQuick.Layouts
import QtQuick.Controls.Basic

CustomWindow {
    required property Main pluginInterface

    property var selectedWifiService: ({})

    id: rootWindow
    windowWidth: 1000
    windowHeight: 600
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


    component MySwitch: Item {
        id: mySwitch
        property alias textColor: mySwitchText.color
        property alias switchWidth: mySwitchRect.width
        property alias switchHeight: mySwitchRect.height
        property alias spacing: mySwitchRow.spacing
        property bool checked: false
        property bool down: false
        property alias text: mySwitchText.text
        property alias font: mySwitchText.font
        signal clicked()
        height: mySwitchRect.height
        width: mySwitchRect.width + mySwitchText.paintedWidth

        Row {
            id: mySwitchRow
            height: mySwitchRect.height
            spacing: 8

            Text {
                id: mySwitchText
                width: mySwitch.width - switchWidth - mySwitchRow.spacing
                text: mySwitch.text
                font: mySwitch.font
                color: "#000000"
                elide: Text.ElideRight
                verticalAlignment: Text.AlignVCenter
                height: switchHeight
            }

            Rectangle {
                id: mySwitchRect
                width: 96
                height: 48
                radius: height/2
                color: mySwitch.checked ? "#4a90e2" : "#BBBBBB"

                Rectangle {
                    x: mySwitch.checked ? parent.width - width - 4 : 4
                    y: 4
                    width: mySwitchRect.height - 8
                    height: mySwitchRect.height - 8
                    radius: height / 2
                    color: mySwitch.down ? "#DDDDDD" : "#FFFFFF"
                }
            }
        }

        MouseArea {
            anchors.fill: parent
            onPressed: {
                mySwitch.down = true
            }
            onReleased: {
                mySwitch.down = false
            }
            onClicked: {
                mySwitch.clicked()
            }
        }
    }


    component MyButton: Rectangle {
        width: 128
        height: 48
        radius: 24
        color: "#FFFFFF"

        property alias maskColor: btnMask.color
        property alias text: btnText.text
        property alias textFont: btnText.font
        property alias textColor: btnText.color
        signal clicked()

        Rectangle {
            id: btnMask
            anchors.fill: parent
            radius: parent.radius
            color: "#10000000"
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

    component MyButton2: Rectangle {
        width: 128
        height: 48
        radius: 24
        color: "#FFFFFF"

        property alias maskColor: btn2Mask.color
        property alias text: btn2Text.text
        property alias textFont: btn2Text.font
        property alias textColor: btn2Text.color
        signal clicked()

        Rectangle {
            id: btn2Mask
            anchors.fill: parent
            radius: parent.radius
            color: "#07000000"
            visible: false
        }

        Text {
            id: btn2Text
            anchors.fill: parent
            font.pixelSize: 24
            color: "#000000"
            verticalAlignment: Text.AlignVCenter
            anchors.leftMargin: font.pixelSize
        }

        Text {
            text: ">"
            height: parent.height
            font.pixelSize: 24
            color: "#777777"
            verticalAlignment: Text.AlignVCenter
            anchors.right: parent.right
            anchors.rightMargin: 24
        }

        MouseArea {
            anchors.fill: parent
            onPressed: {
                btn2Mask.visible = true
            }
            onReleased: {
                btn2Mask.visible = false
            }
            onClicked: {
                parent.clicked()
            }
        }
    }

    component KVText: Item {
        width: 128
        height: keyTextText.paintedHeight + valTextText.paintedHeight + kvColumn.spacing + 16

        property alias keyText: keyTextText.text
        property alias valText: valTextText.text

        Column {
            id: kvColumn
            width: parent.width
            spacing: 4
            y: 8

            Text {
                id: keyTextText
                color: "#000000"
                font.pixelSize: 24
            }

            Text {
                id: valTextText
                color: "#444444"
                font.pixelSize: 20
            }
        }
    }

    component InputModal: Rectangle {
        property alias text: inputModalText.text
        property string confirmText: "确定"
        property string cancelText: "取消"
        property string title: "输入框"
        signal confirmed(string str)

        id: inputModalRect
        color: "#20000000"
        radius: 16
        anchors.fill: parent
        visible: false
        MouseArea {
            anchors.fill: parent
        }

        Rectangle {
            width: 480
            height: 240
            radius: 16
            color: "#EEEEEE"
            anchors.centerIn: parent

            Column {
                width: 320
                anchors.centerIn: parent
                spacing: 16
                Text {
                    text: inputModalRect.title
                    font.pixelSize: 24
                    color: "#000000"
                    anchors.horizontalCenter: parent.horizontalCenter
                }

                Rectangle {
                    width: parent.width
                    height: 64
                    radius: 16
                    color: "#FFFFFF"

                    TextArea {
                        id: inputModalText
                        width: parent.width
                        text: ""
                        x: 24
                        height: 64
                        font.pixelSize: 20
                        verticalAlignment: Text.AlignVCenter
                        background: Rectangle {
                            visible: false
                        }
                    }
                }

                Item {
                    width: parent.width
                    height: 64
                    MyButton {
                        width: parent.width / 2 - 12
                        height: parent.height
                        color: "#4a90e2"
                        text: confirmText
                        textColor: "#FFFFFF"
                        onClicked: {
                            inputModalRect.confirmed(inputModalText.text)
                        }
                    }
                    MyButton {
                        anchors.right: parent.right
                        width: parent.width / 2 - 12
                        height: parent.height
                        color: "#FF4500"
                        text: cancelText
                        textColor: "#FFFFFF"
                        onClicked: {
                            inputModalText.text = ""
                            inputModalRect.visible = false
                        }
                    }
                }
            }
        }
    }

    contentItem: Rectangle {
        id: root
        anchors.fill: parent
        color: "#DDDDDD"
        radius: 16

        MouseArea {
            anchors.fill: parent

            propagateComposedEvents: true
            onClicked: (mouse) => {
                selectedWifiService = {}
                mouse.accepted = false
            }
        }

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
            currentIndex: 0

            property list<string> titleList: ["无线网络", "有线网络", "移动热点"]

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
                id: wlanTab
                Layout.fillHeight: true
                Layout.fillWidth: true

                Row {
                    id: wlanRow
                    anchors.fill: parent
                    spacing: 16

                    ScrollView {
                        width: parent.width * 0.5
                        height: parent.height
                        contentWidth: availableWidth
                        contentHeight: wlanLeftRect.height

                        Rectangle {
                            id: wlanLeftRect
                            width: parent.width
                            height: wlanLeftColumn.height + 32
                            color: "#EEEEEE"
                            radius: 24

                            Column {
                                id: wlanLeftColumn
                                width: parent.width - 32
                                spacing: 16
                                x: 16
                                y: 16

                                Item {
                                    width: parent.width
                                    height: 48
                                    Text {
                                        text: "无线网络"
                                        font.pixelSize: 24
                                        height: 48
                                        verticalAlignment: Text.AlignVCenter
                                    }

                                    MySwitch {
                                        anchors.right: parent.right
                                        text: pluginInterface.wifiOpened ? "已开启" : "已关闭"
                                        textColor: "#000000"
                                        font.pixelSize: 24
                                        checked: pluginInterface.wifiOpened
                                        spacing: 8
                                        onClicked: {
                                            if(!pluginInterface.wifiOpened) {
                                                if(pluginInterface.wifiOpen()) {
                                                    notification.addInfo("wifi开启成功", 1500)
                                                }
                                                else {
                                                    notification.addError("wifi开启失败", 1500)
                                                }
                                            }
                                            else {
                                                if(pluginInterface.wifiClose()) {
                                                    notification.addInfo("wifi关闭成功", 1500)
                                                }
                                                else {
                                                    notification.addError("wifi关闭失败", 1500)
                                                }
                                            }
                                        }
                                    }
                                }

                                Rectangle {
                                    height: 1
                                    width: parent.width
                                    color: "#CCCCCC"
                                    visible: Object.keys(pluginInterface.wifiConnectedService).length != 0
                                }

                                Text {
                                    text: "已连接的网络"
                                    font.pixelSize: 24
                                    height: 48
                                    verticalAlignment: Text.AlignVCenter
                                    visible: Object.keys(pluginInterface.wifiConnectedService).length != 0
                                }

                                MyButton2 {
                                    text: pluginInterface.wifiConnectedService.name ? pluginInterface.wifiConnectedService.name : ""
                                    height: 48
                                    width: parent.width
                                    visible: Object.keys(pluginInterface.wifiConnectedService).length != 0
                                    onClicked: selectedWifiService = pluginInterface.wifiConnectedService
                                }

                                Rectangle {
                                    height: 1
                                    width: parent.width
                                    color: "#CCCCCC"
                                }

                                Item {
                                    height: 48
                                    width: parent.width
                                    Text {
                                        text: "可用网络"
                                        font.pixelSize: 24
                                        height: 48
                                        verticalAlignment: Text.AlignVCenter
                                    }

                                    MyButton {
                                        anchors.right: parent.right
                                        width: 160
                                        height: 48
                                        text: "扫描可用网络"
                                        textColor: "#FFFFFF"
                                        textFont.pixelSize: 20
                                        radius: 16
                                        color: "#4a90e2"
                                        maskColor: "#30000000"
                                        onClicked: {
                                            if(pluginInterface.wifiScan()) {
                                                getServicesTimer.start() //扫描完过一会再获取
                                            }
                                            else {
                                                notification.addError("wifi扫描失败", 1500)
                                            }
                                        }
                                    }


                                    Timer {
                                        id: getServicesTimer
                                        interval: 200
                                        repeat: false
                                        onTriggered: {
                                            if(pluginInterface.wifiGetServices()) {
                                                notification.addInfo("wifi扫描完成", 1500)
                                            }
                                            else {
                                                notification.addError("wifi列表获取失败", 1500)
                                            }
                                        }
                                    }
                                }

                                Repeater {
                                    model: pluginInterface.wifiServiceList

                                    delegate: MyButton2 {
                                        text: modelData.name
                                        height: 48
                                        width: parent.width
                                        visible: modelData.state !== "ready" && modelData.state !== "online" //已连接的单独显示
                                        onClicked: selectedWifiService = modelData
                                    }
                                }
                            }
                        }
                    }

                    ScrollView {
                        width: parent.width - wlanLeftRect.width - parent.spacing
                        height: parent.height
                        contentWidth: availableWidth
                        contentHeight: wlanRightRect.height

                        Rectangle {
                            id: wlanRightRect
                            width: parent.width
                            height: wlanRightColumn.height + 32
                            color: "#EEEEEE"
                            radius: 24

                            Column {
                                id: wlanRightColumn
                                width: parent.width - 32
                                spacing: 16
                                x: 16
                                y: 16

                                KVText {
                                    width: parent.width
                                    keyText: "网络名称"
                                    valText: selectedWifiService.name ? selectedWifiService.name : ""
                                    visible: selectedWifiService.name ? true : false
                                }

                                Rectangle {
                                    height: 1
                                    width: parent.width
                                    color: "#CCCCCC"
                                    visible: selectedWifiService.name ? true : false
                                }

                                Item {
                                    width: parent.width
                                    height: 48
                                    visible: selectedWifiService.name ? true : false
                                    Text {
                                        text: "连接"
                                        font.pixelSize: 24
                                        height: 48
                                        verticalAlignment: Text.AlignVCenter
                                    }

                                    MySwitch {
                                        anchors.right: parent.right
                                        textColor: "#000000"
                                        font.pixelSize: 24
                                        checked: selectedWifiService.path === pluginInterface.wifiConnectedService.path
                                        spacing: 8
                                        onClicked: {
                                            if(selectedWifiService.path !== pluginInterface.wifiConnectedService.path) {
                                                if(selectedWifiService.security && selectedWifiService.security.includes("psk") && !selectedWifiService.favorite) { //需要输入密码
                                                    passphraseModal.visible = true
                                                }
                                                else {
                                                    if(pluginInterface.wifiConnect(selectedWifiService.path)) {
                                                        notification.addInfo("wifi连接成功", 1500)
                                                    }
                                                    else {
                                                        notification.addError("wifi连接失败", 1500)
                                                    }
                                                }
                                            }
                                            else {
                                                if(pluginInterface.wifiDisconnect(selectedWifiService.path)) {
                                                    notification.addInfo("wifi已断开", 1500)
                                                }
                                                else {
                                                    notification.addError("wifi断开失败", 1500)
                                                }
                                            }
                                        }
                                    }
                                }

                                Rectangle {
                                    height: 1
                                    width: parent.width
                                    color: "#00000000"
                                    visible: selectedWifiService.name ? true : false
                                }

                                Item {
                                    width: parent.width
                                    height: 48
                                    visible: selectedWifiService.name ? true : false
                                    Text {
                                        text: "自动连接"
                                        font.pixelSize: 24
                                        height: 48
                                        verticalAlignment: Text.AlignVCenter
                                    }

                                    MySwitch {
                                        anchors.right: parent.right
                                        textColor: "#000000"
                                        font.pixelSize: 24
                                        checked: selectedWifiService.autoConnect ? selectedWifiService.autoConnect : false
                                        spacing: 8
                                        onClicked: {
                                            if(!selectedWifiService.autoConnect) {
                                                if(pluginInterface.wifiEnableAutoConnect(selectedWifiService.path)) {
                                                    notification.addInfo("设置成功", 1500)
                                                    selectedWifiService = {}
                                                }
                                                else {
                                                    notification.addError("设置失败", 1500)
                                                }
                                            }
                                            else {
                                                if(pluginInterface.wifiDisableAutoConnect(selectedWifiService.path)) {
                                                    notification.addInfo("设置成功", 1500)
                                                    selectedWifiService = {}
                                                }
                                                else {
                                                    notification.addError("设置失败", 1500)
                                                }
                                            }
                                        }
                                    }
                                }

                                Rectangle {
                                    height: 1
                                    width: parent.width
                                    color: "#CCCCCC"
                                    visible: selectedWifiService.path ? true : false
                                }

                                KVText {
                                    width: parent.width
                                    keyText: "信号强度"
                                    valText: selectedWifiService.strength ? selectedWifiService.strength : "--"
                                    visible: selectedWifiService.strength ? true : false
                                }

                                KVText {
                                    width: parent.width
                                    keyText: "IPv4地址"
                                    valText: selectedWifiService.ipv4 ? selectedWifiService.ipv4.address : "--"
                                    visible: (selectedWifiService.ipv4 && selectedWifiService.ipv4.address) ? true : false
                                }

                                KVText {
                                    width: parent.width
                                    keyText: "IPv6地址"
                                    valText: selectedWifiService.ipv6 ? selectedWifiService.ipv6.address : "--"
                                    visible: (selectedWifiService.ipv6 && selectedWifiService.ipv6.address) ? true : false
                                }

                                KVText {
                                    width: parent.width
                                    keyText: "MAC地址"
                                    valText: selectedWifiService.mac ? selectedWifiService.mac : ""
                                    visible: selectedWifiService.mac ? true : false
                                }

                                KVText {
                                    width: parent.width
                                    keyText: "连接速度"
                                    valText: selectedWifiService.speed ? selectedWifiService.speed : "--"
                                    visible: selectedWifiService.speed ? true : false
                                }

                                KVText {
                                    width: parent.width
                                    keyText: "安全性"
                                    valText: (selectedWifiService.security && selectedWifiService.security.includes("psk")) ? "WPA/WPA2" : "无"
                                    visible: selectedWifiService.security ? true : false
                                }

                                KVText {
                                    width: parent.width
                                    keyText: "服务路径"
                                    valText: selectedWifiService.path ? selectedWifiService.path : "--"
                                    visible: selectedWifiService.path ? true : false
                                }

                                Rectangle {
                                    height: 1
                                    width: parent.width
                                    color: "#CCCCCC"
                                    visible: selectedWifiService.favorite ? true : false
                                }

                                MyButton {
                                    width: parent.width
                                    height: 48
                                    text: "取消保存"
                                    textColor: "#FFFFFF"
                                    textFont.pixelSize: 20
                                    radius: 16
                                    color: "#FF4500"
                                    visible: selectedWifiService.favorite ? true : false
                                    onClicked: {
                                        pluginInterface.wifiRemove(selectedWifiService.path)
                                    }
                                }

                                Text {
                                    text: "无选中的网络"
                                    font.pixelSize: 24
                                    height: 48
                                    color: "#777777"
                                    verticalAlignment: Text.AlignVCenter
                                    visible: selectedWifiService.path ? false : true
                                }


                                Timer {
                                    id: updateServiceTimer
                                    interval: 1500
                                    repeat: true
                                    onTriggered: {
                                        if(selectedWifiService.path && rootWindow.visible) { //间隔更新服务信息
                                            selectedWifiService = pluginInterface.wifiGetServiceProperties(selectedWifiService.path)
                                        }
                                    }

                                    Component.onCompleted: {
                                        updateServiceTimer.start()
                                    }
                                }
                            }
                        }
                    }
                }
            }

            Item {
                id: ethTab
                Layout.fillHeight: true
                Layout.fillWidth: true

                ScrollView {
                    anchors.fill: parent
                    contentWidth: availableWidth
                    contentHeight: ethRect.height

                    Rectangle {
                        id: ethRect
                        width: parent.width
                        height: ethColumn.height + 32
                        color: "#EEEEEE"
                        radius: 24

                        Column {
                            id: ethColumn
                            width: parent.width - 32
                            spacing: 16
                            x: 16
                            y: 16

                            // 标题
                            Text {
                                text: "有线网络"
                                font.pixelSize: 24
                                height: 48
                                verticalAlignment: Text.AlignVCenter
                            }

                            // 开关
                            Item {
                                width: parent.width
                                height: 48

                                Text {
                                    text: "启用有线网络"
                                    font.pixelSize: 24
                                    height: 48
                                    verticalAlignment: Text.AlignVCenter
                                }

                                MySwitch {
                                    anchors.right: parent.right
                                    text: pluginInterface.ethOpened ? "已开启" : "已关闭"
                                    font.pixelSize: 24
                                    checked: pluginInterface.ethOpened

                                    onClicked: {
                                        if(!pluginInterface.ethOpened) {
                                            if(pluginInterface.ethOpen())
                                                notification.addInfo("有线网络已开启",1500)
                                            else
                                                notification.addError("开启失败",1500)
                                        } else {
                                            if(pluginInterface.ethClose())
                                                notification.addInfo("有线网络已关闭",1500)
                                            else
                                                notification.addError("关闭失败",1500)
                                        }
                                    }
                                }
                            }

                            Rectangle { height:1; width:parent.width; color:"#CCCCCC" }

                            // 连接状态
                            KVText {
                                width: parent.width
                                keyText: "连接状态"
                                valText: pluginInterface.ethConnected ? "已连接" : "未连接"
                            }

                            // 自动连接
                            Item {
                                width: parent.width
                                height: 48

                                Text {
                                    text: "自动连接"
                                    font.pixelSize: 24
                                    height: 48
                                    verticalAlignment: Text.AlignVCenter
                                }

                                MySwitch {
                                    anchors.right: parent.right
                                    checked: pluginInterface.ethAutoConnect

                                    onClicked: {
                                        if(!pluginInterface.ethAutoConnect) {
                                            pluginInterface.ethEnableAutoConnect()
                                        } else {
                                            pluginInterface.ethDisableAutoConnect()
                                        }
                                    }
                                }
                            }

                            Rectangle { height:1; width:parent.width; color:"#CCCCCC" }

                            // 网络信息
                            KVText {
                                width: parent.width
                                keyText: "IPv4地址"
                                valText: pluginInterface.ethIPv4.address || "--"
                            }

                            KVText {
                                width: parent.width
                                keyText: "子网掩码"
                                valText: pluginInterface.ethIPv4.netmask || "--"
                            }

                            KVText {
                                width: parent.width
                                keyText: "网关"
                                valText: pluginInterface.ethIPv4.gateway || "--"
                            }

                            KVText {
                                width: parent.width
                                keyText: "MAC地址"
                                valText: pluginInterface.ethMac || "--"
                            }

                            Rectangle { height:1; width:parent.width; color:"#CCCCCC" }

                            // 操作按钮
                            MyButton {
                                width: parent.width
                                height: 48
                                text: "重新连接"
                                color: "#4a90e2"
                                textColor: "#FFFFFF"

                                onClicked: {
                                    if(pluginInterface.ethReconnect())
                                        notification.addInfo("正在重新连接",1500)
                                    else
                                        notification.addError("操作失败",1500)
                                }
                            }

                            MyButton {
                                width: parent.width
                                height: 48
                                text: "断开连接"
                                color: "#FF4500"
                                textColor: "#FFFFFF"
                                visible: pluginInterface.ethConnected

                                onClicked: {
                                    if(pluginInterface.ethDisconnect())
                                        notification.addInfo("已断开",1500)
                                    else
                                        notification.addError("断开失败",1500)
                                }
                            }
                        }
                    }
                }
            }

            Item {
                id: hotTab
                Layout.fillHeight: true
                Layout.fillWidth: true

                ScrollView {
                    anchors.fill: parent
                    contentWidth: availableWidth
                    contentHeight: hotRect.height

                    Rectangle {
                        id: hotRect
                        width: parent.width
                        height: hotColumn.height + 32
                        color: "#EEEEEE"
                        radius: 24

                        Column {
                            id: hotColumn
                            width: parent.width - 32
                            spacing: 16
                            x: 16
                            y: 16

                            // 开关
                            Item {
                                width: parent.width
                                height: 48

                                Text {
                                    text: "移动热点"
                                    font.pixelSize: 24
                                    height: 48
                                    verticalAlignment: Text.AlignVCenter
                                }

                                MySwitch {
                                    anchors.right: parent.right
                                    checked: pluginInterface.hotspotOpened
                                    font.pixelSize: 24

                                    onClicked: {
                                        if(!pluginInterface.hotspotOpened) {
                                            if(pluginInterface.hotspotOpen()) {
                                                notification.addInfo("热点开启成功", 1500)
                                            }
                                            else {
                                                notification.addError("热点开启失败，请确保开启wlan且未连接WiFi且已设置热点名称密码", 1500)
                                            }
                                        }
                                        else {
                                            if(pluginInterface.hotspotClose()) {
                                                notification.addInfo("热点关闭成功", 1500)
                                            }
                                            else {
                                                notification.addError("热点关闭失败", 1500)
                                            }
                                        }
                                    }
                                }
                            }

                            Rectangle { height:1; width:parent.width; color:"#CCCCCC"; visible: pluginInterface.hotspotService ? true : false; }

                            KVText {
                                width: parent.width
                                keyText: "热点名称"
                                visible: pluginInterface.hotspotService.name ? true : false
                                valText: pluginInterface.hotspotService.name || "--"
                            }

                            KVText {
                                width: parent.width
                                keyText: "连接密码"
                                visible: pluginInterface.hotspotService.password ? true : false
                                valText: pluginInterface.hotspotService.password || "--"
                            }

                            KVText {
                                width: parent.width
                                keyText: "频段"
                                visible: pluginInterface.hotspotService.band ? true : false
                                valText: pluginInterface.hotspotService.band === 2412 ? "2.4 GHz" : "5 GHz"
                            }

                            KVText {
                                width: parent.width
                                keyText: "已连接设备"
                                visible: pluginInterface.hotspotService.clientList ? true : false
                                valText: pluginInterface.hotspotService.clientList.length + " 台" || "--"
                            }

                            Rectangle { height:1; width:parent.width; color:"#CCCCCC" }

                            RowLayout {
                                width: parent.width
                                height: 48
                                spacing: 24

                                MyButton {
                                    Layout.fillWidth: true
                                    height: 48
                                    radius: 16
                                    text: "修改热点名称"
                                    color: "#4a90e2"
                                    textColor: "#FFFFFF"
                                    onClicked: hotspotNameModal.visible = true
                                }

                                MyButton {
                                    Layout.fillWidth: true
                                    radius: 16
                                    text: "修改热点密码"
                                    color: "#4a90e2"
                                    textColor: "#FFFFFF"
                                    onClicked: hotspotPasswordModal.visible = true
                                }
                            }

                            Timer {
                                id: updateHotspotServiceTimer
                                interval: 1500
                                repeat: true
                                onTriggered: {
                                    if(pluginInterface.hotspotOpened && rootWindow.visible) { //间隔更新热点信息
                                        //pluginInterface.hotspotGetProperties()
                                    }
                                }

                                Component.onCompleted: {
                                    updateHotspotServiceTimer.start()
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    InputModal {
        id: passphraseModal
        title: "请输入密码"
        confirmText: "连接"
        text: ""

        onConfirmed: (str) => {
            pluginInterface.wifiSetPassphrase(selectedWifiService.path, str)
            if(pluginInterface.wifiConnect(selectedWifiService.path)) {
                notification.addInfo("wifi连接成功", 1500)
                passphraseModal.text = ""
                passphraseModal.visible = false
            }
            else {
                notification.addError("wifi连接失败", 1500)
                //passphraseModal.visible = false
            }
        }
    }

    InputModal {
        id: hotspotNameModal
        title: "请输入热点名称"
        text: ""

        onConfirmed: (str) => {
            if(pluginInterface.hotspotSetName(str)) {
                notification.addInfo("热点名称设置成功", 1500)
                hotspotNameModal.text = ""
                hotspotNameModal.visible = false
            }
            else {
                notification.addError("热点名称设置失败", 1500)
            }
        }
    }

    InputModal {
        id: hotspotPasswordModal
        title: "请输入热点密码"
        text: ""

        onConfirmed: (str) => {
            if(pluginInterface.hotspotSetPassword(str)) {
                notification.addInfo("热点密码设置成功", 1500)
                hotspotPasswordModal.text = ""
                hotspotPasswordModal.visible = false
            }
            else {
                notification.addError("热点密码设置失败", 1500)
            }
        }
    }

    CustomNotification {
        id: notification
        anchors.fill: parent
    }
}

