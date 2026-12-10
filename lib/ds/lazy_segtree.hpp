#pragma once
#include <bits/stdc++.h>

namespace vc {

// 通用 lazy 线段树：区间修改，区间查询。
// M 需要提供：
//   using S, F;
//   static S op(S, S), S e();
//   static S mapping(F f, S x, int len); // len = 当前节点区间长度
//   static F composition(F f, F g);      // 先 g 后 f
//
// S 只存用户数据，节点长度由线段树内部传给 mapping。
//
// 用法：
//   lazy_segtree<range_add_sum> seg(a);
//   seg.apply(l, r, x); // [l, r)
//   seg.prod(l, r);
template <class M>
struct lazy_segtree {
    using S = typename M::S;
    using F = typename M::F;

    int n; // 元素个数
    std::vector<S> d; // 节点值
    std::vector<std::optional<F>> lz; // 待下传标记，nullopt 表示无

    lazy_segtree() : n(0) {}

    explicit lazy_segtree(int n_, S leaf = M::e())
        : lazy_segtree(std::vector<S>(n_, leaf)) {}

    explicit lazy_segtree(const std::vector<S>& a)
        : n((int)a.size()), d(4 * n + 4, M::e()), lz(4 * n + 4) {
        if (n) build(1, 0, n, a);
    }

    void set(int p, S x) { // 单点赋值
        assert(0 <= p && p < n); // 下标不能越界
        set(1, 0, n, p, x);
    }

    S get(int p) { // 单点取值
        assert(0 <= p && p < n); // 下标不能越界
        return prod(p, p + 1);
    }

    void apply(int l, int r, F f) { // [l, r)
        assert(0 <= l && r <= n); // 区间不能越界
        if (l >= r) return;
        apply(1, 0, n, l, r, f);
    }

    S prod(int l, int r) { // [l, r)
        assert(0 <= l && r <= n); // 区间不能越界
        if (l >= r) return M::e();
        return prod(1, 0, n, l, r);
    }

    S all_prod() const { // 整个区间
        return n ? d[1] : M::e();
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

    void apply_node(int p, F f, int len) {
        d[p] = M::mapping(f, d[p], len);
        lz[p] = lz[p] ? M::composition(f, *lz[p]) : f;
    }

    void push(int p, int l, int r) {
        if (!lz[p]) return;
        int m = (l + r) >> 1;
        F f = *lz[p];
        apply_node(p << 1, f, m - l);
        apply_node(p << 1 | 1, f, r - m);
        lz[p].reset();
    }

    void apply(int p, int l, int r, int ql, int qr, F f) {
        if (qr <= l || r <= ql) return;
        if (ql <= l && r <= qr) {
            apply_node(p, f, r - l);
            return;
        }
        push(p, l, r);
        int m = (l + r) >> 1;
        apply(p << 1, l, m, ql, qr, f);
        apply(p << 1 | 1, m, r, ql, qr, f);
        d[p] = M::op(d[p << 1], d[p << 1 | 1]);
    }

    S prod(int p, int l, int r, int ql, int qr) {
        if (qr <= l || r <= ql) return M::e();
        if (ql <= l && r <= qr) return d[p];
        push(p, l, r);
        int m = (l + r) >> 1;
        return M::op(prod(p << 1, l, m, ql, qr),
                     prod(p << 1 | 1, m, r, ql, qr));
    }

    void set(int p, int l, int r, int pos, S x) {
        if (r - l == 1) {
            d[p] = x;
            lz[p].reset();
            return;
        }
        push(p, l, r);
        int m = (l + r) >> 1;
        if (pos < m) set(p << 1, l, m, pos, x);
        else set(p << 1 | 1, m, r, pos, x);
        d[p] = M::op(d[p << 1], d[p << 1 | 1]);
    }
};

// 区间加、区间和。
struct range_add_sum {
    using S = long long;
    using F = long long;

    static S op(S a, S b) { return a + b; }
    static S e() { return 0; }
    static S mapping(F f, S x, int len) { return x + f * len; }
    static F composition(F f, F g) { return f + g; }
};

// 区间覆盖、区间和。
struct range_assign_sum {
    using S = long long;
    using F = long long;

    static S op(S a, S b) { return a + b; }
    static S e() { return 0; }
    static S mapping(F f, S, int len) { return f * len; }
    static F composition(F f, F) { return f; }
};

// 区间加、区间最大值。
struct range_add_max {
    using S = long long;
    using F = long long;

    static S op(S a, S b) { return std::max(a, b); }
    static S e() { return std::numeric_limits<long long>::lowest(); }
    static S mapping(F f, S x, int) { return x + f; }
    static F composition(F f, F g) { return f + g; }
};

} // namespace vc
