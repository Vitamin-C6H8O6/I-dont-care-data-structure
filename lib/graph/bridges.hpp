#pragma once
#include <bits/stdc++.h>

namespace vc {

struct bridges_result {
    std::vector<std::pair<int, int>> bridges;
    std::vector<int> articulation;
};

// 图：无向图，0-indexed；可重边/自环。
// 接收：边表 edges = {(u, v), ...}。
// 返回：{桥, 割点}；桥保留输入方向，顺序任意。
// 条件：无。
inline bridges_result find_bridges(
    int n, const std::vector<std::pair<int, int>>& edges) {
    std::vector<std::vector<std::pair<int, int>>> g(n);
    for (int i = 0; i < (int)edges.size(); ++i) {
        auto [u, v] = edges[i];
        g[u].push_back({v, i});
        g[v].push_back({u, i});
    }

    std::vector<int> dfn(n, -1), low(n);
    std::vector<char> is_art(n, false);
    bridges_result res;
    int timer = 0;

    auto dfs = [&](auto&& self, int u, int pe) -> void {
        dfn[u] = low[u] = timer++;
        int child = 0;
        for (auto [v, id] : g[u]) {
            if (id == pe) continue;
            if (dfn[v] == -1) {
                ++child;
                self(self, v, id);
                low[u] = std::min(low[u], low[v]);
                if (low[v] > dfn[u]) res.bridges.push_back(edges[id]);
                if (pe != -1 && low[v] >= dfn[u]) is_art[u] = true;
            } else {
                low[u] = std::min(low[u], dfn[v]);
            }
        }
        if (pe == -1 && child > 1) is_art[u] = true;
    };

    for (int u = 0; u < n; ++u)
        if (dfn[u] == -1) dfs(dfs, u, -1);

    for (int u = 0; u < n; ++u)
        if (is_art[u]) res.articulation.push_back(u);
    return res;
}

} // namespace vc
