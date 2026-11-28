#pragma once
#include <bits/stdc++.h>

// 迭代版 2-SAT，日常/比赛使用；主库 graph/two_sat.hpp 是简洁递归版。
namespace vc {

namespace two_sat_detail {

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

} // namespace two_sat_detail

// 2-SAT。
// 变量 0..n-1。
// add_clause(i, f, j, g) 表示 (x_i == f) 或 (x_j == g)。
// solve() 返回一组解；无解返回 nullopt。
struct two_sat {
    int n;
    std::vector<std::vector<int>> g;

    explicit two_sat(int n_ = 0) : n(n_), g(2 * n_) {}

    void add_clause(int i, bool f, int j, bool h) {
        int a = 2 * i + (f ? 0 : 1); // x_i != f
        int b = 2 * j + (h ? 0 : 1); // x_j != h
        g[a].push_back(2 * j + h);
        g[b].push_back(2 * i + f);
    }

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
