#ifndef PLUGINOBJECT_H
#define PLUGINOBJECT_H

#include <QQuickItem>
#include "plugininterface.h"

//注册属性的模板宏(函数貌似不能在宏定义里声明，得单独声明)
#define PLUGIN_REG_PROP(type, property, getProperty, setProperty, emitProperty) \
    Q_PROPERTY(type property READ getProperty WRITE setProperty NOTIFY emitProperty FINAL) \
    type property; \
    type getProperty() { return property; } \
    void setProperty(type val) { property = val; emit emitProperty(); }

class PluginObject : public QQuickItem, public PluginInterface
{
    Q_OBJECT
    Q_INTERFACES(PluginInterface)
    //Q_PLUGIN_METADATA(IID PluginInterface_iid FILE "pluginData.json")
    //Q_DISABLE_COPY(PluginObject)

public:
    enum Layer: int { //分层显示
        BackgroundLayer = 0,
        BottomLayer = 1,
        WindowLayer = 2,
        TopLayer = 3
    };

    enum ListenType: size_t { //监听种类
        PluginListChanged = 0,
        ActivatedPluginChanged = 1,
        ShowingPluginListChanged = 2,
    };

    explicit PluginObject(QQuickItem *parent = nullptr);
    ~PluginObject() override;

    virtual PluginInterface* pluginCreate() override; //创建一个新的插件
    virtual void pluginLoad(QQmlEngine* engine) override; //加载插件
    virtual void pluginUnload() override; //卸载插件
    virtual void pluginMount(const QList<QQuickItem*>& containerList) override; //挂载插件页面

    virtual void pluginActivate() override; //插件页面获得焦点
    virtual void pluginInactivate() override; //插件页面失去焦点
    virtual void pluginShow() override; //插件页面显示
    virtual void pluginHide() override; //插件页面隐藏

    virtual void pluginReceive(const PluginData &data) override;//接收来自系统或其他插件的消息

    virtual void pluginOnLoad(QQmlEngine* engine); //加载插件回调
    virtual void pluginOnUnload(); //卸载插件回调
    virtual void pluginOnMount(const QList<QQuickItem*>& containerList); //挂载插件页面回调
    virtual void pluginOnReceive(const PluginData &data); //接收消息回调

    virtual QObject* componentCreate(QQmlComponent *component); //创建qml页面，若需要往qml里传参需要重写此虚函数

    void pluginTransmit(const QString& dest, const QVariantMap& message); //向系统或其他插件发送消息
    void pluginTransmit(const QString& dest, const QString& key, const bool& val = true);
    void pluginTransmit(const QString& dest, const QString& key, const int& val);
    void pluginTransmit(const QString& dest, const QString& key, const QString& val);
    void pluginTransmit(const QString& dest, const QString& key, const char* val);
    void pluginTransmit(const QString& dest, const QString& key, const QStringList& val);
    void pluginTransmit(const int& destPid, const QVariantMap& message);
    void pluginTransmit(const int& destPid, const QString& key, const bool& val = true);
    void pluginTransmit(const int& destPid, const QString& key, const int& val);
    void pluginTransmit(const int& destPid, const QString& key, const QString& val);
    void pluginTransmit(const int& destPid, const QString& key, const char* val);
    void pluginTransmit(const int& destPid, const QString& key, const QStringList& val);

    void pluginToActivate(); //插件页面请求获得焦点
    void pluginToInactivate(); //插件页面请求失去焦点
    void pluginToShow(); //插件页面请求显示
    void pluginToHide(); //插件页面请求隐藏(并且失去焦点)
    void pluginToUnload(); //插件请求卸载

    void pluginEventListen(size_t type); //监听插件事件
    void pluginEventUnlisten(size_t type); //取消监听插件事件

    QQuickItem* item; //qml页面

    bool isActive; //是否有获得焦点

signals:
    void pluginTransmit(const PluginData data); //向系统或其他插件发送消息
};

#endif // PLUGINOBJECT_H
