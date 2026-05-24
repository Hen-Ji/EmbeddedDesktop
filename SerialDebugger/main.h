#ifndef MAIN_H
#define MAIN_H
#include <QSerialPort>
#include <QSerialPortInfo>

#include "../Main/pluginobject.h"

class Main : public PluginObject
{
    Q_OBJECT
    Q_INTERFACES(PluginInterface)
    Q_PLUGIN_METADATA(IID PluginInterface_iid FILE "pluginData.json")
    Q_DISABLE_COPY(Main)
    QML_ELEMENT

public:
    explicit Main(QQuickItem *parent = nullptr);
    ~Main() override;

    virtual PluginInterface* pluginCreate() override;
    virtual QObject* componentCreate(QQmlComponent *component) override;
    virtual void pluginOnLoad(QQmlEngine* engine) override;

    Q_INVOKABLE void activate();
    Q_INVOKABLE void hide();
    Q_INVOKABLE void unload();

    Q_INVOKABLE bool serialSearch();
    Q_INVOKABLE bool serialOpen(QVariantMap info);
    Q_INVOKABLE bool serialClose();
    Q_INVOKABLE bool serialSendArray(QByteArray array);
    Q_INVOKABLE bool serialSend(QString text);
    Q_INVOKABLE bool serialCommandString(QString text);
    Q_INVOKABLE bool serialCommandPoint(double x, double y);
    Q_INVOKABLE void clearParseBuffer();

signals:
    void emitSerialList();
    void emitSerialReceiveBuffer();
    void emitSerialParseBuffer();
    void emitLedColorList();
    void emitReceiveHex();
    void emitSendHex();
    void emitSerialOpened();
    void emitUseParse();

private:
    PLUGIN_REG_PROP(QStringList, serialList, getSerialList, setSerialList, emitSerialList) //串口列表
    PLUGIN_REG_PROP(QString, serialReceiveBuffer, getSerialReceiveBuffer, setSerialReceiveBuffer, emitSerialReceiveBuffer) //串口接收缓冲
    PLUGIN_REG_PROP(QString, serialParseBuffer, getSerialParseBuffer, setSerialParseBuffer, emitSerialParseBuffer) //串口数据解析后得到的缓冲
    PLUGIN_REG_PROP(QStringList, ledColorList, getLedColorList, setLedColorList, emitLedColorList) //串口数据解析后得到的模拟LED灯的颜色
    PLUGIN_REG_PROP(bool, receiveHex, getReceiveHex, setReceiveHex, emitReceiveHex) //是否接收16进制的数据
    PLUGIN_REG_PROP(bool, sendHex, getSendHex, setSendHex, emitSendHex) //是否发送16进制的数据
    PLUGIN_REG_PROP(bool, serialOpened, getSerialOpened, setSerialOpened, emitSerialOpened) //串口是否开启
    PLUGIN_REG_PROP(bool, useParse, getUseParse, setUseParse, emitUseParse) //是否解析串口指令数据

    QSerialPort serial;

    QByteArray hexTextToArray(QString hexText);
    QByteArray serialParseArr;
    int serialParseState;
};

#endif // MAIN_H
