#pragma once
#include <bits/stdc++.h>

namespace vc {

// 图：无向树，0-indexed。
// 接收：邻接表 g[u] = {v, ...}；root 为根。
// 返回：lca；path 为 base 区间；subtree 为 [l, r)。
// 条件：path 顺序不保证，仅适合可交换 op。
struct hld {
    int n; // 点数
    std::vector<int> parent, depth; // 原树父节点、深度
    std::vector<int> sz, heavy; // 子树大小、重儿子
    std::vector<int> head, pos; // 链头、base 下标

    hld() = default;

    explicit hld(const std::vector<std::vector<int>>& g, int root = 0) {
        init(g, root);
    }

    void init(const std::vector<std::vector<int>>& g, int root = 0) {
        n = (int)g.size();
        if (n == 0) return;
        parent.assign(n, -1);
        depth.assign(n, 0);
        sz.assign(n, 0);
        heavy.assign(n, -1);
        head.assign(n, 0);
        pos.assign(n, 0);

        auto dfs1 = [&](auto&& self, int u, int p) -> void {
            parent[u] = p;
            sz[u] = 1;
            for (int v : g[u]) {
                if (v == p) continue;
                depth[v] = depth[u] + 1;
                self(self, v, u);
                sz[u] += sz[v];
                if (heavy[u] == -1 || sz[v] > sz[heavy[u]]) heavy[u] = v;
            }
        };
        dfs1(dfs1, root, -1);

        int timer = 0;
        auto dfs2 = [&](auto&& self, int u, int h) -> void {
            head[u] = h;
            pos[u] = timer++;
            if (heavy[u] != -1) self(self, heavy[u], h);
            for (int v : g[u])
                if (v != parent[u] && v != heavy[u]) self(self, v, v);
        };
        dfs2(dfs2, root, root);
    }

    int lca(int u, int v) const {
        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]]) std::swap(u, v);
            u = parent[head[u]];
        }
        return depth[u] < depth[v] ? u : v;
    }

    // 可交换 op 用的路径区间，顺序不重要。
    std::vector<std::pair<int, int>> path(int u, int v) const {
        std::vector<std::pair<int, int>> res;
        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]]) std::swap(u, v);
            res.push_back({pos[head[u]], pos[u] + 1});
            u = parent[head[u]];
        }
        if (depth[u] > depth[v]) std::swap(u, v);
        res.push_back({pos[u], pos[v] + 1});
        return res;
    }

    // 子树对应区间 [l, r)。
    std::pair<int, int> subtree(int u) const {
        return {pos[u], pos[u] + sz[u]};
    }
};

} // namespace vc
