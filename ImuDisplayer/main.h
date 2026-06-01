#ifndef MAIN_H
#define MAIN_H

#include "../Main/pluginobject.h"
#include "imuworker.h"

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

    Q_INVOKABLE void activate();
    Q_INVOKABLE void hide();
    Q_INVOKABLE void unload();

signals:
    void emitName();

public:
    Q_PROPERTY(QObject* imuWorker READ imuWorker CONSTANT)
    QObject* imuWorker() { return &m_worker; }

private:
    ImuWorker m_worker;

private:
    PLUGIN_REG_PROP(QString, name, getName, setName, emitName) //测试名称
};

#endif // MAIN_H
