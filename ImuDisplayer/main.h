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
    void emitQuaternion();
    void emitEuler();

private:
    ImuWorker worker;

private:
    PLUGIN_REG_PROP(QList<double>, quaternion, getQuaternion, setQuaternion, emitQuaternion) //四元数
    PLUGIN_REG_PROP(QList<double>, euler, getEuler, setEuler, emitEuler) //欧拉角
};

#endif // MAIN_H
