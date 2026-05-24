#include "main.h"
#include <QJsonObject> //解析json的头文件
#include <QJsonParseError> //解析json的头文件
#include <QJsonDocument> //解析json的头文件
#include <QJsonArray> //解析json的头文件

Main::Main(QQuickItem *parent) : PluginObject(parent) {
    activatedIcon = -1;
}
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
    pluginEventListen(ListenType::ActivatedPluginChanged); //监听事件
    pluginEventListen(ListenType::PluginListChanged);
    pluginEventListen(ListenType::ShowingPluginListChanged);
}

void Main::pluginOnReceive(const PluginData &data) {
    if(data.from == "System") {
        if(data.data.contains("inited")) { //初始化完成
            pluginTransmit("System", "getPluginList"); //获取插件列表
        }
        if(data.data.contains("pluginList")) { //插件列表
            QVariantList list = data.data["pluginList"].toList();
            for(int i = 0; i < list.size(); i++) { //生成appList的内容
                createIcon(list[i].toMap());
            }

            pluginTransmit("System", "getShowingPluginList"); //获取正在显示的插件列表
        }
        if(data.data.contains("showingPluginList")) {
            QVariantList list = data.data["showingPluginList"].toList();
            for(int i = 0; i < list.size(); i++) { //修改应用显示
                QVariantMap map = list[i].toMap();
                setIconState(map, "show", true);
            }

            pluginTransmit("System", "getActivatedPlugin"); //获取得到焦点的应用
        }
        if(data.data.contains("activatedPlugin")) {
            QVariantMap map = data.data["activatedPlugin"].toMap();
            if(map.empty()) setActivatedIcon(-1);
            else setActivatedIcon(map["pid"].toInt()); //保存得到焦点的应用
        }
        if(data.data.contains("loaddedPlugin")) { //有新加的应用
            QVariantMap map = data.data["loaddedPlugin"].toMap();
            createIcon(map);
        }
        if(data.data.contains("unloaddedPlugin")) { //有已经被删除的应用
            QVariantMap map = data.data["unloaddedPlugin"].toMap();
            int pid = map["pid"].toInt();

            for(int i = 0; i < appList.size(); i++) {
                if(appList[i].toMap()["pid"] == pid) {
                    appList.remove(i);
                    emit emitAppList();
                    break;
                }
            }

        }
        if(data.data.contains("shownPlugin")) { //有新显示的应用
            QVariantMap map = data.data["shownPlugin"].toMap();
            setIconState(map, "show", true);
        }
        if(data.data.contains("hiddenPlugin")) { //有新隐藏的应用
            QVariantMap map = data.data["hiddenPlugin"].toMap();
            setIconState(map, "show", false);
        }
    }
}

void Main::createIcon(const QVariantMap& map) {
    int pid = map["pid"].toInt();
    QString name = map["name"].toString();
    QString path = map["path"].toString();
    parse(name, path); //获取插件应用名称和图标

    if(nameHash[name] != "") { //需要显示
        bool found = false; //寻找是否在appList里
        for(int i = 0; i < appList.size(); i++) {
            if(appList[i].toMap()["pid"] == pid) {
                found = true;
                break;
            }
        }
        if(!found) { //没在就创建一个
            QVariantMap m;
            m["pid"] = pid;
            m["name"] = nameHash[name];
            m["iconPath"] = iconPathHash[name];
            m["show"] = false;
            appList.append(m);
            emit emitAppList();
        }
    }
}

void Main::setIconState(const QVariantMap& map, const QString& key, bool state) {
    if(nameHash[map["name"].toString()] != "") {
        int pid = map["pid"].toInt();
        for(int i = 0; i < appList.size(); i++) {
            QVariantMap m = appList[i].toMap();
            if(m["pid"] == pid) {
                m[key] = state;
                appList[i] = m;
                emit emitAppList();
                break;
            }
        }
    }
}

void Main::parse(const QString& pluginName, const QString& path) {
    if(nameHash.contains(pluginName)) return;

    nameHash[pluginName] = ""; //空字符串表示不显示
    iconPathHash[pluginName] = "";

    QFile file(path + "/config.json");
    if(file.exists()) { //存在config.json
        QByteArray configArray;
        if(file.open(QIODevice::ReadOnly)) { //以只读方式打开文件
            configArray = file.readAll(); //获取字符串
            file.close(); //关闭文件
        }

        QJsonDocument jsonDoc(QJsonDocument::fromJson(configArray)); //获取json
        QJsonObject config = jsonDoc.object(); //转为JsonObject

        if(config.contains("iconConfig") &&
            config["iconConfig"].isObject() &&
            config["iconConfig"].toObject()["taskBarVisible"].toBool()) { //可以把图标显示在任务栏上
            QJsonObject obj = config["iconConfig"].toObject();
            iconPathHash[pluginName] = path + "/" + obj["iconPath"].toString(); //图标路径
            nameHash[pluginName] = obj["name"].toString(); //应用名称
        }
    }
}

void Main::close(int pid) { //关闭应用
    pluginTransmit("System", "pluginUnload", pid);
}

void Main::show(int pid) { //显示应用
    pluginTransmit("System", "pluginShow", pid);
}
