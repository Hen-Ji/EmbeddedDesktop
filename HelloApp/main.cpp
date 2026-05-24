#include "main.h"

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

