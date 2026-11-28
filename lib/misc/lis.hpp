#pragma once
#include <bits/stdc++.h>

namespace vc {

// LIS 长度。strict = true 严格递增，false 非降。
template <class T>
int lis_length(const std::vector<T>& a, bool strict = true) {
    std::vector<T> tails;
    for (const T& x : a) {
        auto it = strict ? std::lower_bound(tails.begin(), tails.end(), x)
                         : std::upper_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    return (int)tails.size();
}

// 返回一组 LIS 的值。
template <class T>
std::vector<T> lis(const std::vector<T>& a, bool strict = true) {
    int n = (int)a.size();
    std::vector<T> tails;
    std::vector<int> tail_idx, prev(n, -1);

    for (int i = 0; i < n; ++i) {
        auto it = strict ? std::lower_bound(tails.begin(), tails.end(), a[i])
                         : std::upper_bound(tails.begin(), tails.end(), a[i]);
        int pos = (int)(it - tails.begin());
        if (it == tails.end()) {
            tails.push_back(a[i]);
            tail_idx.push_back(i);
        } else {
            *it = a[i];
            tail_idx[pos] = i;
        }
        if (pos > 0) prev[i] = tail_idx[pos - 1];
    }

    std::vector<T> res;
    if (tail_idx.empty()) return res;
    for (int i = tail_idx.back(); i != -1; i = prev[i]) res.push_back(a[i]);
    std::reverse(res.begin(), res.end());
    return res;
}

} // namespace vc
