#pragma once
#include <bits/stdc++.h>

namespace vc {

namespace centroid_static_detail {

inline int to(int v) { return v; }

template <class W>
int to(const std::pair<int, W>& e) { return e.first; }

} // namespace centroid_static_detail

// 图：无向树，0-indexed；邻接表元素可以是 v 或 (v, w)。
// 接收：root 在未删除的连通块内。
// 返回：root 所在块的质心；sz 为当前块子树大小，sz[root] 为块大小。
// 条件：removed[root] == false。
template <class Graph>
int find_centroid(const Graph& g, int root,
                  const std::vector<char>& removed,
                  std::vector<int>& sz) {
    int n = (int)g.size();
    assert(0 <= root && root < n && !removed[root]); // root 必须未删除
    if ((int)sz.size() != n) sz.assign(n, 0);

    auto calc = [&](auto&& self, int u, int p) -> int {
        sz[u] = 1;
        for (auto&& e : g[u]) {
            int v = centroid_static_detail::to(e);
            if (v != p && !removed[v]) sz[u] += self(self, v, u);
        }
        return sz[u];
    };
    int total = calc(calc, root, -1);

    auto find = [&](auto&& self, int u, int p) -> int {
        for (auto&& e : g[u]) {
            int v = centroid_static_detail::to(e);
            if (v != p && !removed[v] && sz[v] > total / 2)
                return self(self, v, u);
        }
        return u;
    };
    return find(find, root, -1);
}

// 便捷版；内部临时分配 sz。
template <class Graph>
int find_centroid(const Graph& g, int root,
                  const std::vector<char>& removed) {
    std::vector<int> sz(g.size());
    return find_centroid(g, root, removed, sz);
}

// 静态点分治：f(c, total, removed) 在当前块删除质心前调用。
// c 为质心，total 为当前块大小；removed 在当前块为 false，祖先质心为 true。
// 调用者可用 g / removed 自行遍历当前块，统计经过 c 的路径。
template <class Graph, class F>
void centroid_decompose(const Graph& g, F&& f) {
    int n = (int)g.size();
    std::vector<int> sz(n);
    std::vector<char> removed(n, false);

    auto build = [&](auto&& self, int root) -> void {
        int c = find_centroid(g, root, removed, sz);
        int total = sz[root];
        f(c, total, std::as_const(removed));

        removed[c] = true;
        for (auto&& e : g[c]) {
            int v = centroid_static_detail::to(e);
            if (!removed[v]) self(self, v);
        }
    };

    if (n) build(build, 0);
}

} // namespace vc
