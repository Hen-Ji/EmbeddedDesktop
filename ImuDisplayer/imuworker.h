#ifndef IMUWORKER_H
#define IMUWORKER_H

#include <QObject>
#include <QMutex>
#include <QThread>
#include <atomic>
#include "QuatEKF.h"

// Simple IMU worker that simulates/reads MPU6050 data and computes orientation
// Provides quaternion and Euler angles to QML via properties and signals.

class ImuWorker : public QObject {
    Q_OBJECT
public:
    explicit ImuWorker(QObject *parent = nullptr);
    ~ImuWorker() override;

    void start();
    void stop();

public slots:
    void runSlot();

private:
    QThread thread;
    bool running;
    std::array<double, 4> quaternion;
    std::array<double, 3> euler;

    QuatEKF ekf;

signals:
    void startSignal(); //线程启动信号
    void sendData(QList<double> quaternion, QList<double> euler); //发送数据给主线程
};

#endif // IMUWORKER_H
