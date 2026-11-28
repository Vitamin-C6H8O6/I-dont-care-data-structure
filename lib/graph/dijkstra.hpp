#pragma once
#include <bits/stdc++.h>

namespace vc {

// 图：有向邻接表，0-indexed；无向图双向加边。
// 接收：g[u] = {(v, w), ...}。
// 返回：每个点的最短路；不可达 nullopt。
// 条件：边权非负。
template <class T>
std::vector<std::optional<T>> dijkstra(
    const std::vector<std::vector<std::pair<int, T>>>& g, int s) {
    std::vector<std::optional<T>> dist(g.size());
    using P = std::pair<T, int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;

    dist[s] = T{};
    pq.push({T{}, s});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (!dist[u] || d != *dist[u]) continue;
        for (auto [v, w] : g[u]) {
            if (w > 0 && d > std::numeric_limits<T>::max() - w) continue;
            T nd = d + w;
            if (!dist[v] || nd < *dist[v]) {
                dist[v] = nd;
                pq.push({nd, v});
            }
        }
    }
    return dist;
}

} // namespace vc
