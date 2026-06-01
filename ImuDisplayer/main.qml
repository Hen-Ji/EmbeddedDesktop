import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import CustomComponents

CustomWindow {
    required property Main pluginInterface

    windowWidth: 640
    windowHeight: 500
    visible: false

    onPressed: pluginInterface.activate()
    onCloseEvent: pluginInterface.unload()
    onHideEvent: pluginInterface.hide()

    contentItem: Rectangle {
        id: root
        anchors.fill: parent
        color: "#F2F5F9"
        radius: 12

        Row {
            anchors.fill: parent
            anchors.margins: 12
            spacing: 12

            // Left: 3D cube area
            Rectangle {
                id: leftPane
                width: 360
                height: parent.height
                radius: 10
                color: "white"
                border.color: "#E0E6EE"
                Item {
                    anchors.fill: parent
                    anchors.margins: 12
                    // layout using ColumnLayout
                    ColumnLayout { anchors.fill: parent; spacing: 8 }
                    Text { text: pluginInterface.name; font.pixelSize: 20; color: "#222" }

                    Canvas {
                        id: cubeCanvas
                        Layout.alignment: Qt.AlignHCenter
                        width: parent.width - 24
                        height: parent.width - 24
                        onPaint: {
                            var ctx = getContext("2d");
                            ctx.reset();
                            ctx.clearRect(0,0,width,height);
                            // simple 3D cube projection
                            function proj(x,y,z) {
                                var f = 200; // focal
                                var sx = width/2 + (x * f) / (z + 400);
                                var sy = height/2 + (y * f) / (z + 400);
                                return {x: sx, y: sy};
                            }
                            // cube corners
                            var s = 80;
                            var pts = [
                                {x:-s,y:-s,z:-s},{x:s,y:-s,z:-s},{x:s,y:s,z:-s},{x:-s,y:s,z:-s},
                                {x:-s,y:-s,z:s},{x:s,y:-s,z:s},{x:s,y:s,z:s},{x:-s,y:s,z:s}
                            ];
                            // build rotation matrix from imu quaternion
                            var wobj = pluginInterface.imuWorker
                            var qx = wobj.qx; var qy = wobj.qy; var qz = wobj.qz; var qw = wobj.qw;
                            var xx = qx*qx, yy = qy*qy, zz = qz*qz;
                            var xy = qx*qy, xz = qx*qz, yz = qy*qz;
                            var wx = qw*qx, wy = qw*qy, wz = qw*qz;
                            var R = [
                                [1-2*(yy+zz), 2*(xy-wz), 2*(xz+wy)],
                                [2*(xy+wz), 1-2*(xx+zz), 2*(yz-wx)],
                                [2*(xz-wy), 2*(yz+wx), 1-2*(xx+yy)]
                            ];
                            // rotate points
                            for(var i=0;i<pts.length;i++){
                                var p = pts[i];
                                var rx = R[0][0]*p.x + R[0][1]*p.y + R[0][2]*p.z;
                                var ry = R[1][0]*p.x + R[1][1]*p.y + R[1][2]*p.z;
                                var rz = R[2][0]*p.x + R[2][1]*p.y + R[2][2]*p.z;
                                pts[i].sx = proj(rx, ry, rz).x;
                                pts[i].sy = proj(rx, ry, rz).y;
                                pts[i].sz = rz;
                            }
                            // draw edges
                            ctx.strokeStyle = '#3B3F45';
                            ctx.lineWidth = 2;
                            var edges = [[0,1],[1,2],[2,3],[3,0],[4,5],[5,6],[6,7],[7,4],[0,4],[1,5],[2,6],[3,7]];
                            // sort by depth
                            edges.sort(function(a,b){
                                var da = (pts[a[0]].sz + pts[a[1]].sz)/2;
                                var db = (pts[b[0]].sz + pts[b[1]].sz)/2;
                                return db - da;
                            });
                            for(var e=0;e<edges.length;e++){
                                var a = pts[edges[e][0]]; var b = pts[edges[e][1]];
                                ctx.beginPath(); ctx.moveTo(a.sx,a.sy); ctx.lineTo(b.sx,b.sy); ctx.stroke();
                            }
                        }
                        Component.onCompleted: cubeCanvas.requestPaint()
                        Connections { target: pluginInterface.imuWorker; function onQuaternionChanged() { cubeCanvas.requestPaint() } }
                    }
                }
            }

            // Right: data display
            Rectangle {
                id: rightPane
                width: parent.width - leftPane.width - 12
                height: parent.height
                radius: 10
                color: "white"
                border.color: "#E0E6EE"
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 16
                    spacing: 12

                    Text { text: "姿态信息"; font.pixelSize: 18; color: "#222" }

                    RowLayout { spacing: 8; Layout.alignment: Qt.AlignHCenter
                        ColumnLayout { spacing:6; Text { text: "Roll:"; color: "#666" } Text { text: "Pitch:"; color: "#666" } Text { text: "Yaw:"; color: "#666" } }
                        ColumnLayout { spacing:6;
                            Text { id: tRoll; text: (pluginInterface.imuWorker.roll*180/Math.PI).toFixed(2) + "°"; color: "#111" }
                            Text { id: tPitch; text: (pluginInterface.imuWorker.pitch*180/Math.PI).toFixed(2) + "°"; color: "#111" }
                            Text { id: tYaw; text: (pluginInterface.imuWorker.yaw*180/Math.PI).toFixed(2) + "°"; color: "#111" }
                        }
                    }

                    Rectangle { height:1; width: parent.width-32; color: "#F0F3F7" }

                    Text { text: "四元数"; font.pixelSize: 16; color: "#222" }
                    Column { spacing:6;
                        Text { text: "qx: " + pluginInterface.imuWorker.qx.toFixed(4); color: "#111" }
                        Text { text: "qy: " + pluginInterface.imuWorker.qy.toFixed(4); color: "#111" }
                        Text { text: "qz: " + pluginInterface.imuWorker.qz.toFixed(4); color: "#111" }
                        Text { text: "qw: " + pluginInterface.imuWorker.qw.toFixed(4); color: "#111" }
                    }

                    // start/stop controls
                    RowLayout { spacing: 8; Layout.alignment: Qt.AlignHCenter
                        Button { text: "Start"; onClicked: pluginInterface.imuWorker.start() }
                        Button { text: "Stop"; onClicked: pluginInterface.imuWorker.stop() }
                    }

                    // update text when imu changes
                    Connections { target: pluginInterface.imuWorker; function onEulerChanged() { tRoll.text = (pluginInterface.imuWorker.roll*180/Math.PI).toFixed(2) + "°"; tPitch.text = (pluginInterface.imuWorker.pitch*180/Math.PI).toFixed(2) + "°"; tYaw.text = (pluginInterface.imuWorker.yaw*180/Math.PI).toFixed(2) + "°" } }
                }
            }
        }
    }
}

