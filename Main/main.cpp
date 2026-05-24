#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QDebug>
#include <QQmlContext>
#include <QQuickItem>
#include <QQuickWindow>
#include <QQuickView>
#include "pluginmanager.h"
#include "plugininterface.h"
#include "pluginloader.h"
#include <QJsonArray>

int main(int argc, char *argv[])
{
    //qputenv("QSG_RENDER_LOOP", QByteArray("threaded")); //qml单独一个线程渲染(貌似会导致渲染BUG（黑屏）)

    qputenv("QT_IM_MODULE", QByteArray("qtvirtualkeyboard"));

    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    //engine.loadFromModule("Main", "Main");
    engine.addImportPath(QCoreApplication::applicationDirPath() + "/CustomComponents"); //添加自定义控件库
    qDebug() << QCoreApplication::applicationDirPath() + "/CustomComponents";
    engine.load(QUrl(QStringLiteral("qml/Main.qml")));

    QObject* root = engine.rootObjects()[0];
    QQuickWindow* window = qobject_cast<QQuickWindow*>(root); //获取窗口
    QList<QQuickItem*> containerList(4);
    containerList[0] = qobject_cast<QQuickItem*>(root->findChild<QObject*>("backgroundLayer")); //背景层
    containerList[1] = qobject_cast<QQuickItem*>(root->findChild<QObject*>("bottomLayer")); //底层
    containerList[2] = qobject_cast<QQuickItem*>(root->findChild<QObject*>("windowLayer")); //窗口层
    containerList[3] = qobject_cast<QQuickItem*>(root->findChild<QObject*>("topLayer")); //顶层

    //初始化插件
    PluginManager pluginManager(root); //初始化插件管理器
    pluginManager.setEngine(&engine);
    pluginManager.setContainerList(containerList);

    //初始化插件加载器
    PluginLoader pluginLoader(containerList[0]);
    pluginLoader.init(&engine, containerList, &pluginManager);

    pluginManager.setMainReceiveCb([&](const PluginData &data) { //接收数据
        pluginLoader.receiveService(data);
    });

    //加载插件
    pluginLoader.load();

    return app.exec();
}
