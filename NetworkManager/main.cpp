#include "main.h"

QVariantMap ConnmanAgent::RequestInput(const QDBusObjectPath &service, const QVariantMap &fields) {
    qDebug() << "RequestInput from" << service.path();
    qDebug() << fields;

    QVariantMap reply;
    reply["Passphrase"] = currentPassphrase;
    currentPassphrase.clear();

    return reply;
}
void ConnmanAgent::Release() {
    qDebug() << "Agent released";
}
void ConnmanAgent::Cancel() {
    qDebug() << "Request cancelled";
}
void ConnmanAgent::ReportError(const QDBusObjectPath &service, const QString &error) {
    qDebug() << "Agent Error:" << error;
}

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

void AgentThread::run() {

    agent = new ConnmanAgent(); //注册agent
    QDBusConnection::systemBus().registerObject(
        "/agent",
        agent,
        QDBusConnection::ExportAllSlots
        );

    while(!isStop) {
        QThread::msleep(10);
        QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
    }
}

void AgentThread::setPassphrase(QString str) {
    agent->currentPassphrase = str;
}

void Main::pluginOnLoad(QQmlEngine* engine) {
    //bus = QDBusConnection::systemBus(); //连接system DBus
    manager = new QDBusInterface( //创建管理器接口
        "net.connman", //服务名
        "/", //对象路径
        "net.connman.Manager", //接口
        QDBusConnection::systemBus() //所在总线
    );

    wifiTech = new QDBusInterface( //创建wifi技术对象接口
        "net.connman",
        "/net/connman/technology/wifi",
        "net.connman.Technology",
        QDBusConnection::systemBus()
    );
    
    QDBusConnection::systemBus().connect( //监听ServicesChanged
        "net.connman",                    
        "/",                              
        "net.connman.Manager",            
        "ServicesChanged",                
        this,
        SLOT(onWifiServicesChanged(QDBusMessage))
    );

    agentThread = new AgentThread();
    //connect(this, &Main::emitWifiSetPassphrase, agentThread, &AgentThread::setPassphrase);
    agentThread->start();

    //QThread::msleep(300);
    //qDebug() << manager->call("UnregisterAgent", QDBusObjectPath("/agent"));
    QThread::msleep(100);
    qDebug() << "agent registerAgent...";
    qDebug() << manager->call("RegisterAgent", QDBusObjectPath("/agent"));
    qDebug() << "done";

    setWifiOpened(false);
    setWifiServiceList(QVariantList());
    setWifiConnectedService(QVariantMap());
    setHotspotService(QVariantMap());

    wifiGetProperties();

}

void Main::pluginOnUnload() {
    qDebug() << "agent unregisterAgent...";
    qDebug() << manager->call("UnregisterAgent", QDBusObjectPath("/agent"));
    qDebug() << "done";
    agentThread->setStop();
    agentThread->quit();
    agentThread->wait();
    agentThread->deleteLater();
    QDBusConnection::systemBus().disconnect(
        "net.connman",
        "/",
        "net.connman.Manager",
        "ServicesChanged",
        this,
        SLOT(onWifiServicesChanged(QDBusMessage))
    );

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
bool Main::wifiOpen() {
    qDebug() << "wifi open...";
    QDBusMessage msg = wifiTech->call("SetProperty", "Powered", QVariant::fromValue(QDBusVariant(true))); //打开wifi
    if(msg.type() == QDBusMessage::ErrorMessage) {
        qDebug() << "error occurred:" << msg.errorName() << msg.errorMessage();
        return false;
    }
    qDebug() << "done";
    setWifiOpened(true);
    return true;
}
bool Main::wifiClose() {
    qDebug() << "wifi close...";
    QDBusMessage msg = wifiTech->call("SetProperty", "Powered", QVariant::fromValue(QDBusVariant(false))); //关闭wifi
    if(msg.type() == QDBusMessage::ErrorMessage) {
        qDebug() << "error occurred:" << msg.errorName() << msg.errorMessage();
        return false;
    }
    qDebug() << "done";
    setWifiOpened(false);
    setWifiServiceList({});
    setWifiConnectedService({});

    return true;
}
bool Main::wifiScan() {
    qDebug() << "wifi scan...";
    QDBusMessage msg = wifiTech->call("Scan"); //扫描wifi
    if(msg.type() == QDBusMessage::ErrorMessage) {
        qDebug() << "error occurred:" << msg.errorName() << msg.errorMessage();
        return false;
    }
    qDebug() << "done";

    //QThread::msleep(200); //延时一会再获取
    //return wifiGetServices();
    return true;
    
}
bool Main::wifiConnect(QString path) {
    qDebug() << "wifi connect...";
    QDBusInterface service(
        "net.connman",
        path,
        "net.connman.Service",
        QDBusConnection::systemBus());

    QDBusMessage msg = service.call("Connect"); // 连接wifi
    if(msg.type() == QDBusMessage::ErrorMessage) {
        qDebug() << "error occurred:" << msg.errorName() << msg.errorMessage();
        return false;
    }
    qDebug() << "done";

    return true;
}

bool Main::wifiDisconnect(QString path) {
    qDebug() << "wifi disconnect...";
    QDBusInterface service(
        "net.connman",
        path,
        "net.connman.Service",
        QDBusConnection::systemBus());

    QDBusMessage msg = service.call("Disconnect"); // 断开wifi
    if(msg.type() == QDBusMessage::ErrorMessage) {
        qDebug() << "error occurred:" << msg.errorName() << msg.errorMessage();
        return false;
    }
    qDebug() << "done";

    return true;
}
bool Main::wifiEnableAutoConnect(QString path) {
    qDebug() << "wifi enable autoconnect...";
    QDBusInterface service(
        "net.connman",
        path,
        "net.connman.Service",
        QDBusConnection::systemBus());
    
    QDBusMessage msg = service.call("SetProperty", "AutoConnect", QVariant::fromValue(QDBusVariant(true))); // 设置自动连接
    if(msg.type() == QDBusMessage::ErrorMessage) {
        qDebug() << "error occurred:" << msg.errorName() << msg.errorMessage();
        return false;
    }
    qDebug() << "done";
    
    return true;
}
bool Main::wifiDisableAutoConnect(QString path) {
    qDebug() << "wifi disable autoconnect...";
    QDBusInterface service(
        "net.connman",
        path,
        "net.connman.Service",
        QDBusConnection::systemBus());
    
    QDBusMessage msg = service.call("SetProperty", "AutoConnect", QVariant::fromValue(QDBusVariant(false))); // 取消自动连接
    if(msg.type() == QDBusMessage::ErrorMessage) {
        qDebug() << "error occurred:" << msg.errorName() << msg.errorMessage();
        return false;
    }
    qDebug() << "done";
    
    return true;
}

bool Main::wifiRemove(QString path) {
    qDebug() << "wifi remove...";
    QDBusInterface service(
        "net.connman",
        path,
        "net.connman.Service",
        QDBusConnection::systemBus());

    QDBusMessage msg = service.call("Remove"); // 连接wifi
    if(msg.type() == QDBusMessage::ErrorMessage) {
        qDebug() << "error occurred:" << msg.errorName() << msg.errorMessage();
        return false;
    }
    qDebug() << "done";
    qDebug() << msg;

    return true;
}

bool Main::wifiGetProperties() {
    qDebug() << "wifi get properties...";
    QDBusMessage msg = wifiTech->call("GetProperties");
    if(msg.type() == QDBusMessage::ErrorMessage) {
        qDebug() << "error occurred:" << msg.errorName() << msg.errorMessage();
        return false;
    }
    qDebug() << "done";
    qDebug() << msg;

    const QDBusArgument arg = msg.arguments().takeFirst().value<QDBusArgument>();
    QVariantMap map;
    arg >> map;
    setWifiOpened(map["Powered"].toBool()); //wifi是否打开
    setHotspotOpened(map["Tethering"].toBool()); //热点是否打开

    if(hotspotOpened) {
        hotspotService["name"] = map["TetheringIdentifier"].toString();
        hotspotService["password"] = map["TetheringPassphrase"].toString();
        hotspotService["band"] = map["TetheringFreq"].toInt();
    }
    else {
        setHotspotService(QVariantMap());
    }

    return true;
}

bool Main::wifiGetServices() {
    qDebug() << "wifi get services...";
    QDBusMessage msg = manager->call("GetServices"); //获取扫描结果
    if(msg.type() == QDBusMessage::ErrorMessage) {
        qDebug() << "error occurred:" << msg.errorName() << msg.errorMessage();
        return false;
    }
    qDebug() << "done";

    QVariantList list;

    const QDBusArgument arg = msg.arguments().takeFirst().value<QDBusArgument>(); //一定要是const，否则无法打开结构体
    arg.beginArray();
    while(!arg.atEnd()) {
        arg.beginStructure();
        QDBusObjectPath path;
        QVariantMap map;
        arg >> path >> map;
        arg.endStructure();

        if(map["Type"].toString() != "wifi") continue; //只接受wifi
        
        QVariantMap res = wifiParseServiceProperties(map);
        res["path"] = path.path(); //对象路径
        list.append(res);

        QString state = res["state"].toString();
        if(wifiConnectedService.contains("path") && res["path"].toString() == wifiConnectedService["path"].toString()) { //记录在连接的wifi中
            if(state != "ready" && state != "online") { //wifi断开
                wifiConnectedService.clear();
            }
        }
        else { //未记录在连接的wifi中
            if(state == "ready" || state == "online") { //wifi已经连接
                wifiConnectedService = res;
            }
        }
    }
    arg.endStructure();
    arg.endArray();

    if(!wifiConnectedService.isEmpty()) {
        bool found = false; //判断wifi是否仍有连接，防止前面的遍历没有遍历到此wifi
        for(int i = 0; i < list.size(); i++) {
            if(list[i].toMap()["path"].toString() == wifiConnectedService["path"].toString()) {
                found = true;
                break;
            }
        }
        if(!found) {
            wifiConnectedService.clear();
        }
    }

    setWifiServiceList(list);
    emit emitWifiConnectedService();
    return true;
}

QVariantMap Main::wifiGetServiceProperties(QString path) {
    //qDebug() << "wifi service get properties...";
    QDBusInterface service(
        "net.connman",
        path,
        "net.connman.Service",
        QDBusConnection::systemBus());

    QDBusMessage msg = service.call("GetProperties"); // 获取属性
    if(msg.type() == QDBusMessage::ErrorMessage) {
        qDebug() << "error occurred:" << msg.errorName() << msg.errorMessage();
        return QVariantMap();
    }
    //qDebug() << "done";
    //qDebug() << msg;
    const QDBusArgument arg = msg.arguments().takeFirst().value<QDBusArgument>(); //一定要是const，否则无法打开结构体
    QVariantMap map;
    arg >> map;
    
    QVariantMap res = wifiParseServiceProperties(map);
    res["path"] = path; //对象路径
    
    bool found = false; //放入list中
    for(int i = 0; i < wifiServiceList.size(); i++) {
        if(wifiServiceList[i].toMap()["path"].toString() == path) {
            wifiServiceList[i] = res;
            found = true;
            break;
        }
    }
    if(!found) {
        wifiServiceList.append(res);
    }

    QString state = res["state"].toString();
    if(wifiConnectedService.contains("path") && res["path"].toString() == wifiConnectedService["path"].toString()) { //记录在连接的wifi中
        if(state != "ready" && state != "online") { //wifi断开
            wifiConnectedService.clear();
        }
    }
    else { //未记录在连接的wifi中
        if(state == "ready" || state == "online") { //wifi已经连接
            wifiConnectedService = res;
        }
    }

    emit emitWifiServiceList();
    emit emitWifiConnectedService();

    return res;
}


bool Main::wifiSetPassphrase(QString path, QString passphrase) {
    // qDebug() << "wifi service set passphrase...";
    // QDBusInterface service(
    //     "net.connman",
    //     path,
    //     "net.connman.Service",
    //     QDBusConnection::systemBus());

    // QDBusMessage msg = service.call("SetProperty", "Passphrase", QVariant::fromValue(QDBusVariant(passphrase)));
    // if(msg.type() == QDBusMessage::ErrorMessage) {
    //     qDebug() << "error occurred:" << msg.errorName() << msg.errorMessage();
    //     return false;
    // }
    // qDebug() << "done";
    // return true;

    //emit emitWifiSetPassphrase(passphrase); //发送密码给agent
    agentThread->setPassphrase(passphrase);
    QThread::msleep(10);
    return true;
}

QVariantMap Main::wifiParseServiceProperties(QVariantMap map) {
    QVariantMap res;
    //res["path"] = path; //对象路径
    res["name"] = map["Name"].toString(); //wifi名称
    res["strength"] = map["Strength"].toInt(); //wifi强度
    res["autoConnect"] = map["AutoConnect"].toBool(); //是否自动连接
    res["favorite"] = map["Favorite"].toBool(); //是否保存了密码
    res["state"] = map["State"].toString(); //wifi状态
    res["passphrase"] = map["Passphrase"].toString(); //wifi密码
    res["security"] = map["Security"].toStringList(); //wifi安全性（存在psk表示需要密码）

    QVariantMap ipv4, ipv4Map;
    QDBusArgument arg = map["IPv4"].value<QDBusArgument>();
    arg >> ipv4Map;
    ipv4["address"] = ipv4Map["Address"].toString();
    ipv4["mask"] = ipv4Map["NetMask"].toString();
    ipv4["gateway"] = ipv4Map["Gateway"].toString();
    ipv4["method"] = ipv4Map["Method"].toString();
    res["ipv4"] = ipv4;

    QVariantMap ipv6, ipv6Map;
    QDBusArgument arg2 = map["IPv6"].value<QDBusArgument>();
    arg2 >> ipv6Map;
    ipv6["address"] = ipv6Map["Address"].toString();
    ipv6["gateway"] = ipv6Map["Gateway"].toString();
    ipv6["method"] = ipv6Map["Method"].toString();
    res["ipv6"] = ipv6;

    return res;
}

void Main::onWifiServicesChanged(QDBusMessage msg) {
    //qDebug() << "received ServicesChanged...";
    // qDebug() << msg;
    // const QDBusArgument arg = msg.arguments().takeFirst().value<QDBusArgument>(); //一定要是const，否则无法打开结构体
    // arg.beginArray();
    // while(!arg.atEnd()) {
    //     arg.beginStructure();
    //     QDBusObjectPath path;
    //     QVariantMap map;
    //     arg >> path >> map;
    //     arg.endStructure();
        
    //     if(map["Type"].toString() != "wifi") continue; //只接受wifi

    //     QVariantMap res = wifiParseServiceProperties(map);
    //     res["path"] = path.path(); //对象路径
        
    //     bool found = false; //放入list中
    //     for(int i = 0; i < wifiServiceList.size(); i++) {
    //         if(wifiServiceList[i].toMap()["path"].toString() == res["path"].toString()) {
    //             wifiServiceList[i] = res;
    //             found = true;
    //             break;
    //         }
    //     }
    //     if(!found) {
    //         wifiServiceList.append(res);
    //     }
        
    //     QString state = res["state"].toString();
    //     if(wifiConnectedService.contains("path") && res["path"].toString() == wifiConnectedService["path"].toString()) { //记录在连接的wifi中
    //         if(state != "ready" && state != "online") { //wifi断开
    //             wifiConnectedService.clear();
    //         }
    //     }
    //     else { //未记录在连接的wifi中
    //         if(state == "ready" || state == "online") { //wifi已经连接
    //             wifiConnectedService = res;
    //         }
    //     }
    // }
    // arg.endArray();
    
    // const QDBusArgument arg2 = msg.arguments().at(1).value<QDBusArgument>(); //第二个参数为需要删除的服务
    // arg2.beginArray();
    // while(!arg2.atEnd()) {
    //     QDBusObjectPath path;
    //     arg2 >> path;
    //     QString str = path.path();

    //     for(int i = 0; i < wifiServiceList.size(); i++) { //从list中删除
    //         if(wifiServiceList[i].toMap()["path"].toString() == str) {
    //             wifiServiceList.remove(i);
    //             break;
    //         }
    //     }

    //     if(wifiConnectedService.contains("path") && str == wifiConnectedService["path"].toString()) { //从记录中删除
    //         wifiConnectedService.clear();
    //     }
    // }
    // arg2.endArray();

    // emit emitWifiServiceList();
    // emit emitWifiConnectedService();
    //qDebug() << "done";
}


bool Main::hotspotOpen() {
    qDebug() << "hotspot open...";
    QDBusMessage msg = wifiTech->call("SetProperty", "Tethering", QVariant::fromValue(QDBusVariant(true))); //打开hotspot
    if(msg.type() == QDBusMessage::ErrorMessage) {
        qDebug() << "error occurred:" << msg.errorName() << msg.errorMessage();
        return false;
    }
    qDebug() << "done";
    setHotspotOpened(true);
    return true;
}

bool Main::hotspotClose(){
    qDebug() << "hotspot close...";
    QDBusMessage msg = wifiTech->call("SetProperty", "Tethering", QVariant::fromValue(QDBusVariant(false))); //关闭hotspot
    if(msg.type() == QDBusMessage::ErrorMessage) {
        qDebug() << "error occurred:" << msg.errorName() << msg.errorMessage();
        return false;
    }
    qDebug() << "done";
    setHotspotOpened(false);
    return true;
}

bool Main::hotspotSetName(QString name){
    qDebug() << "hotspot set name...";
    QDBusMessage msg = wifiTech->call("SetProperty", "TetheringIdentifier", QVariant::fromValue(QDBusVariant(name))); //设置热点名称
    if(msg.type() == QDBusMessage::ErrorMessage) {
        qDebug() << "error occurred:" << msg.errorName() << msg.errorMessage();
        return false;
    }
    qDebug() << "done";
    return true;
}

bool Main::hotspotSetPassword(QString pwd){
    qDebug() << "hotspot set password...";
    QDBusMessage msg = wifiTech->call("SetProperty", "TetheringPassphrase", QVariant::fromValue(QDBusVariant(pwd))); //设置热点密码
    if(msg.type() == QDBusMessage::ErrorMessage) {
        qDebug() << "error occurred:" << msg.errorName() << msg.errorMessage();
        return false;
    }
    qDebug() << "done";
    return true;
}

bool Main::hotspotGetProperties() {
    return wifiGetProperties();
}
