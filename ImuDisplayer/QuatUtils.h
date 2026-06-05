#ifndef __QUAT_UTILS_H__
#define __QUAT_UTILS_H__

#include <array>
#include <cmath>
#include <stdexcept>

// 四元数表示为 std::array<double,4>，顺序 [w, x, y, z]
namespace QuatUtils {

    inline std::array<double, 4> conj(const std::array<double, 4>& q) {
        return { q[0], -q[1], -q[2], -q[3] };
    }

    inline std::array<double, 4> mul(const std::array<double, 4>& q1, const std::array<double, 4>& q2) {
        double w1 = q1[0], x1 = q1[1], y1 = q1[2], z1 = q1[3];
        double w2 = q2[0], x2 = q2[1], y2 = q2[2], z2 = q2[3];
        return {
            w1 * w2 - x1 * x2 - y1 * y2 - z1 * z2,
            w1 * x2 + x1 * w2 + y1 * z2 - z1 * y2,
            w1 * y2 - x1 * z2 + y1 * w2 + z1 * x2,
            w1 * z2 + x1 * y2 - y1 * x2 + z1 * w2
        };
    }

    // 用四元数旋转向量 v
    inline std::array<double, 3> rotate(const std::array<double, 3>& v, const std::array<double, 4>& q) {
        auto q_conj = conj(q);
        std::array<double, 4> v_q = { 0, v[0], v[1], v[2] };
        auto res = mul(mul(q, v_q), q_conj);
        return { res[1], res[2], res[3] };
    }

    inline std::array<double, 4> normalize(const std::array<double, 4>& q) {
        double norm = std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
        if (norm < 1e-12) throw std::logic_error("Quaternion norm is zero");
        return { q[0] / norm, q[1] / norm, q[2] / norm, q[3] / norm };
    }

    // 四元数转欧拉角 (pitch, roll, yaw)
    inline std::array<double, 3> toEuler(const std::array<double, 4>& q) {
        double w = q[0], x = q[1], y = q[2], z = q[3];
        double pitch = std::asin(2.0 * (w * y - z * x));
        double roll = std::atan2(2.0 * (w * x + y * z), 1.0 - 2.0 * (x * x + y * y));
        double yaw = std::atan2(2.0 * (w * z + x * y), 1.0 - 2.0 * (y * y + z * z));
        return { pitch, roll, yaw };
    }

    // 由欧拉角增量（小角度）构造四元数，顺序：先绕X，再绕Y，再绕Z
    inline std::array<double, 4> fromEulerDelta(const std::array<double, 3>& delta) {
        double rx = delta[0], ry = delta[1], rz = delta[2];
        double cx = std::cos(rx / 2), sx = std::sin(rx / 2);
        double cy = std::cos(ry / 2), sy = std::sin(ry / 2);
        double cz = std::cos(rz / 2), sz = std::sin(rz / 2);
        // 先绕X，再绕Y，最后绕Z
        auto qx = std::array<double, 4>{ cx, sx, 0, 0 };
        auto qy = std::array<double, 4>{ cy, 0, sy, 0 };
        auto qz = std::array<double, 4>{ cz, 0, 0, sz };
        return mul(mul(qx, qy), qz);  // 注意顺序：q = qz * qy * qx ？实际取决于定义，这里与Python一致
    }

}

#endif