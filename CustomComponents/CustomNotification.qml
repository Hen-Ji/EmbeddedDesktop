import QtQuick

Item {
    id: notificationManager

    property int maxNotifications: 5
    property int notificationSpacing: 10

    component NotificationItem: Rectangle {
        id: notification
        width: 320
        height: 64
        radius: 24
        opacity: 0.0
        color: "transparent"

        // Actual content background
        Rectangle {
            anchors.fill: parent
            radius: 16
            color: {
                if (notificationType === "I") return "#EE4285F4"; // Blue for info
                else if (notificationType === "W") return "#EEFFC107"; // Yellow for warning
                else if (notificationType === "E") return "#EEFF5252"; // Red for error
                else return "#4285F4";
            }
            border.color: "#08000000"

            Text {
                id: messageText
                anchors.fill: parent
                text: message
                color: "white"
                font.pixelSize: 20
                wrapMode: Text.WordWrap
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter

                maximumLineCount: 2
            }
        }

        // Animation for fade in/out
        NumberAnimation {
            id: fadeInAnimation
            target: notification
            property: "opacity"
            from: 0.0
            to: 1.0
            duration: 100
            easing.type: Easing.InQuad
            onFinished: {
                fadeOutTimer.start()
            }
        }

        NumberAnimation {
            id: fadeOutAnimation
            target: notification
            property: "opacity"
            from: 1.0
            to: 0.0
            duration: 100
            easing.type: Easing.OutQuad
            onFinished: {
                notificationManager.remove(model.index);
            }
        }

        Timer {
            id:fadeOutTimer
            interval: duration
            running: false
            repeat: false
            onTriggered: {
                fadeOutAnimation.start()
            }
        }

        // Properties
        property string notificationType: "info"
        property string message: ""
        property int duration: 3000 // Default 3 seconds

        // Show the notification
        function show() {
            fadeInAnimation.start();
        }

        // Auto hide after duration
    }

    // List model to store notifications
    ListModel {
        id: notificationModel
    }

    // Notification container
    Column {
        anchors {
            horizontalCenter: parent.horizontalCenter
            top: parent.top
            margins: 16
        }
        spacing: 12

        Repeater {
            model: notificationModel
            delegate: NotificationItem {
                notificationType: model.notificationType
                message: model.message
                duration: model.duration
            }
            onItemAdded: (index, item) => {
                item.show()
            }
        }
    }

    // Add a new notification
    function add(type, message, duration) { //添加消息框
        // If we've reached max notifications, remove the oldest one
        if (notificationModel.count >= maxNotifications) {
            notificationModel.remove(0);
        }

        // Add the new notification
        notificationModel.append({
            "notificationType": type,
            "message": message,
            "duration": duration,
        });
    }


    function addInfo(message, duration) { //添加信息框
        add("I", message, duration)
    }
    function addWarning(message, duration) { //添加警告框
        add("W", message, duration)
    }
    function addError(message, duration) { //添加错误框
        add("E", message, duration)
    }

    // Remove a notification by index
    function remove(index) {
        if (index >= 0 && index < notificationModel.count) {
            notificationModel.remove(index);
        }
    }
}
