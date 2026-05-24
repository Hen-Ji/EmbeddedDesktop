#ifndef PLUGINLOADER_H
#define PLUGINLOADER_H

#include <QQuickItem>
#include "pluginmanager.h"

class PluginLoader : public QQuickItem
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(double progress READ getProgress WRITE setProgress NOTIFY progressChanged FINAL)
    Q_PROPERTY(QString detailText READ getDetailText WRITE setDetailText NOTIFY detailTextChanged FINAL)
    Q_PROPERTY(bool closeState READ getCloseState WRITE setCloseState NOTIFY closeStateChanged FINAL)

public:
    explicit PluginLoader(QQuickItem *parent = nullptr);
    ~PluginLoader() override;

    double getProgress();
    QString getDetailText();
    bool getCloseState();

    void setProgress(double val);
    void setDetailText(QString val);
    void setCloseState(bool val);

    void init(QQmlEngine* engine, const QList<QQuickItem*>& containerList, PluginManager *manager);
    void load();

    void receiveService(const PluginData &data);

signals:
    void progressChanged();
    void detailTextChanged();
    void closeStateChanged();

private:
    double progress;
    QString detailText;
    bool closeState;
    const QList<QQuickItem*>* containerList; //qquick容器
    QQmlEngine* engine; //qquick引擎
    PluginManager* manager; //插件管理器

    enum ListenType: size_t { //监听种类
        PluginListChanged = 0,
        ActivatedPluginChanged = 1,
        ShowingPluginListChanged = 2,

        MaxSize = 3
    };
    QList<QList<int>> listenList; //监听列表
    QString listenStrList[ListenType::MaxSize]; //监听字符串列表
    PluginInterface* activatedPlugin; //获取了焦点的插件
    QList<PluginInterface*> showingPluginList; //正在显示的插件列表

    void transmitPluginList(int pid = -1);
    void transmitShowingPluginList(int pid = -1);
    void transmitActivatedPlugin(int pid = -1);

    void transmitLoaddedPlugin(PluginInterface* plugin);
    void transmitUnloaddedPlugin(PluginInterface* plugin);
    void transmitUnloaddedPlugin(int pid, const QString& name, const QString& path);
    void transmitShownPlugin(PluginInterface* plugin);
    void transmitHiddenPlugin(PluginInterface* plugin);

    void judgeToLoad(const QString &name);
    void judgeToUnload(const int &pid);

};

#endif // PLUGINLOADER_H
