#pragma once
#include <bits/stdc++.h>

namespace vc {

// 图：无向图，0-indexed；可重边。
// 接收：edges = {(u, v, w), ...}。
// 返回：MST 权值；不连通 nullopt。
// 条件：n <= 1 返回 0。
template <class T>
std::optional<T> kruskal(int n, std::vector<std::tuple<int, int, T>> edges) {
    if (n <= 1) return T{};

    std::sort(edges.begin(), edges.end(), [](const auto& a, const auto& b) {
        return std::get<2>(a) < std::get<2>(b);
    });

    std::vector<int> p(n), sz(n, 1);
    std::iota(p.begin(), p.end(), 0);

    auto find = [&](int x) {
        while (p[x] != x) {
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    };

    T res{};
    int used = 0;
    for (auto [u, v, w] : edges) {
        int a = find(u), b = find(v);
        if (a == b) continue;
        if (sz[a] < sz[b]) std::swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
        res += w;
        if (++used == n - 1) break;
    }

    if (used != n - 1) return std::nullopt;
    return res;
}

} // namespace vc
