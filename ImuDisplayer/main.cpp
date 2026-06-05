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
    setQuaternion({1, 0, 0, 0});
    setEuler({0, 0, 0});

    worker.start();
    connect(&worker, &ImuWorker::sendData, this, [&](QList<double> quaternion, QList<double> euler) {
        setQuaternion(quaternion);
        setEuler(euler);
    });
}

void Main::activate() {
    if(!isActive) pluginToActivate();
}
void Main::hide() {
    pluginToHide();
}
void Main::unload() {
    worker.stop();
    pluginToUnload();
}

