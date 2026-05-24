#ifndef MAIN_H
#define MAIN_H

#include "../Main/pluginobject.h"
#include <QHash>

class Main : public PluginObject
{
    Q_OBJECT
    Q_INTERFACES(PluginInterface)
    Q_PLUGIN_METADATA(IID PluginInterface_iid FILE "pluginData.json")
    Q_DISABLE_COPY(Main)
    QML_ELEMENT

public:
    explicit Main(QQuickItem *parent = nullptr);
    ~Main() override;

    virtual PluginInterface* pluginCreate() override;
    virtual QObject* componentCreate(QQmlComponent *component) override;
    virtual void pluginOnLoad(QQmlEngine* engine) override;
    virtual void pluginOnReceive(const PluginData &data) override; //接收消息回调

    Q_INVOKABLE void close(int pid); //关闭应用
    Q_INVOKABLE void show(int pid); //显示应用

signals:
    void emitAppList();
    void emitActivatedIcon();

private:
    PLUGIN_REG_PROP(QVariantList, appList, getAppList, setAppList, emitAppList) //应用列表，包含图标路径，应用名称，插件ID
    PLUGIN_REG_PROP(int, activatedIcon, getActivatedIcon, setActivatedIcon, emitActivatedIcon) //得到焦点的应用

    QHash<QString, QString> iconPathHash; //保存插件的图标地址
    QHash<QString, QString> nameHash; //保存插件的应用名称

    void parse(const QString& pluginName, const QString& path); //解析插件的图标地址和应用名称，以及是否需要显示
    void createIcon(const QVariantMap& map); //判断是否在appList添加，要就添加
    void setIconState(const QVariantMap& map, const QString& key, bool state);
};


#endif // HJTIME_H
