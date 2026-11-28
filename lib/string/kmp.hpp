#pragma once
#include <bits/stdc++.h>

namespace vc {

// 前缀函数：pi[i] 是最长的真前后缀长度。
inline std::vector<int> prefix_function(const std::string& s) {
    int n = (int)s.size();
    std::vector<int> pi(n);
    for (int i = 1; i < n; ++i) {
        int j = pi[i - 1];
        while (j && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }
    return pi;
}

// 返回所有 0-based 匹配起点；空 pattern 返回空。
inline std::vector<int> kmp_match(const std::string& text,
                                  const std::string& pattern) {
    if (pattern.empty()) return {};
    auto pi = prefix_function(pattern);
    std::vector<int> res;
    for (int i = 0, j = 0; i < (int)text.size(); ++i) {
        while (j && text[i] != pattern[j]) j = pi[j - 1];
        if (text[i] == pattern[j]) ++j;
        if (j == (int)pattern.size()) {
            res.push_back(i - j + 1);
            j = pi[j - 1];
        }
    }
    return res;
}

} // namespace vc
