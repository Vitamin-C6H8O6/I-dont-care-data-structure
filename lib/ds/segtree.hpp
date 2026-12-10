#pragma once
#include <bits/stdc++.h>

namespace vc {

// 通用线段树：单点修改，区间查询。
// 递归版;迭代版见 iter/segtree.hpp。
// 用法：
//   struct sum_monoid {
//       using S = long long;
//       static S op(S a, S b) { return a + b; }
//       static S e() { return 0; }
//   };
//   segtree<sum_monoid> seg(n);
//   seg.set(i, x);
//   seg.prod(l, r); // [l, r)
template <class M>
struct segtree {
    using S = typename M::S;

    int n; // 元素个数
    std::vector<S> d; // 完全二叉树节点

    segtree() : n(0) {}

    explicit segtree(int n_) : n(n_), d(4 * n_ + 4, M::e()) {}

    explicit segtree(const std::vector<S>& a)
        : n((int)a.size()), d(4 * n + 4, M::e()) {
        if (n) build(1, 0, n, a);
    }

    void set(int p, S x) { // 单点赋值
        assert(0 <= p && p < n); // 下标不能越界
        set(1, 0, n, p, x);
    }

    S get(int p) const { // 单点取值
        assert(0 <= p && p < n); // 下标不能越界
        return prod(p, p + 1);
    }

    S prod(int l, int r) const { // [l, r)
        assert(0 <= l && r <= n); // 区间不能越界
        if (l >= r) return M::e();
        return prod(1, 0, n, l, r);
    }

    S all_prod() const { // 整个区间
        return prod(0, n);
    }

private:
    void build(int p, int l, int r, const std::vector<S>& a) {
        if (r - l == 1) {
            d[p] = a[l];
            return;
        }
        int m = (l + r) >> 1;
        build(p << 1, l, m, a);
        build(p << 1 | 1, m, r, a);
        d[p] = M::op(d[p << 1], d[p << 1 | 1]);
    }

    void set(int p, int l, int r, int pos, S x) {
        if (r - l == 1) {
            d[p] = x;
            return;
        }
        int m = (l + r) >> 1;
        if (pos < m) set(p << 1, l, m, pos, x);
        else set(p << 1 | 1, m, r, pos, x);
        d[p] = M::op(d[p << 1], d[p << 1 | 1]);
    }

    S prod(int p, int l, int r, int ql, int qr) const {
        if (qr <= l || r <= ql) return M::e();
        if (ql <= l && r <= qr) return d[p];
        int m = (l + r) >> 1;
        return M::op(prod(p << 1, l, m, ql, qr),
                     prod(p << 1 | 1, m, r, ql, qr));
    }
};

// 常用 monoid。
template <class T>
struct sum_monoid {
    using S = T;
    static S op(S a, S b) { return a + b; }
    static S e() { return S{}; }
};

template <class T>
struct max_monoid {
    using S = T;
    static S op(S a, S b) { return std::max(a, b); }
    static S e() { return std::numeric_limits<T>::lowest(); }
};

template <class T>
struct min_monoid {
    using S = T;
    static S op(S a, S b) { return std::min(a, b); }
    static S e() { return std::numeric_limits<T>::max(); }
};

struct gcd_monoid {
    using S = long long;
    static S op(S a, S b) { return std::gcd(a, b); }
    static S e() { return 0; }
};

} // namespace vc
