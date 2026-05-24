#include "main.h"

Main::Main(QQuickItem *parent) : PluginObject(parent) {}
Main::~Main() {}

PluginInterface* Main::pluginCreate() {
    Main* obj = new Main();
    obj->pluginInfo.item = obj;
    return obj;
}

QObject* Main::componentCreate(QQmlComponent *component) {
    return component->createWithInitialProperties({{"pluginInterface", QVariant::fromValue(this)}}); //绑定参数
}

void Main::pluginOnLoad(QQmlEngine* engine) {
    connect(&serial, &QSerialPort::readyRead, this, [&](){
        QByteArray buffer = serial.readAll(); //读取
        if(!buffer.isEmpty()) {
            if(receiveHex) { //解析为16进制的数据
                setSerialReceiveBuffer(buffer.toHex(' ') + " ");
            }
            else { // 解析为utf-8的数据
                setSerialReceiveBuffer(QString::fromUtf8(buffer));
            }

            if(useParse) { //解析指令数据
                int idx = 0;
                for(; idx < buffer.size(); idx++) {
                    const char& c = buffer[idx];
                    if(serialParseState == 0) { //找指令开头
                        if(c == 0x01) serialParseState = 1; //是指令，记录一下
                    }
                    else if(serialParseState == 1) { //找指令类型
                        if(c == 'S' || c == 'L') { //是需要解析指令，记录一下
                            serialParseArr.clear();
                            serialParseArr.append(c);
                            serialParseState = 2;
                        }
                        else serialParseState = 0; //不是指令，重置
                    }
                    else if(serialParseState == 2) { //当前字符应该是括号
                        if(c == '(') serialParseState = 3;
                        else serialParseState = 0;
                    }
                    else if(serialParseState == 3) { //从现在开始到到遇到反括号为止都是此状态
                        if(c == ')') { //遇到反括号
                            serialParseState = 0;
                            if(serialParseArr[0] == 'S') { //处理字符串
                                setSerialParseBuffer(serialParseArr.sliced(1) + "\r\n");
                            }
                            else if(serialParseArr[0] == 'L') { //处理LED灯
                                if(serialParseArr[1] < '0' || serialParseArr[1] > '7' ||serialParseArr[2] != ',') { //除去非法数据

                                }
                                else {
                                    ledColorList[serialParseArr[1]-'0'] = "#" + serialParseArr.sliced(3);
                                    emit emitLedColorList();
                                }
                            }
                        }
                        else if(serialParseArr.size() > 256) { //不应该有这么大，重置
                            serialParseState = 0;
                        }
                        else serialParseArr += c;
                    }
                }

                if(serialParseState == 0) { //找指令开头
                    for(; idx < buffer.size(); idx++) {
                        if(buffer[idx] == 0x01) { //是指令，记录一下
                            serialParseState = 1;
                            idx++;
                            break;
                        }
                    }
                }

                if(serialParseState > 0) { //解析指令
                    for(; idx < buffer.size(); idx++) {
                        if(serialParseState == 1) { //判断类型

                        }
                        if(buffer[idx] == 0x01) { //是指令，记录一下
                            serialParseState = 1;
                            idx++;
                            break;
                        }
                    }
                }
            }

            qDebug() << "UART received";
            //emit emitSerialReceiveBuffer();
        }
    });

    setSerialOpened(false);
    setReceiveHex(false);
    setSendHex(false);
    setUseParse(false);
    serialParseState = 0;
    setLedColorList({"#777777", "#777777", "#777777", "#777777", "#777777", "#777777", "#777777", "#777777"});
}

void Main::activate() {
    if(!isActive) pluginToActivate();
}
void Main::hide() {
    pluginToHide();
}
void Main::unload() {
    pluginToUnload();
}

bool Main::serialSearch() {
    QList<QSerialPortInfo> list = QSerialPortInfo::availablePorts(); //获取可用串口
    if(list.size() == 0) {
        qDebug() << "no available UART";
        return false;
    }

    serialList.clear();
    for(int i = 0; i < list.size(); i++) {
        serialList.append(list[i].portName()); //获取串口名称
    }
    qDebug() << serialList;
    emit emitSerialList();
    return true;
}
bool Main::serialOpen(QVariantMap info) {
    if(serial.isOpen()) serialClose(); //先关闭串口

    //qDebug() << info;

    serial.setPortName(info["name"].toString()); //设置串口参数
    serial.setBaudRate(info["baudRate"].toInt());
    if(info["dataBits"].toInt() == 0) serial.setDataBits(QSerialPort::Data5);
    else if(info["dataBits"].toInt() == 1) serial.setDataBits(QSerialPort::Data6);
    else if(info["dataBits"].toInt() == 2) serial.setDataBits(QSerialPort::Data7);
    else if(info["dataBits"].toInt() == 3) serial.setDataBits(QSerialPort::Data8);
    else {
        qDebug() << "UART init failed!" << serial.error();
        return false;
    }
    if(info["parity"].toInt() == 0) serial.setParity(QSerialPort::NoParity);
    else if(info["parity"].toInt() == 1) serial.setParity(QSerialPort::OddParity);
    else if(info["parity"].toInt() == 2) serial.setParity(QSerialPort::EvenParity);
    else {
        qDebug() << "UART init failed!" << serial.error();
        return false;
    }
    if(info["stopBits"].toInt() == 0) serial.setStopBits(QSerialPort::OneStop);
    else if(info["stopBits"].toInt() == 1) serial.setStopBits(QSerialPort::OneAndHalfStop);
    else if(info["stopBits"].toInt() == 2) serial.setStopBits(QSerialPort::TwoStop);
    else {
        qDebug() << "UART init failed!" << serial.error();
        return false;
    }
    if(info["flowControl"].toInt() == 0) serial.setFlowControl(QSerialPort::NoFlowControl);
    else if(info["flowControl"].toInt() == 1) serial.setFlowControl(QSerialPort::HardwareControl);
    else if(info["flowControl"].toInt() == 2) serial.setFlowControl(QSerialPort::SoftwareControl);
    else {
        qDebug() << "UART init failed!" << serial.error();
        return false;
    }

    bool res = false;
    if(info["readWrite"].toInt() == 0) res = serial.open(QIODevice::ReadWrite); //打开串口
    else if(info["readWrite"].toInt() == 1) res = serial.open(QIODevice::ReadOnly);
    else if(info["readWrite"].toInt() == 2) res = serial.open(QIODevice::WriteOnly);
    else {
        qDebug() << "UART init failed!" << serial.error();
        return false;
    }

    if(!res) {
        qDebug() << "UART open failed!" << serial.error();
        return false;
    }

    serial.clear(); //清空缓冲区
    setSerialOpened(true);

    qDebug() << "UART opened";

    return true;
}
bool Main::serialClose() {
    if (serial.isOpen()) {
        serial.close();
    }
    else {
        setSerialOpened(false);
        return false;
    }
    qDebug() << "UART closed";
    setSerialOpened(false);
    return true;
}

bool Main::serialSendArray(QByteArray array) {
    if (!serial.isOpen()) {
        qDebug() << "Cannot send data: UART is not open";
        return false;
    }
    qint64 bytesWritten;
    if(sendHex) bytesWritten = serial.write(array); //16进制字符串转为字节发送
    else bytesWritten = serial.write(array); //转为utf-8格式发送
    if (bytesWritten == -1) {
        qDebug() << "UART send failed!" << serial.error();
        return false;
    }

    if (!serial.flush()) { //确保数据立即发送出去，而不是停留在缓冲区
        qDebug() << "UART flush failed!" << serial.error();
        return false;
    }

    qDebug() << "UART sendded";
    return true;
}

bool Main::serialSend(QString text) {
    if(sendHex) return serialSendArray(hexTextToArray(text)); //16进制字符串转为字节发送
    else return serialSendArray(text.toUtf8()); //转为utf-8格式发送
}

bool Main::serialCommandString(QString text) {
    QByteArray arr;
    arr.append(0x01);
    arr.append("S(");
    arr.append(text.toUtf8());
    arr.append(")");
    return serialSendArray(arr);
}
bool Main::serialCommandPoint(double x, double y) {
    QByteArray arr;
    arr.append(0x01);
    arr.append("P(");
    arr.append(QByteArray::number(x, 'f', 3));
    arr.append(",");
    arr.append(QByteArray::number(y, 'f', 3));
    arr.append(")");
    return serialSendArray(arr);
}


QByteArray Main::hexTextToArray(QString hexText) {
    //可接受格式类似：AABBCC / AA BB CC

    QByteArray result;

    if (hexText.isEmpty()) {
        return result;
    }

    QString str;
    str.resize(hexText.size());
    int size = 0;
    for(int i = 0; i < hexText.size(); i++) {
        if((hexText[i] >= '0' && hexText[i] <= '9') || (hexText[i] >= 'a' && hexText[i] <= 'f') || (hexText[i] >= 'A' && hexText[i] <= 'F')) { //只有这些字符是合法的，不合法的都删掉
            str[size++] = hexText[i];
        }
    }

    if(size % 2 != 0) size--; //保证size是偶数

    for(int i = 0; i < size; i += 2) { //转换
        unsigned char res = 0;
        if(str[i] >= '0' && str[i] <= '9') res += str[i].cell() - '0';
        else if(str[i] >= 'a' && str[i] <= 'f') res += str[i].cell() - 'a' + 10;
        else if(str[i] >= 'A' && str[i] <= 'F') res += str[i].cell() - 'A' + 10;
        res <<= 4;
        if(str[i+1] >= '0' && str[i+1] <= '9') res += str[i+1].cell() - '0';
        else if(str[i+1] >= 'a' && str[i+1] <= 'f') res += str[i+1].cell() - 'a' + 10;
        else if(str[i+1] >= 'A' && str[i+1] <= 'F') res += str[i+1].cell() - 'A' + 10;
        result.append(res);
    }

    return result;
}

void Main::clearParseBuffer() {
    serialParseBuffer.clear();
    serialParseState = 0;
}
