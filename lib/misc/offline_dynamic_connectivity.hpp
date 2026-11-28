#pragma once
#include <bits/stdc++.h>

namespace vc {

// 离线动态连通性：边在 [l, r) 存在，询问某一时刻 u, v 是否连通。
// O((m log T + q) log n)，空间 O(m log T)。
struct offline_dynamic_connectivity {
    struct dsu {
        std::vector<int> p, sz;
        std::vector<std::pair<int, int>> hist; // (child, parent)

        explicit dsu(int n = 0) : p(n), sz(n, 1) {
            std::iota(p.begin(), p.end(), 0);
        }

        int find(int x) const {
            while (p[x] != x) x = p[x];
            return x;
        }

        bool merge(int a, int b) {
            a = find(a);
            b = find(b);
            if (a == b) return false;
            if (sz[a] < sz[b]) std::swap(a, b);
            hist.push_back({b, a});
            p[b] = a;
            sz[a] += sz[b];
            return true;
        }

        int snapshot() const { return (int)hist.size(); }

        void rollback(int snap) {
            while ((int)hist.size() > snap) {
                auto [b, a] = hist.back();
                hist.pop_back();
                p[b] = b;
                sz[a] -= sz[b];
            }
        }

        bool same(int a, int b) const { return find(a) == find(b); }
    };

    int n, T;
    std::vector<std::vector<std::pair<int, int>>> seg;
    std::vector<std::vector<std::tuple<int, int, int>>> qs; // (u, v, id)
    int qcnt = 0;
    dsu uf;
    std::vector<char> ans;

    offline_dynamic_connectivity(int n_, int T_)
        : n(n_), T(T_), seg(4 * T_), qs(T_), uf(n_) {
        assert(T >= 1);
    }

    // 边在时间 [l, r) 存在。
    void add_edge(int l, int r, int u, int v) {
        assert(0 <= l && l < r && r <= T);
        add(1, 0, T, l, r, u, v);
    }

    // 在时刻 t 询问 u, v 是否连通。
    void add_query(int t, int u, int v) {
        assert(0 <= t && t < T);
        qs[t].push_back({u, v, qcnt++});
    }

    std::vector<char> solve() {
        ans.assign(qcnt, 0);
        dfs(1, 0, T);
        return ans;
    }

private:
    void add(int p, int l, int r, int ql, int qr, int u, int v) {
        if (qr <= l || r <= ql) return;
        if (ql <= l && r <= qr) {
            seg[p].push_back({u, v});
            return;
        }
        int mid = (l + r) >> 1;
        add(p << 1, l, mid, ql, qr, u, v);
        add(p << 1 | 1, mid, r, ql, qr, u, v);
    }

    void dfs(int p, int l, int r) {
        int snap = uf.snapshot();
        for (auto [u, v] : seg[p]) uf.merge(u, v);

        if (r - l == 1) {
            for (auto [u, v, id] : qs[l]) ans[id] = uf.same(u, v);
        } else {
            int mid = (l + r) >> 1;
            dfs(p << 1, l, mid);
            dfs(p << 1 | 1, mid, r);
        }
        uf.rollback(snap);
    }
};

} // namespace vc
