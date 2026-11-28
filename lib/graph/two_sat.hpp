#pragma once
#include <bits/stdc++.h>

namespace vc {

namespace two_sat_detail {

// 递归 Tarjan，返回缩点后的拓扑序。
inline std::vector<std::vector<int>> scc(const std::vector<std::vector<int>>& g) {
    int n = (int)g.size();
    std::vector<int> dfn(n, -1), low(n), stk;
    std::vector<char> in(n, false);
    std::vector<std::vector<int>> comps;
    int timer = 0;

    auto dfs = [&](auto&& self, int u) -> void {
        dfn[u] = low[u] = timer++;
        stk.push_back(u);
        in[u] = true;
        for (int v : g[u]) {
            if (dfn[v] == -1) {
                self(self, v);
                low[u] = std::min(low[u], low[v]);
            } else if (in[v]) {
                low[u] = std::min(low[u], dfn[v]);
            }
        }
        if (low[u] == dfn[u]) {
            comps.emplace_back();
            auto& comp = comps.back(); 
            while (true) {
                int v = stk.back();
                stk.pop_back();
                in[v] = false;
                comp.push_back(v);
                if (v == u) break;
            }
        }
    };

    for (int u = 0; u < n; ++u)
        if (dfn[u] == -1) dfs(dfs, u);

    std::reverse(comps.begin(), comps.end());
    return comps;
}

} // namespace two_sat_detail

// 图：蕴含图内部生成；变量 0-indexed。
// 接收：add_clause(i, f, j, h) 表示 (x_i=f) || (x_j=h)。
// 返回：solve() 一组赋值；无解 nullopt。
// 条件：递归版；迭代版见 iter/two_sat.hpp。
struct two_sat {
    int n; // 变量数
    std::vector<std::vector<int>> g; // 蕴含图，2n 个文字节点

    explicit two_sat(int n_ = 0) : n(n_), g(2 * n_) {}

    void add_clause(int i, bool f, int j, bool h) { // (x_i=f) || (x_j=h)
        int a = 2 * i + (f ? 0 : 1); // x_i != f
        int b = 2 * j + (h ? 0 : 1); // x_j != h
        g[a].push_back(2 * j + h);
        g[b].push_back(2 * i + f);
    }

    // 返回一组赋值；无解返回 nullopt。
    std::optional<std::vector<bool>> solve() const {
        auto comps = two_sat_detail::scc(g);
        int m = (int)g.size();
        std::vector<int> id(m, -1);
        for (int c = 0; c < (int)comps.size(); ++c)
            for (int v : comps[c]) id[v] = c;

        std::vector<bool> res(n);
        for (int i = 0; i < n; ++i) {
            if (id[2 * i] == id[2 * i + 1]) return std::nullopt;
            res[i] = id[2 * i] < id[2 * i + 1];
        }
        return res;
    }
};

} // namespace vc
