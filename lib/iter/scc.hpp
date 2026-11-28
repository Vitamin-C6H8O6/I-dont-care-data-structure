#pragma once
#include <bits/stdc++.h>

// 迭代版 SCC，日常/比赛使用；主库 graph/scc.hpp 是简洁递归版。
namespace vc {

// 强连通分量（Kosaraju，迭代写法，避免递归爆栈）。
// 返回的每个分量按缩点后的拓扑序排列。
inline std::vector<std::vector<int>> scc(const std::vector<std::vector<int>>& g) {
    int n = (int)g.size();
    std::vector<std::vector<int>> rg(n);
    for (int u = 0; u < n; ++u)
        for (int v : g[u]) rg[v].push_back(u);

    std::vector<char> vis(n, false);
    std::vector<int> order;
    order.reserve(n);

    for (int s = 0; s < n; ++s) {
        if (vis[s]) continue;
        std::vector<std::pair<int, int>> st;
        st.push_back({s, 0});
        vis[s] = true;
        while (!st.empty()) {
            auto& [u, idx] = st.back();
            if (idx < (int)g[u].size()) {
                int v = g[u][idx++];
                if (!vis[v]) {
                    vis[v] = true;
                    st.push_back({v, 0});
                }
            } else {
                order.push_back(u);
                st.pop_back();
            }
        }
    }

    std::reverse(order.begin(), order.end());
    std::vector<int> comp_id(n, -1);
    std::vector<std::vector<int>> comps;

    for (int s : order) {
        if (comp_id[s] != -1) continue;
        int id = (int)comps.size();
        comps.push_back({});
        std::vector<int> st = {s};
        comp_id[s] = id;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            comps[id].push_back(u);
            for (int v : rg[u]) {
                if (comp_id[v] == -1) {
                    comp_id[v] = id;
                    st.push_back(v);
                }
            }
        }
    }

    return comps;
}

} // namespace vc
