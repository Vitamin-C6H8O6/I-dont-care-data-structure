#pragma once
#include <bits/stdc++.h>

namespace vc {

// 图：无向树，0-indexed。
// 接收：邻接表 g[u] = {v, ...}。
// 返回：点分树 parent/level；ancestors 为点分树祖先。
// 条件：只建树，不负责统计逻辑。
struct centroid_decomposition {
    int n; // 点数
    std::vector<int> parent, level; // 点分树父、层
    std::vector<int> sz; // 当前分治块大小
    std::vector<char> removed; // 已作为质心删除
    std::vector<std::vector<int>> g; // 原树

    explicit centroid_decomposition(const std::vector<std::vector<int>>& g_)
        : n((int)g_.size()), parent(n, -1), level(n, 0), sz(n), removed(n, false), g(g_) {
        if (n) build(0, -1, 0);
    }

    // 点分树上的祖先，顺序 u -> 根。
    std::vector<int> ancestors(int u) const {
        std::vector<int> res;
        for (int v = u; v != -1; v = parent[v]) res.push_back(v);
        return res;
    }

private:
    int calc(int u, int p) {
        sz[u] = 1;
        for (int v : g[u])
            if (v != p && !removed[v]) sz[u] += calc(v, u);
        return sz[u];
    }

    int find_centroid(int u, int p, int total) {
        for (int v : g[u])
            if (v != p && !removed[v] && sz[v] > total / 2)
                return find_centroid(v, u, total);
        return u;
    }

    void build(int u, int p, int lv) {
        calc(u, -1);
        int c = find_centroid(u, -1, sz[u]);
        parent[c] = p;
        level[c] = lv;
        removed[c] = true;
        for (int v : g[c])
            if (!removed[v]) build(v, c, lv + 1);
    }
};

} // namespace vc
