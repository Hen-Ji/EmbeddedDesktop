#include "main.h"
#include <QQmlEngine>
#include <QQmlContext>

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
    setName("hello app!");
    // expose imu worker object to QML as "imuWorker"
    engine->rootContext()->setContextProperty("imuWorker", (QObject*)&m_worker);
}

void Main::activate() {
    if(!isActive) pluginToActivate();
    m_worker.start();
}
void Main::hide() {
    pluginToHide();
}
void Main::unload() {
    m_worker.stop();
    pluginToUnload();
}

