#ifndef PLUGINMANAGER_H
#define PLUGINMANAGER_H

#include <QObject>
#include <QQmlEngine>
#include <QJsonObject>
#include "plugininterface.h"
#include <QPluginLoader>
#include <functional>
#include <QList>
#include <QHash>
#include <QSize>
#include <QThread>
#include <QQueue>

struct PluginNode {
    PluginInterface* interface;
    QPluginLoader* loader;
    PluginNode* prev;
    PluginNode* next;

    PluginNode() : interface(nullptr), loader(nullptr), prev(nullptr), next(nullptr) {}
    PluginNode(PluginInterface* interface, QPluginLoader* loader, PluginNode* prev = nullptr, PluginNode* next = nullptr) : interface(interface), loader(loader), prev(prev), next(next) {}
};

class PluginManager : public QObject
{
    Q_OBJECT
public:
    explicit PluginManager(QObject *parent = nullptr);

    void setContainerList(const QList<QQuickItem*>& containerList); //设置容器列表
    void setEngine(QQmlEngine* engine); //设置引擎

    PluginNode* pluginInit(QString path); //初始化插件
    PluginNode* pluginLoad(QString path); //加载插件
    QString pluginFindPath(const QString& name); //用插件名称查找插件路径
    bool pluginUnload(int pid); //卸载插件

    PluginNode pluginList; //插件列表
    int pluginListSize; // 插件个数
    QHash<QString, QList<PluginNode*>> pluginNameHash; //根据名称查找插件
    QHash<QString, QList<PluginNode*>> pluginTypeHash; //根据类型查找插件
    QHash<int, PluginNode*> pluginIdHash; //根据插件ID查找插件

    void setMainReceiveCb(std::function<void(const PluginData&)> p); //设置Main的接收回调函数

    void transmit(const PluginData& data);

signals:

public slots:
    void detectedPluginTransmition(const PluginData data); //检测到有插件要传输数据

private:
    const QList<QQuickItem*>* containerList; //qquick容器
    QQmlEngine* engine; //qquick引擎
    std::function<void(PluginData)> mainReceiveCb;

    int maxPid; //历史最大的插件ID
    QQueue<int> avaliablePidQueue; //可用的插件ID池

    int newPid(); //自动分配一个插件ID
    void deletePid(int pid); //删除分配的插件ID

    void pluginListAppend(PluginNode* node);
    void pluginListRemove(PluginNode* node);
    PluginNode* pluginListLast();
};

#endif // PLUGINMANAGER_H
