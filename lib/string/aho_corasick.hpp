#pragma once
#include <bits/stdc++.h>

namespace vc {

// AC 自动机；模式串只含小写字母。建表 O(26 * 节点数)，匹配 O(|text| + 答案)。
struct aho_corasick {
    struct node {
        std::array<int, 26> next{};
        int fail = 0;
    };

    std::vector<node> tr;
    std::vector<int> term; // 每个模式串的结束节点
    std::vector<int> order; // BFS 顺序
    bool built = false;

    aho_corasick() { tr.emplace_back(); }

    // 插入模式串，返回其编号（0-indexed）。
    int insert(const std::string& s) {
        assert(!built); // 所有插入必须在 build 前
        int u = 0;
        for (char c : s) {
            int x = c - 'a';
            assert(0 <= x && x < 26); // 只支持小写字母
            if (!tr[u].next[x]) {
                tr[u].next[x] = (int)tr.size();
                tr.emplace_back();
            }
            u = tr[u].next[x];
        }
        term.push_back(u);
        return (int)term.size() - 1;
    }

    void build() {
        assert(!built);
        order.clear();
        order.push_back(0);
        std::queue<int> q;
        for (int c = 0; c < 26; ++c) {
            int u = tr[0].next[c];
            if (u) q.push(u);
            else tr[0].next[c] = 0;
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (int c = 0; c < 26; ++c) {
                int v = tr[u].next[c];
                if (v) {
                    tr[v].fail = tr[tr[u].fail].next[c];
                    q.push(v);
                } else {
                    tr[u].next[c] = tr[tr[u].fail].next[c];
                }
            }
        }
        built = true;
    }

    // 每个模式串在 text 中的出现次数。
    std::vector<int> count(const std::string& text) const {
        assert(built);
        std::vector<int> vis(tr.size(), 0);
        int u = 0;
        for (char c : text) {
            int x = c - 'a';
            assert(0 <= x && x < 26);
            u = tr[u].next[x];
            ++vis[u];
        }
        for (int i = (int)order.size() - 1; i > 0; --i) {
            int v = order[i];
            vis[tr[v].fail] += vis[v];
        }
        std::vector<int> res(term.size());
        for (int i = 0; i < (int)term.size(); ++i) res[i] = vis[term[i]];
        return res;
    }

    // 所有模式串出现次数之和。
    long long total(const std::string& text) const {
        auto res = count(text);
        long long sum = 0;
        for (int x : res) sum += x;
        return sum;
    }
};

} // namespace vc
