#pragma once
#include <bits/stdc++.h>

namespace vc {

// 图：有向容量网络，0-indexed。
// 接收：add_edge(from, to, cap)；自环忽略。
// 返回：flow(s, t) 最大流。
// 条件：容量非负。
struct max_flow {
    struct edge {
        int to, rev;
        long long cap;
    };

    int n; // 点数
    std::vector<std::vector<edge>> g; // 残量网络
    std::vector<int> level, iter; // Dinic 分层、当前弧

    explicit max_flow(int n_ = 0) : n(n_), g(n_), level(n_), iter(n_) {}

    void add_edge(int from, int to, long long cap) {
        if (from == to) return; // 自环对最大流没有贡献
        int a = (int)g[to].size();
        int b = (int)g[from].size();
        g[from].push_back({to, a, cap});
        g[to].push_back({from, b, 0});
    }

    // 返回最大流。
    long long flow(int s, int t) {
        if (s == t) return 0;
        const long long INF = std::numeric_limits<long long>::max() / 4;
        long long res = 0;
        while (bfs(s, t)) {
            std::fill(iter.begin(), iter.end(), 0);
            while (long long f = dfs(s, t, INF)) res += f;
        }
        return res;
    }

private:
    bool bfs(int s, int t) {
        std::fill(level.begin(), level.end(), -1);
        std::queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (const auto& e : g[u]) {
                if (e.cap > 0 && level[e.to] == -1) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] != -1;
    }

    long long dfs(int v, int t, long long f) {
        if (v == t) return f;
        for (int& i = iter[v]; i < (int)g[v].size(); ++i) {
            edge& e = g[v][i];
            if (e.cap > 0 && level[v] < level[e.to]) {
                long long d = dfs(e.to, t, std::min(f, e.cap));
                if (d > 0) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }
};

} // namespace vc
