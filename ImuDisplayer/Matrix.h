#ifndef __MATRIX_H__
#define __MATRIX_H__

#include <initializer_list>
#include <exception>
#include <cmath>
#include <algorithm>
#include <utility>
#include <stdexcept>

template <size_t R, size_t C> class Matrix
{
public:
    double arr[R][C];

    Matrix(double val = 0) {
        for (size_t i = 0; i < R; i++) {
            for (size_t j = 0; j < C; j++) {
                arr[i][j] = val;
            }
        }
    }
    Matrix(const Matrix<R, C>& matrix) {
        for (size_t i = 0; i < R; i++) {
            for (size_t j = 0; j < C; j++) {
                arr[i][j] = matrix.arr[i][j];
            }
        }
    }
    Matrix(const std::initializer_list<std::initializer_list<double>>& vals) {
        auto it = vals.begin();
        for (size_t i = 0; i < R; i++) {
            auto itt = it->begin();
            for (size_t j = 0; j < C; j++) {
                arr[i][j] = *itt;
                itt++;
            }
            it++;
        }
    }
    ~Matrix() {}

    inline double* operator[](const size_t idx) { //按索引获取某行数组
        return arr[idx];
    }
    inline const double* operator[](const size_t idx) const {
        return arr[idx];
    }

    inline double& operator()(const size_t r, const size_t c) { //获取某个元素
        return arr[r][c];
    }
    inline const double& operator()(const size_t r, const size_t c) const { //获取某个元素
        return arr[r][c];
    }

    Matrix<R, C>& operator=(const Matrix<R, C>& matrix) {
        for (size_t i = 0; i < R; i++) {
            for (size_t j = 0; j < C; j++) {
                arr[i][j] = matrix.arr[i][j];
            }
        }
        return *this;
    }

    Matrix<R, C>& operator+=(const Matrix<R, C>& matrix) {
        for (size_t i = 0; i < R; i++) {
            for (size_t j = 0; j < C; j++) {
                arr[i][j] += matrix.arr[i][j];
            }
        }
        return *this;
    }

    Matrix<R, C>& operator-=(const Matrix<R, C>& matrix) {
        for (size_t i = 0; i < R; i++) {
            for (size_t j = 0; j < C; j++) {
                arr[i][j] -= matrix.arr[i][j];
            }
        }
        return *this;
    }

    Matrix<R, C>& operator*=(double val) {
        for (size_t i = 0; i < R; i++) {
            for (size_t j = 0; j < C; j++) {
                arr[i][j] *= val;
            }
        }
        return *this;
    }

    Matrix<R, C>& operator/=(double val) {
        for (size_t i = 0; i < R; i++) {
            for (size_t j = 0; j < C; j++) {
                arr[i][j] /= val;
            }
        }
        return *this;
    }

    Matrix<R, C> operator+(const Matrix<R, C>& matrix) const {
        Matrix<R, C>res = *this;
        res += matrix;
        return res;
    }

    Matrix<R, C> operator-(const Matrix<R, C>& matrix) const {
        Matrix<R, C>res = *this;
        res -= matrix;
        return res;
    }

    Matrix<R, C> operator*(double val) const {
        Matrix<R, C>res = *this;
        res *= val;
        return res;
    }

    Matrix<R, C> operator/(double val) const {
        Matrix<R, C>res = *this;
        res /= val;
        return res;
    }



    template<size_t K> static Matrix<R, K> dot(const Matrix<R, C>& m1, const Matrix<C, K>& m2) {
        Matrix<R, K> res;
        for (size_t i = 0; i < R; ++i) {
            for (size_t j = 0; j < K; ++j) {
                for (size_t k = 0; k < C; ++k) {
                    res.arr[i][j] += m1.arr[i][k] * m2.arr[k][j];
                }
            }
        }
        return res;
    }

    template<size_t K> Matrix<R, K> dot(const Matrix<C, K>& mat) const { //点乘，当做双目运算符使用
        return dot(*this, mat);
    }
    template<size_t K> Matrix<R, K> operator*(const Matrix<C, K>& mat) const { //为了兼容性，也可以用乘号表示点乘
        return dot(*this, mat);
    }

    Matrix<C, R> t() const { //转置
        Matrix<C, R> res;
        for (size_t i = 0; i < R; ++i) {
            for (size_t j = 0; j < C; ++j) {
                res.arr[j][i] = arr[i][j];
            }
        }
        return res;
    }

    Matrix<R, C> invLU() const { //使用LU分解求逆
        // 矩阵阶数
        const size_t n = R;

        // 1. 复制原矩阵（用于 LU 分解，避免修改原对象）
        double A[R][R] = { 0 };
        for (size_t i = 0; i < n; ++i)
            for (size_t j = 0; j < n; ++j)
                A[i][j] = arr[i][j];

        // 2. 记录行交换（置换矩阵）
        size_t pivot[R];
        for (size_t i = 0; i < n; ++i) pivot[i] = i;

        // 3. LU 分解（Doolittle 方法 + 部分选主元）
        //    L 为单位下三角（对角线为 1），U 为上三角，存储在同一个矩阵中
        //    实际上 L 严格下三角部分存放在 U 矩阵的下三角，U 的对角线和上三角部分保持原位
        for (size_t k = 0; k < n; ++k) {
            // 选主元：寻找第 k 列绝对值最大的行
            size_t maxRow = k;
            double maxVal = fabs(A[k][k]);
            for (size_t i = k + 1; i < n; ++i) {
                if (fabs(A[i][k]) > maxVal) {
                    maxVal = fabs(A[i][k]);
                    maxRow = i;
                }
            }
            if (maxVal < 1e-12) {
                throw std::logic_error("Matrix is singular (LU decomposition failed)");
            }
            // 交换行
            if (maxRow != k) {
                std::swap(pivot[k], pivot[maxRow]);
                for (size_t j = 0; j < n; ++j) {
                    std::swap(A[k][j], A[maxRow][j]);
                }
            }

            // 消元
            for (size_t i = k + 1; i < n; ++i) {
                double factor = A[i][k] / A[k][k];
                A[i][k] = factor;                       // 存储 L 的严格下三角部分
                for (size_t j = k + 1; j < n; ++j) {
                    A[i][j] -= factor * A[k][j];        // 更新 U 的剩余部分
                }
            }
        }
        // 此时：
        //   U 的对角线和上三角存储在 A[i][j] (i <= j)
        //   L 的严格下三角存储在 A[i][j] (i > j)，且 L 的对角线为 1

        // 4. 求解逆矩阵：A * X = I  ->  (L * U) * X = P * I
        //    对每个列向量 e_j，先解 L * y = P * e_j，再解 U * x = y
        Matrix<R, R> invMat(0.0);

        // 临时向量
        double y[R] = { 0 }, x[R] = { 0 };

        for (size_t col = 0; col < n; ++col) {
            // 构造右端项 b = P * e_col （即对单位矩阵的第 col 列应用行置换）
            double b[n];
            for (size_t i = 0; i < n; ++i) {
                b[i] = (pivot[i] == col) ? 1.0 : 0.0;
            }

            // 前代：解 L * y = b （L 为单位下三角，对角线为 1）
            for (size_t i = 0; i < n; ++i) {
                double sum = 0.0;
                for (size_t j = 0; j < i; ++j) {
                    sum += A[i][j] * y[j];   // A[i][j] 存的是 L[i][j]
                }
                y[i] = b[i] - sum;
            }

            // 回代：解 U * x = y （U 存储在上三角部分 A[i][j], i <= j）
            for (size_t i = n; i-- > 0; ) {
                double sum = 0.0;
                for (size_t j = i + 1; j < n; ++j) {
                    sum += A[i][j] * x[j];
                }
                x[i] = (y[i] - sum) / A[i][i];
            }

            // 将解向量 x 赋给逆矩阵的第 col 列
            for (size_t i = 0; i < n; ++i) {
                invMat.arr[i][col] = x[i];
            }
        }

        return invMat;
    }

    Matrix<R, C> inv() const { //方阵求逆
        static_assert(R == C, "Matrix must be square"); // 编译期检查

        //1x1直接返回其倒数
        if (R == 1) {
            double a = arr[0][0];
            if (a == 0) throw std::logic_error("0 occured");
            else {
                return Matrix<R, C>({ {1 / a} });
            }
        }

        //2x2直接使用公式
        if (R == 2) {
            double a = arr[0][0], b = arr[0][1], c = arr[1][0], d = arr[1][1];
            double k = a * d - b * c;
            if (k == 0) throw std::logic_error("0 occured");
            else {
                k = 1 / k;
                return Matrix<R, C>({ {k * d, -k * b}, {-k * c, k * a} });
            }
        }

        //3x3使用伴随矩阵
        else if (R == 3) {
            double a11 = arr[0][0], a12 = arr[0][1], a13 = arr[0][2];
            double a21 = arr[1][0], a22 = arr[1][1], a23 = arr[1][2];
            double a31 = arr[2][0], a32 = arr[2][1], a33 = arr[2][2];
            double k = a11 * a22 * a33 + a12 * a23 * a31 + a13 * a21 * a32 - a13 * a22 * a31 - a23 * a32 * a11 - a33 * a12 * a21;
            if (k == 0) throw std::logic_error("0 occured");
            else {
                k = 1 / k;
                return Matrix<R, C>({
                    {k * (a22 * a33 - a23 * a32), k * (a23 * a31 - a21 * a33), k * (a21 * a32 - a22 * a31)},
                    {k * (a13 * a32 - a12 * a33), k * (a11 * a33 - a13 * a31), k * (a12 * a31 - a11 * a32)},
                    {k * (a12 * a23 - a13 * a22), k * (a13 * a21 - a11 * a23), k * (a11 * a22 - a12 * a21)}
                    });
            }
        }

        //3x3以上用LU分解
        else {
            return invLU();
        }


        return Matrix<R, C>();
    }

    static Matrix<R, C> eye() { //单位矩阵，如果不是方阵，则多出来的行或列全为0
        Matrix<R, C> res;
        size_t n = R;
        if (n > C) n = C;
        for (size_t i = 0; i < n; ++i) {
            res[i][i] = 1;
        }
        return res;
    }
};


#endif