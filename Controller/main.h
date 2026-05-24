#ifndef MAIN_H
#define MAIN_H

#include "../Main/pluginobject.h"

class Main : public QQuickItem, public PluginInterface
{
    Q_OBJECT
    Q_INTERFACES(PluginInterface)
    Q_PLUGIN_METADATA(IID PluginInterface_iid FILE "pluginData.json")
    Q_DISABLE_COPY(Main)

    QML_ELEMENT

public:
    explicit Main(QQuickItem *parent = nullptr);
    ~Main() override;

    void pluginLoad(QQmlEngine* engine, QQuickItem* container) override; //加载插件
    void pluginUnload() override; //卸载插件
    void pluginReceive(const PluginData &data) override;

    Q_INVOKABLE void back(); //返回
    Q_INVOKABLE void home(); //主页

signals:
    void pluginTransmit(const PluginData data);

private:
    QQuickItem* item;

    QString name; //测试名称
    bool showState; //是否显示
};


#endif // HJTIME_H
