#pragma once
#include <bits/stdc++.h>

namespace vc {

// odd[i]：以 i 为中心的最长奇回文半径（包含中心）。
// even[i]：以 i-1 和 i 之间为中心的最长偶回文半径。
struct manacher_result {
    std::vector<int> odd, even;
};

inline manacher_result manacher(const std::string& s) {
    int n = (int)s.size();
    std::vector<int> d1(n), d2(n);

    for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = (i > r) ? 1 : std::min(d1[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) ++k;
        d1[i] = k--;
        if (i + k > r) {
            l = i - k;
            r = i + k;
        }
    }

    for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = (i > r) ? 0 : std::min(d2[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) ++k;
        d2[i] = k--;
        if (i + k > r) {
            l = i - k - 1;
            r = i + k;
        }
    }

    return {d1, d2};
}

} // namespace vc
