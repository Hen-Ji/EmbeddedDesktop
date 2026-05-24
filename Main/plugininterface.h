#ifndef PLUGININTERFACE_H
#define PLUGININTERFACE_H

#include <QtPlugin>

#include <QDir>
#include <QQmlEngine>
#include <QQuickItem>

//结构体
struct PluginData //插件数据
{
    QString from; //数据来源
    int fromPid; //数据来源插件的ID
    QStringList dest; //数据目标名称
    QList<int> destPid; //数据目标ID
    QStringList destType; //数据目标类型
    QVariantMap data; //数据
};
Q_DECLARE_METATYPE(PluginData);//确保类型可以通过信号槽传递

struct PluginInfo //插件信息
{
    QString name; //插件当前名称
    QString uid; //插件的唯一标识符
    QString version; //插件版本
    QStringList type; //插件类型
    QDir absolutePath; //插件所在文件夹的绝对路径
    QString description; //插件描述
    QStringList dependence; //插件依赖
    int pid; //分配的插件ID
    QQuickItem* item; //插件指针
};

//定义接口
class PluginInterface
{
public:
    virtual ~PluginInterface(){}
    virtual PluginInterface* pluginCreate() = 0; //创建一个新的插件
    virtual void pluginLoad(QQmlEngine* engine) = 0; //加载插件
    virtual void pluginUnload() = 0; //卸载插件
    virtual void pluginMount(const QList<QQuickItem*>& containerList) = 0; //挂载插件页面

    virtual void pluginActivate() = 0; //插件页面获得焦点
    virtual void pluginInactivate() = 0; //插件页面失去焦点
    virtual void pluginShow() = 0; //插件页面显示
    virtual void pluginHide() = 0; //插件页面隐藏

    virtual void pluginReceive(const PluginData &data) = 0;//接收到来自插件管理器的消息

    PluginInfo pluginInfo; //插件信息

signals:
    void pluginTransmit(const PluginData data);//给插件管理器发消息
};

//一定是唯一的标识符
#define PluginInterface_iid "EmbeddedDesktop.Plugin.PluginInterface"

Q_DECLARE_INTERFACE(PluginInterface, PluginInterface_iid)

#endif // PLUGININTERFACE_H
