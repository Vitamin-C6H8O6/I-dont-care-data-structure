#pragma once
#include <bits/stdc++.h>

namespace vc {

// 一维树状数组：单点加，前缀/区间和。
// 用法：
//   fenwick fw(n);
//   fw.add(i, x);
//   fw.sum(l, r); // [l, r)
struct fenwick {
    int n; // 下标范围 [0, n)
    std::vector<long long> bit; // 1-indexed BIT

    explicit fenwick(int n_ = 0) : n(n_), bit(n_ + 1, 0) {}

    explicit fenwick(const std::vector<long long>& a) : fenwick((int)a.size()) {
        for (int i = 0; i < n; ++i) add(i, a[i]);
    }

    void add(int i, long long x) { // a[i] += x
        for (++i; i <= n; i += i & -i) bit[i] += x;
    }

    long long sum(int i) const { // [0, i)
        long long s = 0;
        for (; i > 0; i -= i & -i) s += bit[i];
        return s;
    }

    long long sum(int l, int r) const { // [l, r)
        return sum(r) - sum(l);
    }

    // 最小的 0-based pos，使 sum[0, pos] >= k。
    // 要求元素非负，k >= 1；不存在时返回 n。
    int kth(long long k) const {
        int pos = 0;
        int pw = 1;
        while (pw <= n) pw <<= 1;
        for (pw >>= 1; pw; pw >>= 1) {
            if (pos + pw <= n && bit[pos + pw] < k) {
                pos += pw;
                k -= bit[pos];
            }
        }
        return pos;
    }
};

// 二维树状数组：单点加，矩形和。
// 用法：
//   fenwick2d fw(h, w);
//   fw.add(x, y, v);
//   fw.sum(x1, y1, x2, y2);
struct fenwick2d {
    int h, w; // 行数、列数
    std::vector<std::vector<long long>> bit; // 1-indexed BIT

    fenwick2d(int h_ = 0, int w_ = 0)
        : h(h_), w(w_), bit(h_ + 1, std::vector<long long>(w_ + 1, 0)) {}

    void add(int x, int y, long long v) { // a[x][y] += v
        for (int i = x + 1; i <= h; i += i & -i)
            for (int j = y + 1; j <= w; j += j & -j)
                bit[i][j] += v;
    }

    long long sum(int x, int y) const { // [0, x) * [0, y)
        long long s = 0;
        for (int i = x; i > 0; i -= i & -i)
            for (int j = y; j > 0; j -= j & -j)
                s += bit[i][j];
        return s;
    }

    long long sum(int x1, int y1, int x2, int y2) const { // [x1, x2) * [y1, y2)
        return sum(x2, y2) - sum(x1, y2) - sum(x2, y1) + sum(x1, y1);
    }
};

// 区间加、区间和的树状数组。
// 用法：
//   fenwick_range fw(n);
//   fw.add(l, r, x);
//   fw.sum(l, r); // [l, r)
struct fenwick_range {
    int n; // 下标范围 [0, n)
    std::vector<long long> b1, b2; // 两个差分 BIT

    explicit fenwick_range(int n_ = 0) : n(n_), b1(n_ + 1, 0), b2(n_ + 1, 0) {}

    explicit fenwick_range(const std::vector<long long>& a)
        : fenwick_range((int)a.size()) {
        for (int i = 0; i < n; ++i) add(i, i + 1, a[i]);
    }

    void add(int l, int r, long long x) { // [l, r)
        add_boundary(l, x);
        add_boundary(r, -x);
    }

    long long sum(int i) const { // [0, i)
        long long s1 = 0, s2 = 0;
        for (int j = i; j > 0; j -= j & -j) {
            s1 += b1[j];
            s2 += b2[j];
        }
        return s1 * i - s2;
    }

    long long sum(int l, int r) const { // [l, r)
        return sum(r) - sum(l);
    }

private:
    void add_boundary(int pos, long long x) {
        for (int i = pos + 1; i <= n; i += i & -i) {
            b1[i] += x;
            b2[i] += x * pos;
        }
    }
};

} // namespace vc
