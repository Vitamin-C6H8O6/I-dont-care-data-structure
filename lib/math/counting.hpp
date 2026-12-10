#pragma once
#include <bits/stdc++.h>

namespace vc {

// 常用计数数列：第一类斯特林数表、第二类斯特林数表、贝尔数表。
// 均采用递推，不依赖逆元，支持任意 mod >= 1；约定 0 阶初值为 1 % mod。
// 用法：
//   auto s1 = vc::stirling1_table(n, k, mod); // s1[i][j] = [i, j]
//   auto s2 = vc::stirling2_table(n, k, mod); // s2[i][j] = {i, j}
//   auto B  = vc::bell_table(n, mod);         // B[i] = B_i

// 无符号第一类斯特林数表 s[i][j]（0 <= i <= n, 0 <= j <= k）；O(nk)，任意模数。
// 含义：i 个元素排成 j 个非空圆排列（轮换）的方案数；有符号版乘 (-1)^(i-j)。
// 场景：排列轮换个数计数、前缀最大值个数分布、上升幂/下降幂与普通幂互转。
inline std::vector<std::vector<long long>> stirling1_table(
    int n, int k, long long mod) {
    assert(n >= 0 && k >= 0 && mod >= 1);
    std::vector<std::vector<long long>> s(n + 1, std::vector<long long>(k + 1, 0));
    s[0][0] = 1 % mod;
    for (int i = 1; i <= n; ++i) {
        int lim = std::min(i, k);
        for (int j = 1; j <= lim; ++j)
            s[i][j] = (long long)((s[i - 1][j - 1] + (__int128)(i - 1) * s[i - 1][j]) % mod);
    }
    return s;
}

// 第二类斯特林数表 S[i][j]（0 <= i <= n, 0 <= j <= k）；O(nk)，任意模数。
// 含义：i 个有标号元素划分为 j 个无标号非空集合的方案数。
// 场景：满射计数（j! * S[i][j]）、普通幂转下降幂 x^n = sum S[n][k] * x^{\underline{k}}。
inline std::vector<std::vector<long long>> stirling2_table(
    int n, int k, long long mod) {
    assert(n >= 0 && k >= 0 && mod >= 1);
    std::vector<std::vector<long long>> s(n + 1, std::vector<long long>(k + 1, 0));
    s[0][0] = 1 % mod;
    for (int i = 1; i <= n; ++i) {
        int lim = std::min(i, k);
        for (int j = 1; j <= lim; ++j)
            s[i][j] = (long long)((s[i - 1][j - 1] + (__int128)j * s[i - 1][j]) % mod);
    }
    return s;
}

// 贝尔数表 B[0..n]（Bell 三角形）；时间 O(n^2)，空间 O(n)，任意模数。
// 含义：i 个有标号元素的集合划分总数（不限组数），满足 B_i = sum_{j=0..i} {i, j}。
// 场景：等价关系计数、不限块数的集合划分计数与集合划分 DP。
inline std::vector<long long> bell_table(int n, long long mod) {
    assert(n >= 0 && mod >= 1);
    std::vector<long long> bell(n + 1, 0);
    bell[0] = 1 % mod;
    std::vector<long long> row = {bell[0]};
    for (int i = 1; i <= n; ++i) {
        std::vector<long long> nxt(i + 1);
        nxt[0] = row.back();
        for (int j = 1; j <= i; ++j)
            nxt[j] = (long long)(((__int128)nxt[j - 1] + row[j - 1]) % mod);
        bell[i] = nxt[0];
        row.swap(nxt);
    }
    return bell;
}

} // namespace vc
