#include "imuworker.h"
#include <QFile>
#include <QDateTime>
#include <QtMath>
#include <QMutexLocker>
#include <cmath>
#include <cstring>
#include <cstdint>

struct mpu6050_data {
    volatile int64_t time; //0-7: 保存最新数据时的时间（单位：us）
    volatile int16_t acce[3]; //8-13: 加速度计原始数据（单位：1/4096 g）
    volatile int16_t gyro[3]; //14-19: 角速度计原始数据（单位：1/32.768 deg/s）
};

ImuWorker::ImuWorker(QObject *parent) : QObject(parent), ekf(
    0.005, //dt
    { //陀螺仪协方差矩阵
        {1e-4, 0, 0}, 
        {0, 1e-4, 0}, 
        {0, 0, 1e-4}
    }, 
    { //加速度计协方差矩阵
        {1e-2, 0, 0}, 
        {0, 1e-2, 0}, 
        {0, 0, 1e-2}
    },
    {1, 0, 0, 0}, //初始四元数
    { //初始误差协方差矩阵
        {0.01, 0, 0, 0},
        {0, 0.01, 0, 0},
        {0, 0, 0.01, 0},
        {0, 0, 0, 0.01},
    }
) {
    running = false;
}

ImuWorker::~ImuWorker() {
    stop();
}

void ImuWorker::start() {
    moveToThread(&thread);
    connect(this, &ImuWorker::startSignal, this, &ImuWorker::runSlot);
    thread.start();
    running = true;
    emit startSignal();
}

void ImuWorker::stop() {
    running = false;
    thread.quit();
    thread.wait();
}

void ImuWorker::runSlot() {
    QFile dev("/dev/mpu6050");
    mpu6050_data data;
    int64_t preTime = 0;
    double dt = 0;
    std::array<double, 3> gyroRotate; //陀螺仪测量出的角速度（单位：rad/s)
    std::array<double, 3> acceGravity; //加速度计测量出的加速度（单位：g)

    while(running) {
        bool succeedToGetData = false;
        if(dev.open(QIODevice::ReadOnly)) { //获取数据
            QByteArray b = dev.read(sizeof(mpu6050_data));
            if(b.size() == sizeof(mpu6050_data)) {
                std::memcpy(&data, b.constData(), 20);
                succeedToGetData = true;
            }
            else {
                succeedToGetData = false;
            }
            dev.close();
        }

        if(succeedToGetData) {
            //解析数据
            if(preTime == 0) preTime = data.time-5000; //第一次获取到数据，则取5ms为之前的时间
            dt = (data.time - preTime) * 0.000001; //计算间隔时间
            preTime = data.time;

            acceGravity[0] = data.acce[0] / 4096.0; //换算单位
            acceGravity[1] = data.acce[1] / 4096.0;
            acceGravity[2] = data.acce[2] / 4096.0;
            gyroRotate[0] = data.gyro[0] / 32.768 * M_PI/180;
            gyroRotate[1] = data.gyro[1] / 32.768 * M_PI/180;
            gyroRotate[2] = data.gyro[2] / 32.768 * M_PI/180;

            acceGravity[0] -= 0.089; //减去零偏
            acceGravity[1] -= -0.0112;
            acceGravity[2] -= 0.0612;
            gyroRotate[0] -= -2.45 * M_PI/180;
            gyroRotate[1] -= -1.40 * M_PI/180;
            gyroRotate[2] -= 0.00 * M_PI/180;

            //计算
            ekf.predict(gyroRotate, dt); //预测
            ekf.update(acceGravity); //更新
            quaternion = ekf.getQuaternion(); //获取修正后的四元数
            euler = ekf.getEuler(); //获取修正后的欧拉角

            QList<double> q = {quaternion[0], quaternion[1], quaternion[2], quaternion[3]};
            QList<double> e = {euler[0], euler[1], euler[2]};
            emit sendData(q, e); //发送数据
        }
        else {
            qDebug() << "failed to get imu data";
            QThread::msleep(500);
        }

        QThread::msleep(10); //睡眠10ms
    }
}
