#pragma once
#include <bits/stdc++.h>

namespace vc {

// 可持久化线段树：点加、区间和、区间第 k 小；值域 [0, n)，每次 O(log n)。
struct persistent_segtree {
    struct node {
        int l = 0, r = 0;
        long long sum = 0;
    };

    int n;
    std::vector<node> tr; // 0 为 null

    explicit persistent_segtree(int n_ = 0) : n(n_) { tr.emplace_back(); }

    // 在版本 prev 上给 pos 加 delta，返回新根。
    int add(int prev, int pos, long long delta) {
        assert(0 <= pos && pos < n);
        return add(prev, 0, n, pos, delta);
    }

    // 区间和 [ql, qr)。
    long long query(int lroot, int rroot, int ql, int qr) const {
        if (ql >= qr) return 0;
        return query(lroot, rroot, 0, n, ql, qr);
    }

    // 1-indexed 第 k 小；要求区间内至少有 k 个元素。
    int kth(int lroot, int rroot, int k) const {
        assert(k >= 1 && k <= tr[rroot].sum - tr[lroot].sum);
        return kth(lroot, rroot, 0, n, k);
    }

private:
    int new_node(const node& x) {
        tr.push_back(x);
        return (int)tr.size() - 1;
    }

    int add(int prev, int l, int r, int pos, long long delta) {
        int cur = new_node(tr[prev]);
        tr[cur].sum += delta;
        if (r - l == 1) return cur;
        int mid = (l + r) >> 1;
        if (pos < mid) tr[cur].l = add(tr[prev].l, l, mid, pos, delta);
        else tr[cur].r = add(tr[prev].r, mid, r, pos, delta);
        return cur;
    }

    long long query(int lroot, int rroot, int l, int r, int ql, int qr) const {
        if (qr <= l || r <= ql) return 0;
        if (ql <= l && r <= qr) return tr[rroot].sum - tr[lroot].sum;
        int mid = (l + r) >> 1;
        return query(tr[lroot].l, tr[rroot].l, l, mid, ql, qr) +
               query(tr[lroot].r, tr[rroot].r, mid, r, ql, qr);
    }

    int kth(int lroot, int rroot, int l, int r, int k) const {
        if (r - l == 1) return l;
        int mid = (l + r) >> 1;
        long long left = tr[tr[rroot].l].sum - tr[tr[lroot].l].sum;
        if (k <= left)
            return kth(tr[lroot].l, tr[rroot].l, l, mid, k);
        return kth(tr[lroot].r, tr[rroot].r, mid, r, k - (int)left);
    }
};

} // namespace vc
