#include "pluginmanager.h"

#include <QDebug>
#include <QJsonObject> //解析json的头文件
#include <QJsonParseError> //解析json的头文件
#include <QJsonDocument> //解析json的头文件
#include <QJsonArray> //解析json的头文件

PluginManager::PluginManager(QObject *parent) : QObject(parent)
{
    this->maxPid = 0;
    this->avaliablePidQueue.clear();
    this->containerList = nullptr;
    this->engine = nullptr;
    this->pluginListSize = 0;
}

void PluginManager::setContainerList(const QList<QQuickItem*>& containerList) //设置容器
{
    this->containerList = &containerList;
}
void PluginManager::setEngine(QQmlEngine* engine) //设置引擎
{
    this->engine = engine;
}


PluginNode* PluginManager::pluginInit(QString path) //初始化插件
{
    qDebug() << "plugin initing...";

    QPluginLoader * pluginLoader = new QPluginLoader(path);

    if(pluginLoader->load()) { //加载插件
        PluginInterface* interface = qobject_cast<PluginInterface*>(pluginLoader->instance())->pluginCreate(); //创建插件实例
        QObject *plugin = interface->pluginInfo.item; //获取插件指针

        if(interface) {
            QJsonObject metaData = pluginLoader->metaData().value("MetaData").toObject(); //获取元数据

            interface->pluginInfo.uid = metaData.value("uid").toString(); //插件uid
            if(interface->pluginInfo.uid == "") { //插件应该有uid
                qDebug()<<"此插件没有uid！" << path;
                delete pluginLoader;
                pluginLoader = nullptr;
                return nullptr;
            }

            QJsonArray typeArray = metaData.value("type").toArray(); //插件类型
            for(int i = 0; i < typeArray.size(); i++) interface->pluginInfo.type.append(typeArray[i].toString());
            if(interface->pluginInfo.type.contains("unique")) { //unique类型的插件不能重复加载
                PluginNode* node = pluginList.next;
                while(node) {
                    if(interface->pluginInfo.uid == node->interface->pluginInfo.uid) {
                        qDebug()<<"此插件类型为unique，不能重复加载" << path;
                        delete pluginLoader;
                        pluginLoader = nullptr;
                        return nullptr;
                    }
                    node = node->next;
                }
            }

            QJsonArray depArray = metaData.value("dependence").toArray(); //插件依赖
            for(int i = 0; i < depArray.size(); i++) {
                QString dep = depArray[i].toString();
                interface->pluginInfo.dependence.append(dep);
                if(!pluginNameHash.contains(dep)) { //缺少此依赖，先加载此依赖
                    if(!pluginLoad(pluginFindPath(dep))) { //加载失败
                        qDebug()<<"插件依赖缺失" << dep;
                        delete pluginLoader;
                        pluginLoader = nullptr;
                        return nullptr;
                    }
                }
            }

            interface->pluginInfo.absolutePath.setPath(pluginLoader->fileName()); //设置文件夹路径
            interface->pluginInfo.absolutePath.cdUp();
            interface->pluginInfo.name = metaData.value("name").toString(); //插件名称
            interface->pluginInfo.version = metaData.value("version").toString(); //插件版本
            interface->pluginInfo.description = metaData.value("description").toString(); //插件描述
            interface->pluginInfo.pid = newPid(); //分配ID

            connect(plugin, SIGNAL(pluginTransmit(PluginData)), this, SLOT(detectedPluginTransmition(PluginData))); //建立连接，发出传输数据的信号由detectedPluginTransmition接收

            PluginNode *node = new PluginNode(interface, pluginLoader);
            pluginListAppend(node); //加入列表

            pluginNameHash[interface->pluginInfo.name].append(node); //存入哈希表中，便于查找
            pluginIdHash[interface->pluginInfo.pid] = node;
            for(int i = 0; i < interface->pluginInfo.type.size(); i++) {
                pluginTypeHash[interface->pluginInfo.type[i]].append(node);
            }
        }
        else {
            qDebug()<<"此插件实例化失败！" << path;
            delete pluginLoader;
            pluginLoader = nullptr;
            return nullptr;
        }
    }
    else {
        qDebug()<<"插件加载错误！" << path << pluginLoader->errorString(); //如果出现错误，检查pluginData.json的格式和编码格式
        return nullptr;
    }
    return pluginListLast();
}

PluginNode* PluginManager::pluginLoad(QString path) //加载插件
{
    PluginNode* node = pluginInit(path);
    if(!node) return nullptr;

    node->interface->pluginLoad(engine); //插件加载回调
    node->interface->pluginMount(*containerList); //插件页面挂载
    node->interface->pluginShow(); //插件页面显示
    node->interface->pluginActivate(); //插件页面获取焦点

    return node;
}

bool PluginManager::pluginUnload(int pid) //卸载插件
{
    if(!pluginIdHash.contains(pid)) { //没有此插件
        qDebug() << "无法找到插件" << pid;
        return false;
    }

    PluginNode* node = pluginIdHash[pid]; //找到目标插件所处位置
    PluginInterface * plugin = node->interface;

    QList<PluginNode*> &list = pluginNameHash[plugin->pluginInfo.name]; //删除哈希表中对应的元素
    for(int j = 0; j < list.size(); j++) {
        if(list[j] == node) {
            list.remove(j);
            break;
        }
    }
    for(int j = 0; j < plugin->pluginInfo.type.size(); j++) {
        QList<PluginNode*> &list = pluginTypeHash[plugin->pluginInfo.type[j]];
        for(int k = 0; k < list.size(); k++) {
            if(list[k] == node) {
                list.removeAt(k);
                break;
            }
        }
    }
    deletePid(pid); //释放此PID

    plugin->pluginUnload(); //卸载此plugin
    delete plugin; //销毁
    plugin = nullptr;

    QPluginLoader * pluginLoader = node->loader; //再删除此pluginLoader
    pluginLoader->unload();
    pluginLoader->deleteLater();
    delete pluginLoader;
    pluginLoader = nullptr;
    pluginListRemove(node); //从列表中移除
    pluginIdHash.remove(pid);

    qDebug() << "插件 " << pid << " 卸载完成";
    return true;
}

void PluginManager::detectedPluginTransmition(const PluginData data) //检测到有插件要传输数据
{
    if(data.dest.size() != 0) { //按名字传递
        for(int i = 0; i < data.dest.size(); i++) {
            if(data.dest[i] == "System" && mainReceiveCb) mainReceiveCb(data); //传给系统
            else if(pluginNameHash.contains(data.dest[i])) { //有这类插件
                QList<PluginNode*> &list = pluginNameHash[data.dest[i]];
                for(int j = 0; i < list.size(); i++) list[j]->interface->pluginReceive(data); //传递数据
            }
        }
    }
    else if(data.destType.size() != 0) { //按类型传递
        for(int i = 0; i < data.destType.size(); i++) {
            if(pluginTypeHash.contains(data.destType[i])) { //有这类插件
                QList<PluginNode*> &list = pluginTypeHash[data.destType[i]];
                for(int j = 0; j < list.size(); j++) list[j]->interface->pluginReceive(data); //传递数据
            }
        }
    }
    else if(data.destPid.size() != 0) { //按插件ID传递
        for(int i = 0; i < data.destPid.size(); i++) {
            if(pluginIdHash.contains(data.destPid[i])) { //有这个插件
                pluginIdHash[data.destPid[i]]->interface->pluginReceive(data); //传递数据
            }
        }
    }
}

void PluginManager::transmit(const PluginData &data) {
    detectedPluginTransmition(data);
}

void PluginManager::setMainReceiveCb(std::function<void(const PluginData&)> p) {
    mainReceiveCb = p;
}

int PluginManager::newPid() {
    if(avaliablePidQueue.empty()) { //队列为空则新增一个
        maxPid += 1;
        return maxPid;
    }
    else { //不为空则从队列里取
        int pid = avaliablePidQueue.front();
        avaliablePidQueue.pop_front();
        return pid;
    }
}

void PluginManager::deletePid(int pid) {
    avaliablePidQueue.push_back(pid); //放入队列中
}

void PluginManager::pluginListAppend(PluginNode* node) {
    PluginNode *pre = pluginListLast();
    node->next = nullptr;
    node->prev = pre;
    pre->next = node;
    pluginListSize++;
}
void PluginManager::pluginListRemove(PluginNode* node) {
    node->prev->next = node->next;
    if(node->next) node->next->prev = node->prev;
    node->next = nullptr;
    node->prev = nullptr;
    pluginListSize--;
}

PluginNode* PluginManager::pluginListLast() {
    PluginNode *node = &pluginList;
    while(node->next) node = node->next;
    return node;
}

QString PluginManager::pluginFindPath(const QString& name) {
#if _WIN64
    return QCoreApplication::applicationDirPath() + "/plugin/" + name + "/main.dll"; //插件默认放在此目录
#elif __linux__
    return QCoreApplication::applicationDirPath() + "/plugin/" + name + "/libmain.so";
#else
    return QCoreApplication::applicationDirPath() + "/plugin/" + name + "/main.dll";
#endif
}
