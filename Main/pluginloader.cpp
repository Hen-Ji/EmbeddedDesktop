#include "pluginloader.h"
#include <QTimer>
#include <QDir>
#include <QJsonObject> //解析json的头文件
#include <QJsonParseError> //解析json的头文件
#include <QJsonDocument> //解析json的头文件
#include <QJsonArray> //解析json的头文件

PluginLoader::PluginLoader(QQuickItem *parent)
    : QQuickItem(parent)
{

}

PluginLoader::~PluginLoader() {

}

double PluginLoader::getProgress() {
    return progress;
}
QString PluginLoader::getDetailText() {
    return detailText;
}
bool PluginLoader::getCloseState() {
    return closeState;
}

void PluginLoader::setProgress(double val) {
    progress = val;
    emit progressChanged();
}
void PluginLoader::setDetailText(QString val) {
    detailText = val;
    emit detailTextChanged();
}
void PluginLoader::setCloseState(bool val) {
    closeState = val;
    emit closeStateChanged();
}

void PluginLoader::init(QQmlEngine* engine, const QList<QQuickItem*>& containerList, PluginManager *manager) {
    this->engine = engine;
    this->containerList = &containerList;
    this->manager = manager;

    QQmlComponent *component = new QQmlComponent(engine, QUrl::fromLocalFile("qml/pluginloader.qml")); //new一个component
    if(!component->isError()) {
        QObject *object = component->createWithInitialProperties({{"loaderInterface", QVariant::fromValue(this)}}); //创建
        QQuickItem* item = qobject_cast<QQuickItem*>(object); //获取item
        if(item) item->setParentItem(containerList[0]); //设置parent
    }

    setProgress(0);
    setDetailText("初始化EmbeddedDesktop");
    listenList.resize(ListenType::MaxSize); //初始化监听列表
    listenStrList[ListenType::PluginListChanged] = "pluginListChanged";
    listenStrList[ListenType::ActivatedPluginChanged] = "activatedPluginChanged";
    listenStrList[ListenType::ShowingPluginListChanged] = "showingPluginListChanged";
    activatedPlugin = nullptr;
    showingPluginList.clear();
}

void PluginLoader::load() {
    //获取插件配置信息
    QByteArray pluginConfigArray;
    QString pluginPath(QCoreApplication::applicationDirPath() + "/plugin");
    QDir pluginDir(pluginPath);
    QFile pluginConfigFile(pluginPath + "/pluginConfig.json"); //插件配置json文件地址

    if(!pluginDir.exists()) { //不存在文件夹就创建一个
        pluginDir.mkpath(".");
    }

    if(pluginConfigFile.open(QIODevice::ReadWrite | QIODevice::Text)) //没有文件就创建一个
    {
        pluginConfigFile.close();
    }
    if(pluginConfigFile.open(QIODevice::ReadOnly)) //以只读方式打开文件
    {
        pluginConfigArray = pluginConfigFile.readAll(); //获取字符串
        pluginConfigFile.close(); //关闭文件
    }

    QJsonDocument jsonDoc(QJsonDocument::fromJson(pluginConfigArray)); //获取json
    QJsonObject pluginConfig = jsonDoc.object(); //转为JsonObject

    QJsonArray autostartList = pluginConfig["autostart"].toArray(); //自启动插件列表
    for(int i = 0; i < autostartList.size(); i++) { //加载其中的每个插件
        manager->pluginInit(manager->pluginFindPath(autostartList[i].toString()));
    }

    int size = manager->pluginListSize;
    PluginNode* node = manager->pluginList.next;
    for(int i = 0; i < size; i++) {
        setDetailText("加载插件: " + node->interface->pluginInfo.name);
        setProgress((double)(i+1) / (size+1));
        QCoreApplication::processEvents(QEventLoop::AllEvents, 100); //强制绘制
        node->interface->pluginLoad(engine);
        node->interface->pluginMount(*containerList);
        node = node->next;
    }


    setDetailText("正在启动EmbeddedDesktop..."); //初始化完成
    setProgress(1);
    setCloseState(true);

    QCoreApplication::processEvents(QEventLoop::AllEvents, 100); //强制绘制

    node = manager->pluginList.next;
    while(node) { //逐个显示插件
        node->interface->pluginShow();
        node = node->next;
    }

    PluginData data;
    data.from = "Main";
    data.data["inited"] = true;
    node = manager->pluginList.next;
    while(node) {
        data.destPid.append(node->interface->pluginInfo.pid);
        node = node->next;
    }
    manager->transmit(data); //发送初始化完成信号
}


void PluginLoader::receiveService(const PluginData &data) {
    const QVariantMap &obj = data.data;
    qDebug() << "System: received:" << data.data;

    if(obj.contains("exit") && obj["exit"] == true) { //退出
        exit(0);
    }

    if(obj.contains("pluginLoad")) { //打开应用（加载插件）
        QString name = obj["pluginLoad"].toString();
        PluginNode* node = manager->pluginLoad(manager->pluginFindPath(name));
        if(node) {
            if(activatedPlugin) activatedPlugin->pluginInactivate(); //取消其他插件的焦点
            activatedPlugin = node->interface; //记录焦点
            showingPluginList.append(activatedPlugin); //记录显示状态

            transmitLoaddedPlugin(activatedPlugin);
            transmitShownPlugin(activatedPlugin);
            transmitActivatedPlugin();
        }
    }

    if(obj.contains("pluginUnload")) { //关闭应用（卸载插件）
        int pid = obj["pluginUnload"].toInt();
        QString name = manager->pluginIdHash[pid]->interface->pluginInfo.name;
        QString path = manager->pluginIdHash[pid]->interface->pluginInfo.absolutePath.path();

        if(activatedPlugin && activatedPlugin->pluginInfo.pid == pid) activatedPlugin = nullptr; //取消焦点
        if(manager->pluginUnload(pid)) { //卸载
            for(int i = 0; i < ListenType::MaxSize; i++) {
                listenList[i].removeOne(pid); //找到正在监听的事件并移除
            }
            for(int i = 0; i < showingPluginList.size(); i++) {
                if(showingPluginList[i]->pluginInfo.pid == pid) {
                    showingPluginList.remove(i); //从正在显示的插件列表中移除
                    break;
                }
            }

            transmitActivatedPlugin();
            transmitUnloaddedPlugin(pid, name, path);
        }
    }

    if(obj.contains("pluginShow")) { //显示应用
        PluginInterface *plugin = manager->pluginIdHash[obj["pluginShow"].toInt()]->interface;  //获取此插件
        if(activatedPlugin && activatedPlugin != plugin) activatedPlugin->pluginInactivate(); //取消其他插件的焦点
        activatedPlugin = plugin;
        activatedPlugin->pluginShow(); //显示
        activatedPlugin->pluginActivate(); //获取焦点
        if(!showingPluginList.contains(plugin)) showingPluginList.append(plugin); //放入显示列表

        transmitShownPlugin(plugin);
        transmitActivatedPlugin();
    }

    if(obj.contains("pluginHide")) { //隐藏应用
        PluginInterface *plugin = manager->pluginIdHash[obj["pluginHide"].toInt()]->interface;  //获取此插件
        if(plugin == activatedPlugin) activatedPlugin = nullptr;
        plugin->pluginInactivate(); //失去焦点
        plugin->pluginHide(); //隐藏
        showingPluginList.removeOne(plugin); //从列表中移除

        transmitHiddenPlugin(plugin);
        transmitActivatedPlugin();
    }

    if(obj.contains("pluginActivate")) { //应用回到前台(获取焦点)
        PluginInterface *plugin = manager->pluginIdHash[obj["pluginActivate"].toInt()]->interface;  //获取此插件
        if(activatedPlugin && activatedPlugin != plugin) activatedPlugin->pluginInactivate(); //取消其他插件的焦点
        activatedPlugin = plugin;
        activatedPlugin->pluginActivate(); //获取焦点

        transmitActivatedPlugin();
    }

    if(obj.contains("pluginInactivate")) { //应用回到后台（失去焦点）
        PluginInterface *plugin = manager->pluginIdHash[obj["pluginInactivate"].toInt()]->interface;  //获取此插件
        if(plugin == activatedPlugin) activatedPlugin = nullptr;
        plugin->pluginInactivate(); //失去焦点

        transmitActivatedPlugin();
    }

    if(obj.contains("pluginListenRequest")) { //需要监听某些事件
        QString str = obj["pluginListenRequest"].toString();
        for(int i = 0; i < ListenType::MaxSize; i++) {
            if(str == listenStrList[i]) {
                if(!listenList[i].contains(data.fromPid)) listenList[i].append(data.fromPid); //找到需要监听的事件，放入监听列表
                break;
            }
        }
    }

    if(obj.contains("pluginUnlistenRequest")) { //需要取消监听某些事件
        QString str = obj["pluginUnlistenRequest"].toString();
        for(int i = 0; i < ListenType::MaxSize; i++) {
            if(str == listenStrList[i]) { //找到需要取消监听的事件
                listenList[i].removeOne(data.fromPid); //移除
                break;
            }
        }
    }

    if(obj.contains("getPluginList")) { //获取加载的插件列表
        transmitPluginList(data.fromPid);
    }
    if(obj.contains("getShowingPluginList")) { //获取显示的插件列表
        transmitShowingPluginList(data.fromPid);
    }
    if(obj.contains("getActivatedPlugin")) { //获取得到焦点的插件
        transmitActivatedPlugin(data.fromPid);
    }
}


void PluginLoader::transmitPluginList(int pid) {
    //if(listenList[ListenType::PluginListChanged].empty()) return;

    QVariantList list;
    PluginNode* node = manager->pluginList.next;
    while(node) { //生成列表
        QVariantMap map;
        map["pid"] = node->interface->pluginInfo.pid;
        map["name"] = node->interface->pluginInfo.name;
        map["path"] = node->interface->pluginInfo.absolutePath.path();
        list.append(map);
        node = node->next;
    }

    PluginData data;
    data.from = "System";
    if(pid == -1) data.destPid = listenList[ListenType::PluginListChanged];
    else data.destPid.append(pid);
    data.data["pluginList"] = list;
    manager->transmit(data);  //发送
}

void PluginLoader::transmitShowingPluginList(int pid) {
    //if(listenList[ListenType::ShowingPluginListChanged].empty()) return;

    QVariantList list;
    for(auto &plugin : showingPluginList) { //生成列表
        QVariantMap map;
        map["pid"] = plugin->pluginInfo.pid;
        map["name"] = plugin->pluginInfo.name;
        map["path"] = plugin->pluginInfo.absolutePath.path();
        list.append(map);
    }

    PluginData data;
    data.from = "System";
    if(pid == -1) data.destPid = listenList[ListenType::ShowingPluginListChanged];
    else data.destPid.append(pid);
    data.data["showingPluginList"] = list;
    manager->transmit(data);  //发送
}

void PluginLoader::transmitActivatedPlugin(int pid) {
    //if(listenList[ListenType::ActivatedPluginChanged].empty()) return;

    QVariantMap map;
    if(activatedPlugin) { //有就生成，没有就空着
        map["pid"] = activatedPlugin->pluginInfo.pid;
        map["name"] = activatedPlugin->pluginInfo.name;
        map["path"] = activatedPlugin->pluginInfo.absolutePath.path();
    }

    PluginData data;
    data.from = "System";
    if(pid == -1)data.destPid = listenList[ListenType::ActivatedPluginChanged];
    else data.destPid.append(pid);
    data.data["activatedPlugin"] = map;
    manager->transmit(data);  //发送
}

void PluginLoader::transmitLoaddedPlugin(PluginInterface* plugin) {
    QVariantMap map;
    map["pid"] = plugin->pluginInfo.pid;
    map["name"] = plugin->pluginInfo.name;
    map["path"] = plugin->pluginInfo.absolutePath.path();

    PluginData data;
    data.from = "System";
    data.destPid = listenList[ListenType::PluginListChanged];
    data.data["loaddedPlugin"] = map;
    manager->transmit(data);  //发送
}
void PluginLoader::transmitUnloaddedPlugin(PluginInterface* plugin) {
    QVariantMap map;
    map["pid"] = plugin->pluginInfo.pid;
    map["name"] = plugin->pluginInfo.name;
    map["path"] = plugin->pluginInfo.absolutePath.path();

    PluginData data;
    data.from = "System";
    data.destPid = listenList[ListenType::PluginListChanged];
    data.data["unloaddedPlugin"] = map;
    manager->transmit(data);  //发送
}
void PluginLoader::transmitUnloaddedPlugin(int pid, const QString& name, const QString& path) {
    QVariantMap map;
    map["pid"] = pid;
    map["name"] = name;
    map["path"] = path;

    PluginData data;
    data.from = "System";
    data.destPid = listenList[ListenType::PluginListChanged];
    data.data["unloaddedPlugin"] = map;
    manager->transmit(data);  //发送
}

void PluginLoader::transmitShownPlugin(PluginInterface* plugin) {
    QVariantMap map;
    map["pid"] = plugin->pluginInfo.pid;
    map["name"] = plugin->pluginInfo.name;
    map["path"] = plugin->pluginInfo.absolutePath.path();

    PluginData data;
    data.from = "System";
    data.destPid = listenList[ListenType::ShowingPluginListChanged];
    data.data["shownPlugin"] = map;
    manager->transmit(data);  //发送
}
void PluginLoader::transmitHiddenPlugin(PluginInterface* plugin) {
    QVariantMap map;
    map["pid"] = plugin->pluginInfo.pid;
    map["name"] = plugin->pluginInfo.name;
    map["path"] = plugin->pluginInfo.absolutePath.path();

    PluginData data;
    data.from = "System";
    data.destPid = listenList[ListenType::ShowingPluginListChanged];
    data.data["hiddenPlugin"] = map;
    manager->transmit(data);  //发送
}
