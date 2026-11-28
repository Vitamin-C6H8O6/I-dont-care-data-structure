#pragma once
#include <bits/stdc++.h>

namespace vc {

// Z 函数。z[0] = 0。
inline std::vector<int> z_function(const std::string& s) {
    int n = (int)s.size();
    std::vector<int> z(n);
    for (int i = 1, l = 0, r = 0; i < n; ++i) {
        if (i < r) z[i] = std::min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }
    return z;
}

} // namespace vc
