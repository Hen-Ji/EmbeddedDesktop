#include "pluginobject.h"

PluginObject::PluginObject(QQuickItem *parent) : QQuickItem(parent) {}
PluginObject::~PluginObject() {}


QObject* PluginObject::componentCreate(QQmlComponent *component) {
    //return component->createWithInitialProperties({{"pluginInterface", QVariant::fromValue(this)}});
    return component->create();
}

PluginInterface* PluginObject::pluginCreate() {
    PluginObject* obj = new PluginObject();
    obj->pluginInfo.item = obj;
    return obj;
}

void PluginObject::pluginLoad(QQmlEngine* engine) {
    qDebug() << "plugin loading: " << pluginInfo.uid;

    QString path = pluginInfo.absolutePath.path()+"/qml/main.qml"; //主页面路径

    QQmlComponent *component = new QQmlComponent(engine, QUrl::fromLocalFile(path)); //new一个component
    if(component->isError()) {
        qDebug() << "plugin qml component load failed!" << component->errors();
        return;
    }

    QObject *object = componentCreate(component); //创建
    if(!object) {
        qDebug() << "window qml object load failed!" << component->errors();
        return;
    }

    item = qobject_cast<QQuickItem*>(object); //获取item
    isActive = false;

    pluginOnLoad(engine); //传递事件
}
void PluginObject::pluginUnload() {
    pluginOnUnload(); //传递事件

    if(item) item->deleteLater(); //释放qml页面
    item = nullptr;
    //pluginInfo.item->deleteLater(); //释放插件对象
    //pluginInfo.item = nullptr;
}
void PluginObject::pluginMount(const QList<QQuickItem*>& containerList) {
    item->setVisible(false); //默认隐藏

    if(pluginInfo.type.contains("backgroundLayer")) item->setParentItem(containerList[Layer::BackgroundLayer]);
    else if(pluginInfo.type.contains("bottomLayer")) item->setParentItem(containerList[Layer::BottomLayer]);
    else if(pluginInfo.type.contains("topLayer")) item->setParentItem(containerList[Layer::TopLayer]);
    else item->setParentItem(containerList[Layer::WindowLayer]); //默认显示在窗口层

    pluginOnMount(containerList); //传递事件
}

void PluginObject::pluginReceive(const PluginData &data) {
    pluginOnReceive(data); //传递事件
}

void PluginObject::pluginOnLoad(QQmlEngine* engine) {

}
void PluginObject::pluginOnUnload() {

}
void PluginObject::pluginOnMount(const QList<QQuickItem*>& containerList) {

}
void PluginObject::pluginOnReceive(const PluginData &data) {

}

void PluginObject::pluginActivate() {
    QQuickItem* last = item->parentItem()->childItems().last();
    if(item != last) item->stackAfter(last); //放在最上层显示
    isActive = true;
}
void PluginObject::pluginInactivate() {
    isActive = false;
}
void PluginObject::pluginShow() {
    item->setVisible(true); //显示
}
void PluginObject::pluginHide() {
    item->setVisible(false); //隐藏
}
void PluginObject::pluginTransmit(const QString& dest, const QVariantMap& message) {
    PluginData data;
    data.from = pluginInfo.name;
    data.fromPid = pluginInfo.pid;
    data.dest.append(dest);
    data.data = message;
    emit pluginTransmit(data);
}
void PluginObject::pluginTransmit(const QString& dest, const QString& key, const bool& val) {
    PluginData data;
    data.from = pluginInfo.name;
    data.fromPid = pluginInfo.pid;
    data.dest.append(dest);
    data.data[key] = val;
    emit pluginTransmit(data);
}
void PluginObject::pluginTransmit(const QString& dest, const QString& key, const int& val) {
    PluginData data;
    data.from = pluginInfo.name;
    data.fromPid = pluginInfo.pid;
    data.dest.append(dest);
    data.data[key] = val;
    emit pluginTransmit(data);
}
void PluginObject::pluginTransmit(const QString& dest, const QString& key, const QString& val) {
    PluginData data;
    data.from = pluginInfo.name;
    data.fromPid = pluginInfo.pid;
    data.dest.append(dest);
    data.data[key] = val;
    emit pluginTransmit(data);
}
void PluginObject::pluginTransmit(const QString& dest, const QString& key, const char* val) {
    PluginData data;
    data.from = pluginInfo.name;
    data.fromPid = pluginInfo.pid;
    data.dest.append(dest);
    data.data[key] = val;
    emit pluginTransmit(data);
}
void PluginObject::pluginTransmit(const QString& dest, const QString& key, const QStringList& val) {
    PluginData data;
    data.from = pluginInfo.name;
    data.fromPid = pluginInfo.pid;
    data.dest.append(dest);
    data.data[key] = val;
    emit pluginTransmit(data);
}
void PluginObject::pluginTransmit(const int& destPid, const QVariantMap& message) {
    PluginData data;
    data.from = pluginInfo.name;
    data.fromPid = pluginInfo.pid;
    data.destPid.append(destPid);
    data.data = message;
    emit pluginTransmit(data);
}
void PluginObject::pluginTransmit(const int& destPid, const QString& key, const bool& val) {
    PluginData data;
    data.from = pluginInfo.name;
    data.fromPid = pluginInfo.pid;
    data.destPid.append(destPid);
    data.data[key] = val;
    emit pluginTransmit(data);
}
void PluginObject::pluginTransmit(const int& destPid, const QString& key, const int& val) {
    PluginData data;
    data.from = pluginInfo.name;
    data.fromPid = pluginInfo.pid;
    data.destPid.append(destPid);
    data.data[key] = val;
    emit pluginTransmit(data);
}
void PluginObject::pluginTransmit(const int& destPid, const QString& key, const QString& val) {
    PluginData data;
    data.from = pluginInfo.name;
    data.fromPid = pluginInfo.pid;
    data.destPid.append(destPid);
    data.data[key] = val;
    emit pluginTransmit(data);
}
void PluginObject::pluginTransmit(const int& destPid, const QString& key, const char* val) {
    PluginData data;
    data.from = pluginInfo.name;
    data.fromPid = pluginInfo.pid;
    data.destPid.append(destPid);
    data.data[key] = val;
    emit pluginTransmit(data);
}
void PluginObject::pluginTransmit(const int& destPid, const QString& key, const QStringList& val) {
    PluginData data;
    data.from = pluginInfo.name;
    data.fromPid = pluginInfo.pid;
    data.destPid.append(destPid);
    data.data[key] = val;
    emit pluginTransmit(data);
}

void PluginObject::pluginToActivate() {
    pluginTransmit("System", "pluginActivate", pluginInfo.pid);
}
void PluginObject::pluginToInactivate() {
    pluginTransmit("System", "pluginInactivate", pluginInfo.pid);
}
void PluginObject::pluginToShow() {
    pluginTransmit("System", "pluginShow", pluginInfo.pid);
}
void PluginObject::pluginToHide() {
    pluginTransmit("System", "pluginHide", pluginInfo.pid);
}
void PluginObject::pluginToUnload() {
    pluginTransmit("System", "pluginUnload", pluginInfo.pid);
}

void PluginObject::pluginEventListen(size_t type) {
    if(type == ListenType::PluginListChanged) pluginTransmit("System", "pluginListenRequest", "pluginListChanged");
    else if(type == ListenType::ShowingPluginListChanged) pluginTransmit("System", "pluginListenRequest", "showingPluginListChanged");
    else if(type == ListenType::ActivatedPluginChanged) pluginTransmit("System", "pluginListenRequest", "activatedPluginChanged");
}
void PluginObject::pluginEventUnlisten(size_t type) {
    if(type == ListenType::PluginListChanged) pluginTransmit("System", "pluginUnlistenRequest", "pluginListChanged");
    else if(type == ListenType::ShowingPluginListChanged) pluginTransmit("System", "pluginUnlistenRequest", "showingPluginListChanged");
    else if(type == ListenType::ActivatedPluginChanged) pluginTransmit("System", "pluginUnlistenRequest", "activatedPluginChanged");
}
