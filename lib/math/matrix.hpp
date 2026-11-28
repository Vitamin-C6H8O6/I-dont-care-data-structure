#pragma once
#include <bits/stdc++.h>

namespace vc {

namespace matrix_detail {

template <class T>
bool is_zero(const T& x) {
    if constexpr (std::is_floating_point<T>::value)
        return std::abs(x) < 1e-12L; // 浮点消元用绝对误差
    else
        return x == T{};
}

} // namespace matrix_detail

// 矩阵：乘法、快速幂；det/solve_linear 要求 T 是域（modint/浮点）。
// 乘法 O(nmk)，快速幂 O(n^3 log e)，行列式/高斯 O(n^3)。
template <class T>
struct matrix {
    int n, m; // 行数、列数
    std::vector<std::vector<T>> a;

    matrix() : n(0), m(0) {}
    matrix(int n_, int m_, T v = T{})
        : n(n_), m(m_), a(n_, std::vector<T>(m_, v)) {}
    explicit matrix(std::vector<std::vector<T>> a_)
        : n((int)a_.size()), m(n ? (int)a_[0].size() : 0), a(std::move(a_)) {}

    static matrix identity(int n) {
        matrix r(n, n);
        for (int i = 0; i < n; ++i) r.a[i][i] = T{1};
        return r;
    }

    matrix operator*(const matrix& b) const {
        assert(m == b.n); // 维度必须匹配
        matrix c(n, b.m);
        for (int i = 0; i < n; ++i)
            for (int k = 0; k < m; ++k) {
                if (a[i][k] == T{}) continue;
                for (int j = 0; j < b.m; ++j)
                    c.a[i][j] += a[i][k] * b.a[k][j];
            }
        return c;
    }

    // 方阵快速幂；要求 e >= 0。
    matrix pow(long long e) const {
        assert(n == m && e >= 0);
        matrix r = identity(n), x = *this;
        while (e) {
            if (e & 1) r = r * x;
            x = x * x;
            e >>= 1;
        }
        return r;
    }
};

// 行列式；T 需支持除法（modint / 浮点）。
template <class T>
T determinant(matrix<T> a) {
    assert(a.n == a.m);
    int n = a.n;
    T res = T{1};
    for (int i = 0; i < n; ++i) {
        int p = i;
        while (p < n && matrix_detail::is_zero(a.a[p][i])) ++p;
        if (p == n) return T{};
        if (p != i) {
            std::swap(a.a[p], a.a[i]);
            res = -res;
        }
        res *= a.a[i][i];
        T inv = T{1} / a.a[i][i];
        for (int j = i + 1; j < n; ++j) {
            T f = a.a[j][i] * inv;
            for (int k = i; k < n; ++k)
                a.a[j][k] -= f * a.a[i][k];
        }
    }
    return res;
}

// 行列式，模任意 mod（不要求 mod 是质数）。
inline long long determinant_mod(matrix<long long> a, long long mod) {
    assert(a.n == a.m && mod >= 1);
    int n = a.n;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            a.a[i][j] %= mod;
            if (a.a[i][j] < 0) a.a[i][j] += mod;
        }

    long long res = 1 % mod;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            while (a.a[i][i]) {
                long long d = a.a[j][i] / a.a[i][i];
                for (int k = i; k < n; ++k) {
                    a.a[j][k] = (a.a[j][k] - (__int128)d * a.a[i][k]) % mod;
                    if (a.a[j][k] < 0) a.a[j][k] += mod;
                }
                std::swap(a.a[i], a.a[j]);
                res = -res;
            }
            std::swap(a.a[i], a.a[j]);
            res = -res;
        }
        res = (__int128)res * a.a[i][i] % mod;
        if (res < 0) res += mod;
    }
    return res;
}

// 解 Ax=b；有唯一解返回 x，否则 nullopt。T 需支持除法。
template <class T>
std::optional<std::vector<T>> solve_linear(matrix<T> a, std::vector<T> b) {
    assert(a.n == (int)b.size());
    int n = a.n, m = a.m, row = 0;
    std::vector<int> where(m, -1);
    for (int col = 0; col < m && row < n; ++col) {
        int sel = -1;
        for (int r = row; r < n; ++r)
            if (!matrix_detail::is_zero(a.a[r][col])) {
                sel = r;
                break;
            }
        if (sel == -1) continue;
        std::swap(a.a[sel], a.a[row]);
        std::swap(b[sel], b[row]);

        T inv = T{1} / a.a[row][col];
        for (int c = col; c < m; ++c) a.a[row][c] *= inv;
        b[row] *= inv;
        for (int r = 0; r < n; ++r) {
            if (r == row || matrix_detail::is_zero(a.a[r][col])) continue;
            T f = a.a[r][col];
            for (int c = col; c < m; ++c) a.a[r][c] -= f * a.a[row][c];
            b[r] -= f * b[row];
        }
        where[col] = row++;
    }

    for (int r = row; r < n; ++r)
        if (!matrix_detail::is_zero(b[r])) return std::nullopt;
    if (row < m) return std::nullopt; // 无穷多解
    std::vector<T> x(m);
    for (int c = 0; c < m; ++c) x[c] = b[where[c]];
    return x;
}

} // namespace vc
