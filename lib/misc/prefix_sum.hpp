#pragma once
#include <bits/stdc++.h>

namespace vc {

// 一维前缀和。
// 用法：
//   prefix_sum<long long> ps(a);
//   ps.sum(l, r); // [l, r)
//   ps[i];        // [0, i)
template <class T>
struct prefix_sum {
    std::vector<T> s; // s[i] = [0, i) 的和

    prefix_sum() = default;

    explicit prefix_sum(const std::vector<T>& a) : s(a.size() + 1, T{}) {
        for (int i = 0; i < (int)a.size(); ++i) s[i + 1] = s[i] + a[i];
    }

    T sum(int l, int r) const { // [l, r)
        return s[r] - s[l];
    }

    T operator[](int i) const { // [0, i)
        return s[i];
    }

    int size() const {
        return (int)s.size() - 1;
    }
};

// 二维前缀和。
// 用法：
//   prefix_sum2d<long long> ps(a);
//   ps.sum(x1, y1, x2, y2); // [x1, x2) * [y1, y2)
template <class T>
struct prefix_sum2d {
    int h, w; // 行数、列数
    std::vector<std::vector<T>> s; // 二维前缀和

    prefix_sum2d() : h(0), w(0) {}

    explicit prefix_sum2d(const std::vector<std::vector<T>>& a)
        : h((int)a.size()), w(h ? (int)a[0].size() : 0),
          s(h + 1, std::vector<T>(w + 1, T{})) {
        for (int i = 0; i < h; ++i)
            for (int j = 0; j < w; ++j)
                s[i + 1][j + 1] = a[i][j] + s[i][j + 1] + s[i + 1][j] - s[i][j];
    }

    T sum(int x1, int y1, int x2, int y2) const { // [x1, x2) * [y1, y2)
        return s[x2][y2] - s[x1][y2] - s[x2][y1] + s[x1][y1];
    }
};

} // namespace vc
