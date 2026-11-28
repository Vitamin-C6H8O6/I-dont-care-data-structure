#pragma once
#include <bits/stdc++.h>

namespace vc {

// 字典树：字符支持大小写字母和数字；统计前缀数量。单次 O(|s| * 分支数)。
struct trie {
    struct node {
        std::vector<std::pair<unsigned char, int>> ch; // (字符编号, 子节点)
        int cnt = 0; // 经过该节点的字符串数
        int end = 0; // 以该节点结尾的字符串数
    };

    std::vector<node> tr;
    int total = 0;

    trie() { tr.emplace_back(); }

    static int id(char c) {
        if ('A' <= c && c <= 'Z') return c - 'A';
        if ('a' <= c && c <= 'z') return c - 'a' + 26;
        return c - '0' + 52;
    }

    void insert(const std::string& s) {
        int u = 0;
        ++total;
        for (char c : s) {
            int x = id(c), v = -1;
            for (auto [y, w] : tr[u].ch)
                if (y == x) {
                    v = w;
                    break;
                }
            if (v == -1) {
                v = (int)tr.size();
                tr[u].ch.push_back({(unsigned char)x, v});
                tr.emplace_back();
            }
            u = v;
            ++tr[u].cnt;
        }
        ++tr[u].end;
    }

    // 有多少个插入的字符串以 s 为前缀。
    int count_prefix(const std::string& s) const {
        if (s.empty()) return total;
        int u = 0;
        for (char c : s) {
            int x = id(c), v = -1;
            for (auto [y, w] : tr[u].ch)
                if (y == x) {
                    v = w;
                    break;
                }
            if (v == -1) return 0;
            u = v;
        }
        return tr[u].cnt;
    }

    // s 作为完整字符串出现了多少次。
    int count_exact(const std::string& s) const {
        int u = 0;
        for (char c : s) {
            int x = id(c), v = -1;
            for (auto [y, w] : tr[u].ch)
                if (y == x) {
                    v = w;
                    break;
                }
            if (v == -1) return 0;
            u = v;
        }
        return tr[u].end;
    }
};

} // namespace vc
