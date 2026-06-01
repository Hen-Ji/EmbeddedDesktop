import QtQuick

Window {
    id: window
    width: 720
    height: 1280
    visible: true
    title: "EmbeddedDesktop"
    color: "black"
    //visibility: Window.FullScreen //开启全屏

    Item {
        id: backgroundLayer
        objectName: "backgroundLayer"
        anchors.fill: parent
    }

    Item {
        id: bottomLayer
        objectName: "bottomLayer"
        anchors.fill: parent
    }

    Item {
        id: windowLayer
        objectName: "windowLayer"
        anchors.fill: parent
    }

    Item {
        id: topLayer
        objectName: "topLayer"
        anchors.fill: parent
    }
}
