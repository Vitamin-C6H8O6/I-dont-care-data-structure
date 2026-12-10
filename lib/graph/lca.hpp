#pragma once
#include <bits/stdc++.h>

namespace vc {

// 图：无向树，0-indexed。
// 接收：邻接表 g[u] = {v, ...}；root 为根。
// 返回：lca / dist（边数）/ kth_ancestor（越界 nullopt）。
// 条件：连通树；add_leaf 为不常用动态接口。
struct lca_tree {
    int n = 0, lg = 1; // 点数、倍增层数
    std::vector<int> dep; // 深度
    std::vector<std::vector<int>> up; // up[k][v] = 2^k 级祖先

    lca_tree() = default;

    explicit lca_tree(const std::vector<std::vector<int>>& g, int root = 0) {
        init(g, root);
    }

    void init(const std::vector<std::vector<int>>& g, int root = 0) {
        n = (int)g.size();
        if (n == 0) return;
        assert(0 <= root && root < n); // 根节点不能越界
        dep.assign(n, 0);
        lg = std::__lg(n) + 1;
        up.assign(lg, std::vector<int>(n, -1));
        up[0][root] = root;

        auto dfs = [&](auto&& self, int u, int p) -> void {
            for (int v : g[u]) {
                if (v == p) continue;
                dep[v] = dep[u] + 1;
                up[0][v] = u;
                self(self, v, u);
            }
        };
        dfs(dfs, root, root);

        for (int k = 1; k < lg; ++k)
            for (int v = 0; v < n; ++v)
                if (up[k - 1][v] != -1)
                    up[k][v] = up[k - 1][up[k - 1][v]];
    }

    // k 级祖先；k < 0 或越界返回 nullopt。
    std::optional<int> kth_ancestor(int v, int k) const {
        assert(0 <= v && v < n); // 节点不能越界
        if (k < 0 || k > dep[v]) return std::nullopt;
        for (int j = 0; k; ++j, k >>= 1)
            if (k & 1) v = up[j][v];
        return v;
    }

    // 动态加叶子：在 p 下面挂一个新节点，返回新节点编号。
    // 用不到就不抄
    int add_leaf(int p) {
        assert(0 <= p && p < n);
        int v = n++;
        dep.push_back(dep[p] + 1);

        for (auto& row : up) row.push_back(-1);
        up[0][v] = p;
        for (int k = 1; k < lg; ++k) {
            int mid = up[k - 1][v];
            up[k][v] = mid == -1 ? -1 : up[k - 1][mid];
        }

        while ((1LL << lg) <= n) {
            up.push_back(std::vector<int>(n, -1));
            for (int x = 0; x < n; ++x) {
                int mid = up[lg - 1][x];
                up[lg][x] = mid == -1 ? -1 : up[lg - 1][mid];
            }
            ++lg;
        }
        return v;
    }

    int lca(int a, int b) const {
        if (dep[a] < dep[b]) std::swap(a, b);
        auto lifted = kth_ancestor(a, dep[a] - dep[b]);
        assert(lifted.has_value());
        a = *lifted;
        if (a == b) return a;
        for (int k = lg - 1; k >= 0; --k) {
            if (up[k][a] != up[k][b]) {
                a = up[k][a];
                b = up[k][b];
            }
        }
        return up[0][a];
    }

    int dist(int a, int b) const { // 边数距离
        int c = lca(a, b);
        return dep[a] + dep[b] - 2 * dep[c];
    }
};

} // namespace vc
