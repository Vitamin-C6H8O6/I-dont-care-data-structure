#pragma once
#include <bits/stdc++.h>

namespace vc {

// 图：有向图，0-indexed。
// 接收：邻接表 g[u] = {v, ...}。
// 返回：任意合法拓扑序；有环 nullopt。
// 条件：无。
inline std::optional<std::vector<int>> topo_sort(
    const std::vector<std::vector<int>>& g) {
    int n = (int)g.size();
    std::vector<int> indeg(n, 0);
    for (int u = 0; u < n; ++u)
        for (int v : g[u]) ++indeg[v];

    std::queue<int> q;
    for (int i = 0; i < n; ++i)
        if (indeg[i] == 0) q.push(i);

    std::vector<int> order;
    order.reserve(n);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : g[u])
            if (--indeg[v] == 0) q.push(v);
    }

    if ((int)order.size() != n) return std::nullopt;
    return order;
}

} // namespace vc
