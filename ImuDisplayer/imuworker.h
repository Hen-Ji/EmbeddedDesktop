#ifndef IMUWORKER_H
#define IMUWORKER_H

#include <QObject>
#include <QMutex>
#include <thread>
#include <atomic>

// Simple IMU worker that simulates/reads MPU6050 data and computes orientation
// Provides quaternion and Euler angles to QML via properties and signals.

class ImuWorker : public QObject {
    Q_OBJECT
    Q_PROPERTY(double qx READ qx NOTIFY quaternionChanged)
    Q_PROPERTY(double qy READ qy NOTIFY quaternionChanged)
    Q_PROPERTY(double qz READ qz NOTIFY quaternionChanged)
    Q_PROPERTY(double qw READ qw NOTIFY quaternionChanged)
    Q_PROPERTY(double roll READ roll NOTIFY eulerChanged)
    Q_PROPERTY(double pitch READ pitch NOTIFY eulerChanged)
    Q_PROPERTY(double yaw READ yaw NOTIFY eulerChanged)

public:
    explicit ImuWorker(QObject *parent = nullptr);
    ~ImuWorker() override;

    double qx() const;
    double qy() const;
    double qz() const;
    double qw() const;
    double roll() const;
    double pitch() const;
    double yaw() const;

public slots:
    void start();
    void stop();

signals:
    void quaternionChanged();
    void eulerChanged();

public slots:
    Q_INVOKABLE void emitQuaternion();
    Q_INVOKABLE void emitEuler();

private slots:
    // onTimeout removed: worker uses internal std::thread loop now

private:
    std::thread workerThread;
    std::atomic_bool running{false};
    mutable QMutex mutex;
    double mqx = 1, mqy = 0, mqz = 0, mqw = 0;
    double mroll = 0, mpitch = 0, myaw = 0;

    void stepEKF(double dt);
    void updateEulerFromQuat();
};

#endif // IMUWORKER_H
