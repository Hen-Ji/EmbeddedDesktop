#ifndef __QUAT_EKF_H__
#define __QUAT_EKF_H__

#include "Matrix.h"
#include "QuatUtils.h"
#include <array>

class QuatEKF {
public:
    // dt: 采样间隔(s)，Q: 过程噪声协方差(3x3)，R: 观测噪声协方差(3x3)
    // initQuat: 初始四元数，initP: 初始误差协方差(4x4)
    QuatEKF(double dt,
        const Matrix<3, 3>& Q,
        const Matrix<3, 3>& R,
        const std::array<double, 4>& initQuat,
        const Matrix<4, 4>& initP)
        : dt_(dt), Q_(Q), R_(R), X_(initQuat), P_(initP) {}

    // 预测步骤：给定角速度（三轴，单位 rad/s），更新状态和协方差
    void predict(const std::array<double, 3>& gyro, double dt = 0) {
        if(dt != 0) dt_ = dt;
        // 1. 计算增量四元数并积分
        std::array<double, 3> delta = { gyro[0] * dt_, gyro[1] * dt_, gyro[2] * dt_ };
        auto dq = QuatUtils::fromEulerDelta(delta);
        X_ = QuatUtils::normalize(QuatUtils::mul(X_, dq));

        // 2. 计算雅可比矩阵 F (4x4)
        double rx = gyro[0], ry = gyro[1], rz = gyro[2];
        Matrix<4, 4> F = Matrix<4, 4>::eye();
        Matrix<4, 4> Omega;
        Omega[0][0] = 0;    Omega[0][1] = -rx; Omega[0][2] = -ry; Omega[0][3] = -rz;
        Omega[1][0] = rx;   Omega[1][1] = 0;   Omega[1][2] = rz; Omega[1][3] = -ry;
        Omega[2][0] = ry;   Omega[2][1] = -rz; Omega[2][2] = 0;   Omega[2][3] = rx;
        Omega[3][0] = rz;   Omega[3][1] = ry; Omega[3][2] = -rx; Omega[3][3] = 0;
        F += Omega * (0.5 * dt_);

        // 3. 计算噪声传播矩阵 G (4x3)
        double qw = X_[0], qx = X_[1], qy = X_[2], qz = X_[3];
        Matrix<4, 3> G;
        G[0][0] = -qx; G[0][1] = -qy; G[0][2] = -qz;
        G[1][0] = qw; G[1][1] = -qz; G[1][2] = qy;
        G[2][0] = qz; G[2][1] = qw; G[2][2] = -qx;
        G[3][0] = -qy; G[3][1] = qx; G[3][2] = qw;
        G *= (0.5 * dt_);

        // 4. 更新先验协方差
        auto F_P = F * P_;
        auto P_pred = F_P * F.t();
        auto G_Q = G * Q_;
        auto G_Q_Gt = G_Q * G.t();
        P_ = P_pred + G_Q_Gt;
    }

    // 更新步骤：给定加速度计测量的重力向量（机体坐标系），修正状态和协方差
    void update(const std::array<double, 3>& accGravity) {
        // 1. 预测的重力向量（世界重力 [0,0,-1] 旋转到机体）
        std::array<double, 3> worldGravity = { 0, 0, -1 };
        auto predictedGravity = QuatUtils::rotate(worldGravity, QuatUtils::conj(X_));

        // 2. 观测残差
        Matrix<3, 1> Z;
        Z[0][0] = accGravity[0]; Z[1][0] = accGravity[1]; Z[2][0] = accGravity[2];
        Matrix<3, 1> h;
        h[0][0] = predictedGravity[0]; h[1][0] = predictedGravity[1]; h[2][0] = predictedGravity[2];
        auto Y = Z - h;

        // 3. 计算观测雅可比 H (3x4)
        double qw = X_[0], qx = X_[1], qy = X_[2], qz = X_[3];
        Matrix<3, 4> H;
        H[0][0] = 2 * qy; H[0][1] = -2 * qz; H[0][2] = 2 * qw; H[0][3] = -2 * qx;
        H[1][0] = -2 * qx; H[1][1] = -2 * qw; H[1][2] = -2 * qz; H[1][3] = -2 * qy;
        H[2][0] = 0;    H[2][1] = 4 * qx; H[2][2] = 4 * qy; H[2][3] = 0;

        // 4. 计算卡尔曼增益
        auto H_P = H * P_;
        auto S = H_P * H.t() + R_;
        auto K = (P_ * H.t()) * S.inv();  // P_ * H^T * S^{-1}

        // 5. 更新状态（四元数）
        auto K_Y = K * Y;
        for (size_t i = 0; i < 4; ++i) {
            X_[i] += K_Y[i][0];
        }
        X_ = QuatUtils::normalize(X_);

        // 6. 更新协方差
        auto KH = K * H;
        P_ = (Matrix<4, 4>::eye() - KH) * P_;
    }

    // 获取当前估计四元数
    std::array<double, 4> getQuaternion() const { return X_; }
    // 获取当前估计欧拉角 (pitch, roll, yaw)
    std::array<double, 3> getEuler() const { return QuatUtils::toEuler(X_); }

private:
    double dt_;
    Matrix<3, 3> Q_, R_;
    std::array<double, 4> X_;   // 状态四元数
    Matrix<4, 4> P_;            // 误差协方差矩阵
};

#endif