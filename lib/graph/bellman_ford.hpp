#pragma once
#include <bits/stdc++.h>

namespace vc {

template <class T>
struct bellman_ford_result {
    std::vector<std::optional<T>> dist; // 不可达为 nullopt
    bool negative_cycle = false; // 从 s 可达的负环
};

// 图：有向边表，0-indexed；无向图双向加边。
// 接收：edges = {(u, v, w), ...}。
// 返回：{dist, negative_cycle}；dist 不可达 nullopt。
// 条件：T 用有符号类型；negative_cycle 只表示从 s 可达的负环。
template <class T>
bellman_ford_result<T> bellman_ford(
    int n, const std::vector<std::tuple<int, int, T>>& edges, int s) {
    bellman_ford_result<T> res;
    res.dist.assign(n, std::nullopt);
    res.dist[s] = T{};

    for (int it = 0; it < n; ++it) {
        bool updated = false;
        for (auto [u, v, w] : edges) {
            if (!res.dist[u]) continue;
            T nd = *res.dist[u] + w;
            if (!res.dist[v] || nd < *res.dist[v]) {
                res.dist[v] = nd;
                updated = true;
                if (it == n - 1) res.negative_cycle = true;
            }
        }
        if (!updated) break;
    }
    return res;
}

} // namespace vc
