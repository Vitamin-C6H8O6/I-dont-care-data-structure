#pragma once
#include <bits/stdc++.h>

namespace vc {

// 并查集：路径压缩 + 按大小合并。
// 用法：
//   dsu uf(n);
//   uf.merge(a, b);
//   uf.same(a, b);
//   uf.size(a);
struct dsu {
    std::vector<int> p, sz; // 父节点、集合大小

    explicit dsu(int n = 0) : p(n), sz(n, 1) {
        std::iota(p.begin(), p.end(), 0);
    }

    int find(int x) {
        return p[x] == x ? x : p[x] = find(p[x]);
    }

    bool merge(int a, int b) { // 返回是否真的合并
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) std::swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
        return true;
    }

    bool same(int a, int b) {
        return find(a) == find(b);
    }

    int size(int x) { // 所在连通块大小
        return sz[find(x)];
    }
};

// 带权并查集：维护 weight(b) - weight(a) = w。
// merge(a, b, w) 表示合并 a、b，并满足 weight(b) - weight(a) = w。
// diff(a, b) 返回 weight(b) - weight(a)，要求 a、b 已连通。
struct weighted_dsu {
    std::vector<int> p, sz; // 父节点、集合大小
    std::vector<long long> d; // d[x] = weight(x) - weight(p[x])

    explicit weighted_dsu(int n = 0) : p(n), sz(n, 1), d(n, 0) {
        std::iota(p.begin(), p.end(), 0);
    }

    int find(int x) {
        if (p[x] == x) return x;
        int r = find(p[x]);
        d[x] += d[p[x]];
        return p[x] = r;
    }

    bool merge(int a, int b, long long w) { // 已连通时返回 false
        int ra = find(a), rb = find(b);
        if (ra == rb) return false;
        long long da = d[a], db = d[b];
        if (sz[ra] < sz[rb]) {
            p[ra] = rb;
            d[ra] = db - da - w;
            sz[rb] += sz[ra];
        } else {
            p[rb] = ra;
            d[rb] = da + w - db;
            sz[ra] += sz[rb];
        }
        return true;
    }

    bool same(int a, int b) {
        return find(a) == find(b);
    }

    long long diff(int a, int b) { // 要求 a、b 已连通
        find(a);
        find(b);
        return d[b] - d[a];
    }
};

// 可撤销并查集：不路径压缩，按大小合并。
// 用法：
//   auto snap = uf.snapshot();
//   uf.merge(a, b);
//   uf.rollback(snap);
struct rollback_dsu {
    struct change {
        int child, parent, parent_size;
    };

    std::vector<int> p, sz; // 父节点、集合大小
    std::vector<change> hist; // 回滚历史

    explicit rollback_dsu(int n = 0) : p(n), sz(n, 1) {
        std::iota(p.begin(), p.end(), 0);
    }

    int find(int x) const {
        return p[x] == x ? x : find(p[x]);
    }

    bool merge(int a, int b) { // 返回是否真的合并
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) std::swap(a, b);
        hist.push_back({b, a, sz[a]});
        p[b] = a;
        sz[a] += sz[b];
        return true;
    }

    void rollback() { // 撤销最后一次 merge
        auto [b, a, sa] = hist.back();
        hist.pop_back();
        p[b] = b;
        sz[a] = sa;
    }

    int snapshot() const { // 当前历史长度
        return (int)hist.size();
    }

    void rollback(int snap) { // 回滚到 snapshot
        while ((int)hist.size() > snap) rollback();
    }

    bool same(int a, int b) const {
        return find(a) == find(b);
    }

    int size(int x) const { // 所在连通块大小
        return sz[find(x)];
    }
};

} // namespace vc
