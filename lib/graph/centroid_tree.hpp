#pragma once
#include <bits/stdc++.h>

namespace vc {

namespace centroid_tree_detail {

inline int to(int v) { return v; }

template <class W>
int to(const std::pair<int, W>& e) { return e.first; }

inline long long weight(int) { return 1; }

template <class W>
long long weight(const std::pair<int, W>& e) { return (long long)e.second; }

} // namespace centroid_tree_detail

// 图：无向树，0-indexed；邻接表元素可以是 v 或 (v, w)。
// 返回：点分树 fa/dep；anc[u] 为 u 到祖先的带权距离，按 u -> 根排列。
// 约定：anc[u][0] = {u, 0}，之后依次是点分树上的祖先。
struct centroid_tree {
    int n = 0;
    std::vector<int> fa, dep;
    std::vector<std::vector<std::pair<int, long long>>> anc;
};

template <class Graph>
centroid_tree build_centroid_tree(const Graph& g) {
    int n = (int)g.size();
    centroid_tree res;
    res.n = n;
    res.fa.assign(n, -1);
    res.dep.assign(n, 0);
    res.anc.assign(n, {});

    std::vector<int> sz(n);
    std::vector<char> removed(n, false);

    auto calc = [&](auto&& self, int u, int p) -> int {
        sz[u] = 1;
        for (auto&& e : g[u]) {
            int v = centroid_tree_detail::to(e);
            if (v != p && !removed[v]) sz[u] += self(self, v, u);
        }
        return sz[u];
    };

    auto find = [&](auto&& self, int u, int p, int total) -> int {
        for (auto&& e : g[u]) {
            int v = centroid_tree_detail::to(e);
            if (v != p && !removed[v] && sz[v] > total / 2)
                return self(self, v, u, total);
        }
        return u;
    };

    auto collect = [&](auto&& self, int u, int p, long long d, int c)
        -> void {
        res.anc[u].push_back({c, d});
        for (auto&& e : g[u]) {
            int v = centroid_tree_detail::to(e);
            if (v != p && !removed[v])
                self(self, v, u, d + centroid_tree_detail::weight(e), c);
        }
    };

    auto build = [&](auto&& self, int root, int parent, int depth) -> void {
        int total = calc(calc, root, -1);
        int c = find(find, root, -1, total);
        res.fa[c] = parent;
        res.dep[c] = depth;
        collect(collect, c, -1, 0, c);

        removed[c] = true;
        for (auto&& e : g[c]) {
            int v = centroid_tree_detail::to(e);
            if (!removed[v]) self(self, v, c, depth + 1);
        }
    };

    if (n) build(build, 0, -1, 0);
    for (auto& v : res.anc) std::reverse(v.begin(), v.end());
    return res;
}

} // namespace vc
