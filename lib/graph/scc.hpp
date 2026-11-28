#pragma once
#include <bits/stdc++.h>

namespace vc {

// 图：有向图，0-indexed。
// 接收：邻接表 g[u] = {v, ...}。
// 返回：SCC 列表，按缩点拓扑序。
// 条件：递归 Tarjan；深图注意栈，迭代版见 iter/scc.hpp。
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
            auto& comp = comps.back(); // while 内不再改 comps，引用安全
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

} // namespace vc
