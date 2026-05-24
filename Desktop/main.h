#ifndef MAIN_H
#define MAIN_H

#include "../Main/pluginobject.h"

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

    Q_INVOKABLE void open(QString name); //加载应用


signals:
    void emitBgPath();
    void emitAppList();

private:
    PLUGIN_REG_PROP(QString, bgPath, getBgPath, setBgPath, emitBgPath) //壁纸路径
    PLUGIN_REG_PROP(QList<QList<QString>>, appList, getAppList, setAppList, emitAppList) //应用列表，包含图标路径，应用名称，插件名称
};


#endif // MAIN_H
