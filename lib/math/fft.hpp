#pragma once
#include <bits/stdc++.h>

namespace vc {

// 快速傅里叶变换（FFT）：非取模整数 / 实数卷积，O(n log n)。
// 场景：不取模多项式乘法、大整数乘法、字符串通配符匹配、距离和计数。
// 注意：convolution_ll 依赖 double（53 位尾数），建议单点结果绝对值 <= 1e14。
// 用法：
//   auto c = vc::convolution_ll(a, b);
//   auto d = vc::convolution_real(a, b);

namespace fft_detail {

struct cd {
    double x = 0, y = 0;
    cd operator+(const cd& o) const { return {x + o.x, y + o.y}; }
    cd operator-(const cd& o) const { return {x - o.x, y - o.y}; }
    cd operator*(const cd& o) const { return {x * o.x - y * o.y, x * o.y + y * o.x}; }
};

inline void fft(std::vector<cd>& a, bool invert) {
    int n = (int)a.size();
    assert(n > 0 && (n & (n - 1)) == 0); // 长度必须为 2 的幂

    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }

    const double PI = std::acos(-1.0);
    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2 * PI / len * (invert ? -1 : 1);
        cd wlen{std::cos(ang), std::sin(ang)};
        int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            cd w{1, 0};
            for (int j = 0; j < half; ++j) {
                cd u = a[i + j];
                cd v = a[i + j + half] * w;
                a[i + j] = u + v;
                a[i + j + half] = u - v;
                w = w * wlen;
            }
        }
    }

    if (invert) {
        for (cd& x : a) {
            x.x /= n;
            x.y /= n;
        }
    }
}

} // namespace fft_detail

// 实数卷积；空多项式返回空。
inline std::vector<double> convolution_real(const std::vector<double>& a,
                                            const std::vector<double>& b) {
    if (a.empty() || b.empty()) return {};
    int need = (int)a.size() + (int)b.size() - 1;
    int n = 1;
    while (n < need) n <<= 1;

    std::vector<fft_detail::cd> fa(n), fb(n);
    for (int i = 0; i < (int)a.size(); ++i) fa[i].x = a[i];
    for (int i = 0; i < (int)b.size(); ++i) fb[i].x = b[i];

    fft_detail::fft(fa, false);
    fft_detail::fft(fb, false);
    for (int i = 0; i < n; ++i) fa[i] = fa[i] * fb[i];
    fft_detail::fft(fa, true);

    std::vector<double> res(need);
    for (int i = 0; i < need; ++i) res[i] = fa[i].x;
    return res;
}

// 非取模整数卷积（四舍五入）；建议单点结果绝对值 <= 1e14。
inline std::vector<long long> convolution_ll(const std::vector<long long>& a,
                                             const std::vector<long long>& b) {
    if (a.empty() || b.empty()) return {};
    std::vector<double> da(a.begin(), a.end()), db(b.begin(), b.end());
    auto dr = convolution_real(da, db);
    std::vector<long long> res(dr.size());
    for (int i = 0; i < (int)dr.size(); ++i) res[i] = std::llround(dr[i]);
    return res;
}

} // namespace vc
