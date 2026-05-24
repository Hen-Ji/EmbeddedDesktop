#include "main.h"

#include <QPainter>
#include <QQuickView>
#include <QQmlContext>

Main::Main(QQuickItem *parent)
    : QQuickItem(parent)
{
    // By default, QQuickItem does not draw anything. If you subclass
    // QQuickItem to create a visual item, you will need to uncomment the
    // following line and re-implement updatePaintNode()

    // setFlag(ItemHasContents, true);
}

Main::~Main() {}

void Main::pluginLoad(QQmlEngine* engine, QQuickItem* container) {
    QString path = pluginInfo.absolutePath.path()+"/qml/main.qml";

    QQmlComponent *component = new QQmlComponent(engine, QUrl::fromLocalFile(path)); //new一个component
    if(!component->isError()) {
        QObject *object = component->createWithInitialProperties({{"pluginInterface", QVariant::fromValue(this)}}); //创建
        item = qobject_cast<QQuickItem*>(object); //获取item
        if(item) item->setParentItem(container); //设置parent
    }
}

void Main::pluginUnload() {
    item->deleteLater(); //释放qml页面
}

void Main::pluginReceive(const PluginData &data) {
}


void Main::back() {
    PluginData data;
    data.from = pluginInfo.name;
    data.dest.append("Main");
    data.data["back"] = true;
    emit pluginTransmit(data);
}
void Main::home() {
    PluginData data;
    data.from = pluginInfo.name;
    data.dest.append("Main");
    data.data["home"] = true;
    emit pluginTransmit(data);
}
