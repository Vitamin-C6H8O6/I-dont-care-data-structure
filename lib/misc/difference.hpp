#pragma once
#include <bits/stdc++.h>

namespace vc {

// 一维差分：区间加，最后 build 出数组。
// 用法：
//   difference<long long> d(n);
//   d.add(l, r, x); // [l, r)
//   auto a = d.build();
template <class T>
struct difference {
    int n; // 长度
    std::vector<T> d; // 差分数组

    explicit difference(int n_ = 0) : n(n_), d(n_ + 1, T{}) {}

    void add(int l, int r, T x) { // [l, r)
        d[l] += x;
        d[r] -= x;
    }

    std::vector<T> build() const {
        std::vector<T> a(n);
        T cur{};
        for (int i = 0; i < n; ++i) {
            cur += d[i];
            a[i] = cur;
        }
        return a;
    }
};

// 二维差分：矩形加，最后 build 出矩阵。
// 用法：
//   difference2d<long long> d(h, w);
//   d.add(x1, y1, x2, y2, v); // [x1, x2) * [y1, y2)
//   auto a = d.build();
template <class T>
struct difference2d {
    int h, w; // 行数、列数
    std::vector<std::vector<T>> d; // 二维差分

    difference2d(int h_ = 0, int w_ = 0)
        : h(h_), w(w_), d(h_ + 2, std::vector<T>(w_ + 2, T{})) {}

    void add(int x1, int y1, int x2, int y2, T v) {
        ++x1;
        ++y1;
        ++x2;
        ++y2;
        d[x1][y1] += v;
        d[x2][y1] -= v;
        d[x1][y2] -= v;
        d[x2][y2] += v;
    }

    std::vector<std::vector<T>> build() const {
        auto s = d;
        for (int i = 1; i <= h; ++i)
            for (int j = 1; j <= w; ++j)
                s[i][j] += s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1];

        std::vector<std::vector<T>> a(h, std::vector<T>(w));
        for (int i = 0; i < h; ++i)
            for (int j = 0; j < w; ++j)
                a[i][j] = s[i + 1][j + 1];
        return a;
    }
};

} // namespace vc
