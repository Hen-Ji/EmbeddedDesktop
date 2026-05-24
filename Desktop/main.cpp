#include "main.h"
#include <QJsonArray>
#include <QJsonDocument>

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
    //设置壁纸
    QDir bgDir(pluginInfo.absolutePath.path()+"/bg"); //壁纸路径
    if(!bgDir.exists()) { //没有此文件夹就创建一个
        bgDir.mkpath(".");
    }

    if(bgDir.exists("default.jpg")) {
        setBgPath(pluginInfo.absolutePath.path()+"/bg/default.jpg");
    }
    else if(bgDir.exists("default.png")) {
        setBgPath(pluginInfo.absolutePath.path()+"/bg/default.png");
    }
    else {
        setBgPath("");
    }

    //放置应用图标
    QDir appDir(pluginInfo.absolutePath.path() + "/..");
    QList<QString> appNameList = appDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot); //寻找所有插件文件
    for(int i = 0; i < appNameList.size(); i++) {
        QString path = pluginInfo.absolutePath.path() + "/../" + appNameList[i];
        QDir dir(path);
        if(dir.exists("config.json")) { //找到config.json
            QFile file(path + "/config.json");
            QByteArray configArray;
            if(file.open(QIODevice::ReadOnly)) { //以只读方式打开文件
                configArray = file.readAll(); //获取字符串
                file.close(); //关闭文件
            }

            QJsonDocument jsonDoc(QJsonDocument::fromJson(configArray)); //获取json
            QJsonObject config = jsonDoc.object(); //转为JsonObject

            if(config.contains("iconConfig") &&
                config["iconConfig"].isObject() &&
                config["iconConfig"].toObject()["desktopVisible"].toBool()) { //可以把图标显示在桌面上
                QJsonObject obj = config["iconConfig"].toObject();
                QList<QString> content(3);
                content[0] = path + "/" + obj["iconPath"].toString(); //图标路径
                content[1] = obj["name"].toString(); //应用名称
                content[2] = appNameList[i]; //插件名称

                appList.append(content); //更新appList
                emit emitAppList();
            }
        }
    }
}

void Main::open(QString name) { //打开应用
    pluginTransmit("System", "pluginLoad", name);
}
