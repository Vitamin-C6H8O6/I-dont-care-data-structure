#pragma once
#include <bits/stdc++.h>

namespace vc {

struct min_cost_flow_result {
    long long flow = 0; // 实际流量
    long long cost = 0; // 总费用
};

// 图：有向费用网络，0-indexed。
// 接收：add_edge(from, to, cap, cost)；自环忽略。
// 返回：flow(s, t, limit) 返回 {flow, cost}；省略 limit 为最大流。
// 条件：初始残量网络没有负费用环。
struct min_cost_flow {
    struct edge {
        int to, rev;
        long long cap, cost;
    };

private:
    // 默认流量上限;
    static constexpr long long INF = std::numeric_limits<long long>::max() / 4;

public:
    int n; // 点数
    std::vector<std::vector<edge>> g; // 残量网络

    explicit min_cost_flow(int n_ = 0) : n(n_), g(n_) {}

    void add_edge(int from, int to, long long cap, long long cost) {
        if (from == to) return;
        int a = (int)g[to].size();
        int b = (int)g[from].size();
        g[from].push_back({to, a, cap, cost});
        g[to].push_back({from, b, 0, -cost});
    }

    // 返回 {flow, cost}。
    // 省略 limit：尽量多送，等价于最小费用最大流。
    // 给出 limit：最多发送 limit 单位流量。
    min_cost_flow_result flow(int s, int t, long long limit = INF) {
        if (s == t || limit <= 0) return {};

        std::vector<long long> h(n, 0), dist(n);
        // 用超级源点做一次 Bellman-Ford，处理负费用边。
        for (int it = 0; it < n; ++it) {
            bool updated = false;
            for (int u = 0; u < n; ++u)
                for (auto& e : g[u])
                    if (e.cap > 0 && h[e.to] > h[u] + e.cost) {
                        h[e.to] = h[u] + e.cost;
                        updated = true;
                    }
            if (!updated) break;
        }

        long long total_flow = 0, total_cost = 0;
        std::vector<int> pv(n), pe(n);
        while (total_flow < limit) {
            std::fill(dist.begin(), dist.end(), INF);
            dist[s] = 0;
            using P = std::pair<long long, int>;
            std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
            pq.push({0, s});

            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();
                if (d != dist[u]) continue;
                for (int i = 0; i < (int)g[u].size(); ++i) {
                    auto& e = g[u][i];
                    if (e.cap <= 0) continue;
                    long long nd = d + e.cost + h[u] - h[e.to];
                    if (nd < dist[e.to]) {
                        dist[e.to] = nd;
                        pv[e.to] = u;
                        pe[e.to] = i;
                        pq.push({nd, e.to});
                    }
                }
            }
            if (dist[t] == INF) break;

            for (int v = 0; v < n; ++v)
                if (dist[v] < INF) h[v] += dist[v];

            long long add = limit - total_flow;
            for (int v = t; v != s; v = pv[v])
                add = std::min(add, g[pv[v]][pe[v]].cap);
            for (int v = t; v != s; v = pv[v]) {
                auto& e = g[pv[v]][pe[v]];
                e.cap -= add;
                g[v][e.rev].cap += add;
                total_cost += add * e.cost;
            }
            total_flow += add;
        }
        return {total_flow, total_cost};
    }
};

} // namespace vc
