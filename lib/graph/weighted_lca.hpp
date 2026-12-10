#pragma once
#include <bits/stdc++.h>

namespace vc {

// 图：带权无向树，0-indexed。
// 接收：邻接表 g[u] = {(v, w), ...}；root 为根。
// 返回：lca / dist（路径权和）/ kth_ancestor（越界 nullopt）。
// 条件：连通树。
template <class T>
struct weighted_lca {
    int n = 0, lg = 1; // 点数、倍增层数
    std::vector<int> dep; // 深度
    std::vector<T> root_dist; // 到根的距离
    std::vector<std::vector<int>> up; // up[k][v] = 2^k 级祖先

    weighted_lca() = default;

    explicit weighted_lca(const std::vector<std::vector<std::pair<int, T>>>& g,
                          int root = 0) {
        init(g, root);
    }

    void init(const std::vector<std::vector<std::pair<int, T>>>& g, int root = 0) {
        n = (int)g.size();
        if (n == 0) return;
        assert(0 <= root && root < n); // 根节点不能越界
        dep.assign(n, 0);
        root_dist.assign(n, T{});
        lg = std::__lg(n) + 1;
        up.assign(lg, std::vector<int>(n, -1));
        up[0][root] = root;

        auto dfs = [&](auto&& self, int u, int p) -> void {
            for (auto [v, w] : g[u]) {
                if (v == p) continue;
                dep[v] = dep[u] + 1;
                root_dist[v] = root_dist[u] + w;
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

    T dist(int a, int b) const { // 路径权和
        int c = lca(a, b);
        return root_dist[a] + root_dist[b] - 2 * root_dist[c];
    }
};

} // namespace vc
