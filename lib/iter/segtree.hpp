#pragma once
#include <bits/stdc++.h>

// 迭代版线段树参考；主库 ds/segtree.hpp 是默认递归版。
namespace vc {

// 通用线段树：单点修改，区间查询。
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

    int n, size;
    std::vector<S> d;

    segtree() : n(0), size(1), d(2, M::e()) {}

    explicit segtree(int n_) : n(n_) {
        size = 1;
        while (size < n_) size <<= 1;
        d.assign(size << 1, M::e());
    }

    explicit segtree(const std::vector<S>& a) : segtree((int)a.size()) {
        for (int i = 0; i < n; ++i) d[size + i] = a[i];
        for (int i = size - 1; i >= 1; --i)
            d[i] = M::op(d[i << 1], d[i << 1 | 1]);
    }

    void set(int p, S x) {
        assert(0 <= p && p < n); // 下标不能越界
        p += size;
        d[p] = x;
        while (p >>= 1) d[p] = M::op(d[p << 1], d[p << 1 | 1]);
    }

    S get(int p) const {
        assert(0 <= p && p < n); // 下标不能越界
        return d[p + size];
    }

    S prod(int l, int r) const { // [l, r)
        assert(0 <= l && r <= n); // 区间不能越界
        S sl = M::e(), sr = M::e();
        l += size;
        r += size;
        while (l < r) {
            if (l & 1) sl = M::op(sl, d[l++]);
            if (r & 1) sr = M::op(d[--r], sr);
            l >>= 1;
            r >>= 1;
        }
        return M::op(sl, sr);
    }

    S all_prod() const {
        return d[1];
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
