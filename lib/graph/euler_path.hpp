#pragma once
#include <bits/stdc++.h>

namespace vc {

// 图：有向/无向由 directed 决定，0-indexed；可重边。
// 接收：add_edge(u, v)。
// 返回：solve() 顶点序列，按边集数组（add_edge）的处理顺序；无解 nullopt。
// 字典序：边集排序后再 add_edge；无向边先归一化为 (min, max)。
// 条件：所有边需在同一连通分量（孤立点可忽略）。
struct euler_path {
    struct edge {
        int to, id;
    };

    int n; // 点数
    bool directed; // true = 有向图
    std::vector<std::pair<int, int>> edges; // 原始边
    std::vector<std::vector<edge>> g; // (to, edge id)
    std::vector<int> indeg, outdeg; // 入度、出度（无向时为度数）

    explicit euler_path(int n_ = 0, bool directed_ = false)
        : n(n_), directed(directed_), g(n_), indeg(n_), outdeg(n_) {}

    void add_edge(int u, int v) {
        int id = (int)edges.size();
        edges.push_back({u, v});
        g[u].push_back({v, id});
        ++outdeg[u];
        ++indeg[v];
        if (!directed) {
            g[v].push_back({u, id});
            ++outdeg[v];
            ++indeg[u];
        }
    }

    // 返回按 add_edge 顺序处理的顶点序列；无解返回 nullopt。
    std::optional<std::vector<int>> solve() const {
        if (n == 0) return std::vector<int>{};

        int start = 0;
        if (directed) {
            int s = -1, t = -1;
            for (int u = 0; u < n; ++u) {
                int d = outdeg[u] - indeg[u];
                if (d == 1) {
                    if (s != -1) return std::nullopt;
                    s = u;
                } else if (d == -1) {
                    if (t != -1) return std::nullopt;
                    t = u;
                } else if (d != 0) {
                    return std::nullopt;
                }
            }
            if (s != -1) {
                start = s;
            } else {
                start = -1;
                for (int u = 0; u < n; ++u)
                    if (outdeg[u] > 0) {
                        start = u;
                        break;
                    }
                if (start == -1) start = 0;
            }
        } else {
            int odd = 0;
            for (int u = 0; u < n; ++u)
                if (outdeg[u] & 1) {
                    if (odd == 0) start = u; // 无向欧拉路从较小奇点出发
                    ++odd;
                }
            if (odd != 0 && odd != 2) return std::nullopt;
            if (odd == 0) {
                for (int u = 0; u < n; ++u)
                    if (outdeg[u] > 0) {
                        start = u;
                        break;
                    }
            }
        }

        std::vector<char> used(edges.size(), false);
        std::vector<int> it(n, 0), path;
        auto dfs = [&](auto&& self, int u) -> void {
            while (it[u] < (int)g[u].size()) {
                auto [v, id] = g[u][it[u]++];
                if (used[id]) continue;
                used[id] = true;
                self(self, v);
            }
            path.push_back(u);
        };
        dfs(dfs, start);
        std::reverse(path.begin(), path.end());
        if ((int)path.size() != (int)edges.size() + 1) return std::nullopt;
        return path;
    }
};

} // namespace vc
