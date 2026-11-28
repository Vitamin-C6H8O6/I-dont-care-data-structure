#pragma once
#include <bits/stdc++.h>

namespace vc {

// 图：二分图，左 0..n-1，右 0..m-1。
// 接收：add_edge(u, v)。
// 返回：solve() 最大匹配数；mt/pu/pv 为匹配数组。
// 条件：无。
struct kuhn_matching {
    int n, m, timer = 0; // 左/右部点数、DFS 时间戳
    std::vector<std::vector<int>> g; // 左部到右部的边
    std::vector<int> mt;   // 右部 v 匹配的左点，-1 表示未匹配
    std::vector<int> used; // DFS 时间戳

    explicit kuhn_matching(int n_ = 0, int m_ = 0)
        : n(n_), m(m_), g(n_), mt(m_, -1), used(m_, 0) {}

    void add_edge(int u, int v) { g[u].push_back(v); }

    // 返回最大匹配数。
    int solve() {
        std::fill(mt.begin(), mt.end(), -1);
        int res = 0;
        for (int u = 0; u < n; ++u) {
            ++timer;
            if (dfs(u)) ++res;
        }
        return res;
    }

private:
    bool dfs(int u) {
        for (int v : g[u]) {
            if (used[v] == timer) continue;
            used[v] = timer;
            if (mt[v] == -1 || dfs(mt[v])) {
                mt[v] = u;
                return true;
            }
        }
        return false;
    }
};

// 二分图最大匹配（Hopcroft-Karp）。
struct hopcroft_karp {
    int n, m; // 左/右部点数
    std::vector<std::vector<int>> g; // 左部到右部的边
    std::vector<int> pu;   // 左部 u 匹配的右点，-1 表示未匹配
    std::vector<int> pv;   // 右部 v 匹配的左点，-1 表示未匹配
    std::vector<int> dist; // BFS 分层

    explicit hopcroft_karp(int n_ = 0, int m_ = 0)
        : n(n_), m(m_), g(n_), pu(n_, -1), pv(m_, -1), dist(n_) {}

    void add_edge(int u, int v) { g[u].push_back(v); }

    // 返回最大匹配数。
    int solve() {
        std::fill(pu.begin(), pu.end(), -1);
        std::fill(pv.begin(), pv.end(), -1);
        int res = 0;
        while (bfs())
            for (int u = 0; u < n; ++u)
                if (pu[u] == -1 && dfs(u)) ++res;
        return res;
    }

private:
    bool bfs() {
        std::queue<int> q;
        for (int u = 0; u < n; ++u) {
            if (pu[u] == -1) dist[u] = 0, q.push(u);
            else dist[u] = -1;
        }
        bool found = false;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : g[u]) {
                int u2 = pv[v];
                if (u2 == -1) found = true;
                else if (dist[u2] == -1) {
                    dist[u2] = dist[u] + 1;
                    q.push(u2);
                }
            }
        }
        return found;
    }

    bool dfs(int u) {
        for (int v : g[u]) {
            int u2 = pv[v];
            if (u2 == -1 || (dist[u2] == dist[u] + 1 && dfs(u2))) {
                pu[u] = v;
                pv[v] = u;
                return true;
            }
        }
        dist[u] = -1;
        return false;
    }
};

using bipartite_matching = hopcroft_karp;

} // namespace vc
