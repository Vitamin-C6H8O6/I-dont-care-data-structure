#pragma once
#include <bits/stdc++.h>

namespace vc {

// 图：无向树，0-indexed。
// 接收：邻接表 g[u] = {v, ...}；root 为根。
// 返回：lca；path 为 base 区间；subtree 为 [l, r)。
// 条件：path 顺序不保证，仅适合可交换 op。
struct hld {
    int n; // 点数
    std::vector<int> fa, dep; // 父节点、深度
    std::vector<int> sz, son; // 子树大小、重儿子
    std::vector<int> top, dfn; // 链头、dfs 序

    hld() = default;

    explicit hld(const std::vector<std::vector<int>>& g, int root = 0) {
        init(g, root);
    }

    void init(const std::vector<std::vector<int>>& g, int root = 0) {
        n = (int)g.size();
        if (n == 0) return;
        fa.assign(n, -1);
        dep.assign(n, 0);
        sz.assign(n, 0);
        son.assign(n, -1);
        top.assign(n, 0);
        dfn.assign(n, 0);

        auto dfs1 = [&](auto&& self, int u, int p) -> void {
            fa[u] = p;
            sz[u] = 1;
            for (int v : g[u]) {
                if (v == p) continue;
                dep[v] = dep[u] + 1;
                self(self, v, u);
                sz[u] += sz[v];
                if (son[u] == -1 || sz[v] > sz[son[u]]) son[u] = v;
            }
        };
        dfs1(dfs1, root, -1);

        int timer = 0;
        auto dfs2 = [&](auto&& self, int u, int h) -> void {
            top[u] = h;
            dfn[u] = timer++;
            if (son[u] != -1) self(self, son[u], h);
            for (int v : g[u])
                if (v != fa[u] && v != son[u]) self(self, v, v);
        };
        dfs2(dfs2, root, root);
    }

    int lca(int u, int v) const {
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) std::swap(u, v);
            u = fa[top[u]];
        }
        return dep[u] < dep[v] ? u : v;
    }

    // 可交换 op 用的路径区间，顺序不重要。
    std::vector<std::pair<int, int>> path(int u, int v) const {
        std::vector<std::pair<int, int>> res;
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) std::swap(u, v);
            res.push_back({dfn[top[u]], dfn[u] + 1});
            u = fa[top[u]];
        }
        if (dep[u] > dep[v]) std::swap(u, v);
        res.push_back({dfn[u], dfn[v] + 1});
        return res;
    }

    // 子树对应区间 [l, r)。
    std::pair<int, int> subtree(int u) const {
        return {dfn[u], dfn[u] + sz[u]};
    }
};

} // namespace vc
