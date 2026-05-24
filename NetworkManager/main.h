#ifndef MAIN_H
#define MAIN_H

#include "../Main/pluginobject.h"
#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusMessage>
#include <QDBusReply>
#include <QDBusArgument>
#include <QDBusAbstractAdaptor>
#include <QThread>

struct ConnmanServiceStruct {
    QDBusObjectPath path;
    QVariantMap map;
};

class ConnmanAgent : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "net.connman.Agent")

public:
    QString currentPassphrase;
    explicit ConnmanAgent(QObject *parent = nullptr) : QObject(parent) { currentPassphrase.clear(); }


public slots:
    QVariantMap RequestInput(const QDBusObjectPath &service, const QVariantMap &fields);
    void Release();
    void Cancel();
    void ReportError(const QDBusObjectPath &service, const QString &error);
};


class AgentThread : public QThread
{
    Q_OBJECT
public:
    AgentThread() { isStop = false;}

    void run();
    void setStop() {isStop = true;}

public slots:
    void setPassphrase(QString str);
private:
    ConnmanAgent* agent;
    bool isStop;
};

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
    virtual void pluginOnUnload() override;

    Q_INVOKABLE void activate();
    Q_INVOKABLE void hide();
    Q_INVOKABLE void unload();

    Q_INVOKABLE bool wifiOpen();
    Q_INVOKABLE bool wifiClose();
    Q_INVOKABLE bool wifiScan();
    Q_INVOKABLE bool wifiConnect(QString path);
    Q_INVOKABLE bool wifiDisconnect(QString path);
    Q_INVOKABLE bool wifiRemove(QString path);
    Q_INVOKABLE bool wifiEnableAutoConnect(QString path);
    Q_INVOKABLE bool wifiDisableAutoConnect(QString path);
    Q_INVOKABLE bool wifiGetServices();
    Q_INVOKABLE bool wifiGetProperties();
    Q_INVOKABLE bool wifiSetPassphrase(QString path, QString passphrase);
    Q_INVOKABLE QVariantMap wifiGetServiceProperties(QString path);

    Q_INVOKABLE bool hotspotOpen();
    Q_INVOKABLE bool hotspotClose();
    Q_INVOKABLE bool hotspotSetName(QString name);
    Q_INVOKABLE bool hotspotSetPassword(QString pwd);
    Q_INVOKABLE bool hotspotGetProperties();

signals:
    void emitWifiServiceList();
    void emitWifiConnectedService();
    void emitWifiOpened();
    void emitWifiSetPassphrase(QString passphrase);

    void emitHotspotOpened();
    void emitHotspotService();

private:
    PLUGIN_REG_PROP(QVariantList, wifiServiceList, getWifiServiceList, setWifiServiceList, emitWifiServiceList) //找到的wifi列表
    PLUGIN_REG_PROP(QVariantMap, wifiConnectedService, getWifiConnectedService, setWifiConnectedService, emitWifiConnectedService) //连接的wifi，为空表示没有连接
    PLUGIN_REG_PROP(bool, wifiOpened, getWifiOpened, setWifiOpened, emitWifiOpened) //wifi是否打开
    PLUGIN_REG_PROP(bool, hotspotOpened, getHotspotOpened, setHotspotOpened, emitHotspotOpened) //热点是否打开
    PLUGIN_REG_PROP(QVariantMap, hotspotService, getHotspotService, setHotspotService, emitHotspotService) //热点服务

    QDBusInterface* manager;
    QDBusInterface* wifiTech;
    QObject agentObj;
    AgentThread* agentThread;

    QVariantMap wifiParseServiceProperties(QVariantMap map);

public slots:
    void onWifiServicesChanged(QDBusMessage msg);
};

#endif // MAIN_H
