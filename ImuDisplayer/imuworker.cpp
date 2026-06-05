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

ImuWorker::ImuWorker(QObject *parent) : QObject(parent) {}

ImuWorker::~ImuWorker() {
    stop();
}

double ImuWorker::qx() const { QMutexLocker l(&mutex); return mqx; }
double ImuWorker::qy() const { QMutexLocker l(&mutex); return mqy; }
double ImuWorker::qz() const { QMutexLocker l(&mutex); return mqz; }
double ImuWorker::qw() const { QMutexLocker l(&mutex); return mqw; }

double ImuWorker::roll() const { QMutexLocker l(&mutex); return mroll; }
double ImuWorker::pitch() const { QMutexLocker l(&mutex); return mpitch; }
double ImuWorker::yaw() const { QMutexLocker l(&mutex); return myaw; }

void ImuWorker::start() {
    bool expected = false;
    if(!running.compare_exchange_strong(expected, true)) return;

    workerThread = std::thread([this]() {
        double dt = 0;

        while(running) {

            // Try to read device; if fails, simulate
            bool haveDevice = false;
            QFile dev("/dev/mpu6050");
            if(dev.open(QIODevice::ReadOnly)) {
                QByteArray b = dev.read(20);
                if(b.size() >= 20) {
                    mpu6050_data data;
                    std::memcpy(&data, b.constData(), 20);
                    
                    int64_t t_us = data.time; //获取间隔时间
                    static int64_t pre_t = t_us;
                    dt = (t_us - pre_t) * 0.000001;
                    pre_t = t_us;


                    // read accelerometer (s16)
                    int16_t ax_raw = 0, ay_raw = 0, az_raw = 0;
                    std::memcpy(&ax_raw, b.constData() + 8, 2);
                    std::memcpy(&ay_raw, b.constData() + 10, 2);
                    std::memcpy(&az_raw, b.constData() + 12, 2);
                    // read gyro (s16)
                    int16_t gx_raw = 0, gy_raw = 0, gz_raw = 0;
                    std::memcpy(&gx_raw, b.constData() + 14, 2);
                    std::memcpy(&gy_raw, b.constData() + 16, 2);
                    std::memcpy(&gz_raw, b.constData() + 18, 2);

                    // convert to physical units
                    // accel: unit comment in driver says 1/4096 g
                    double ax_g = double(ax_raw) / 4096.0;
                    double ay_g = double(ay_raw) / 4096.0;
                    double az_g = double(az_raw) / 4096.0;
                    // gyro: unit comment says 1/32.768 deg/s
                    double gx_dps = double(gx_raw) / 32.768;
                    double gy_dps = double(gy_raw) / 32.768;
                    double gz_dps = double(gz_raw) / 32.768;

                    // convert gyro to rad/s
                    const double deg2rad = M_PI/180.0;
                    double gx = gx_dps * deg2rad;
                    double gy = gy_dps * deg2rad;
                    double gz = gz_dps * deg2rad;

                    // normalize accel to get gravity direction
                    double acc_norm = std::sqrt(ax_g*ax_g + ay_g*ay_g + az_g*az_g);
                    if(acc_norm < 1e-6) acc_norm = 1.0;
                    double ax = ax_g / acc_norm;
                    double ay = ay_g / acc_norm;
                    double az = az_g / acc_norm;

                    // update orientation: integrate gyro then correct toward accel
                    // quaternion integration
                    QMutexLocker l(&mutex);
                    // current quaternion
                    double qx = mqx, qy = mqy, qz = mqz, qw = mqw;
                    // omega quaternion
                    double omx = gx, omy = gy, omz = gz;
                    // q_dot = 0.5 * q * omega_quat
                    double dx =  0.5*( qw*omx + qy*omz - qz*omy );
                    double dy =  0.5*( qw*omy - qx*omz + qz*omx );
                    double dz =  0.5*( qw*omz + qx*omy - qy*omx );
                    double dw = -0.5*( qx*omx + qy*omy + qz*omz );
                    // integrate
                    qx += dx * dt;
                    qy += dy * dt;
                    qz += dz * dt;
                    qw += dw * dt;
                    // normalize
                    double qnorm = std::sqrt(qx*qx + qy*qy + qz*qz + qw*qw);
                    qx/=qnorm; qy/=qnorm; qz/=qnorm; qw/=qnorm;

                    // accelerometer correction (complementary-like)
                    // compute gravity direction from quaternion (0,0,1) transformed
                    double gx_est = 2*(qx*qz - qw*qy);
                    double gy_est = 2*(qw*qx + qy*qz);
                    double gz_est = qw*qw - qx*qx - qy*qy + qz*qz;
                    // error = measured x cross estimated
                    double ex = (ay*gz_est - az*gy_est);
                    double ey = (az*gx_est - ax*gz_est);
                    double ez = (ax*gy_est - ay*gx_est);
                    // correction gain
                    const double Kp = 0.6; // proportional gain
                    // apply correction to gyro
                    omx += Kp * ex;
                    omy += Kp * ey;
                    omz += Kp * ez;

                    // re-integrate with correction (small step)
                    dx =  0.5*( qw*omx + qy*omz - qz*omy );
                    dy =  0.5*( qw*omy - qx*omz + qz*omx );
                    dz =  0.5*( qw*omz + qx*omy - qy*omx );
                    dw = -0.5*( qx*omx + qy*omy + qz*omz );
                    qx += dx * dt;
                    qy += dy * dt;
                    qz += dz * dt;
                    qw += dw * dt;
                    qnorm = std::sqrt(qx*qx + qy*qy + qz*qz + qw*qw);
                    mqx = qx/qnorm; mqy = qy/qnorm; mqz = qz/qnorm; mqw = qw/qnorm;
                    updateEulerFromQuat();
                    l.unlock();

                    haveDevice = true;
                }
                dev.close();
            }

            if(!haveDevice) {
                // fallback: small automated motion so UI is lively
                double ang = dt * M_PI/12.0;
                double ax = 0, ay = sin(ang/2.0), az = 0, aw = cos(ang/2.0);
                QMutexLocker l(&mutex);
                double x = mqx, y = mqy, z = mqz, w = mqw;
                double nx = w*ax + x*aw + y*az - z*ay;
                double ny = w*ay - x*az + y*aw + z*ax;
                double nz = w*az + x*ay - y*ax + z*aw;
                double nw = w*aw - x*ax - y*ay - z*az;
                double norm = std::sqrt(nx*nx + ny*ny + nz*nz + nw*nw);
                mqx = nx / norm; mqy = ny / norm; mqz = nz / norm; mqw = nw / norm;
                updateEulerFromQuat();
                l.unlock();

                QMetaObject::invokeMethod(this, "emitQuaternion", Qt::QueuedConnection);
                QMetaObject::invokeMethod(this, "emitEuler", Qt::QueuedConnection);
            } else {
                QMetaObject::invokeMethod(this, "emitQuaternion", Qt::QueuedConnection);
                QMetaObject::invokeMethod(this, "emitEuler", Qt::QueuedConnection);
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
    });
}

void ImuWorker::stop() {
    bool expected = true;
    if(!running.compare_exchange_strong(expected, false)) return;
    if(workerThread.joinable()) workerThread.join();
}

// helper invokables to emit signals on main thread
void ImuWorker::emitQuaternion() { emit quaternionChanged(); }
void ImuWorker::emitEuler() { emit eulerChanged(); }

void ImuWorker::stepEKF(double dt) {
    // Placeholder EKF step: in a real system you'd read accel/gyro, run prediction and update
    QMutexLocker l(&mutex);
    // Slight decay to simulate stabilization
    mqx = mqx * 0.999 + 0.0005;
    mqy = mqy * 0.999 + 0.0001;
    mqz = mqz * 0.999 - 0.0003;
    mqw = mqw * 0.9999 + 0.0;
    double norm = std::sqrt(mqx*mqx + mqy*mqy + mqz*mqz + mqw*mqw);
    mqx/=norm; mqy/=norm; mqz/=norm; mqw/=norm;
    updateEulerFromQuat();
}

void ImuWorker::updateEulerFromQuat() {
    // Convert quaternion to roll/pitch/yaw (radians)
    double x = mqx, y = mqy, z = mqz, w = mqw;
    // roll (x-axis rotation)
    double sinr_cosp = 2*(w*x + y*z);
    double cosr_cosp = 1 - 2*(x*x + y*y);
    mroll = std::atan2(sinr_cosp, cosr_cosp);
    // pitch (y-axis)
    double sinp = 2*(w*y - z*x);
    if(std::fabs(sinp) >= 1)
        mpitch = (sinp >= 0) ? (M_PI/2) : (-M_PI/2);
    else
        mpitch = std::asin(sinp);
    // yaw (z-axis)
    double siny_cosp = 2*(w*z + x*y);
    double cosy_cosp = 1 - 2*(y*y + z*z);
    myaw = std::atan2(siny_cosp, cosy_cosp);
}
