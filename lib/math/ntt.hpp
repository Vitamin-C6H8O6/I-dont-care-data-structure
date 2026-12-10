#pragma once
#include <bits/stdc++.h>

namespace vc {

// 数论变换（NTT）：多项式乘法 / 卷积，O(n log n)。
// 场景：生成函数乘法、背包合并、分治连乘；convolution 默认模 998244353，
//       convolution_mod 用三模 NTT + CRT 支持任意模数（如 1e9+7，零浮点误差）。
// 用法：
//   auto c = vc::convolution(a, b);           // 模 998244353
//   auto d = vc::convolution_mod(a, b, mod);  // 任意模数
//   auto p = vc::product_all(polys);          // 多项式连乘（模 998244353）

namespace ntt_detail {

inline long long pow_mod(long long a, long long e, long long mod) {
    long long r = 1 % mod;
    a %= mod;
    if (a < 0) a += mod;
    while (e) {
        if (e & 1) r = (long long)((__int128)r * a % mod);
        a = (long long)((__int128)a * a % mod);
        e >>= 1;
    }
    return r;
}

template <int MOD, int G>
void ntt(std::vector<long long>& a, bool invert) {
    int n = (int)a.size();
    assert(n > 0 && (n & (n - 1)) == 0); // 长度必须为 2 的幂
    assert((MOD - 1) % n == 0);          // 长度超过该模数的最大 NTT 阶

    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        long long wlen = pow_mod(G, (MOD - 1) / len, MOD);
        if (invert) wlen = pow_mod(wlen, MOD - 2, MOD);
        int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            for (int j = 0; j < half; ++j) {
                long long u = a[i + j];
                long long v = a[i + j + half] * w % MOD;
                a[i + j] = u + v < MOD ? u + v : u + v - MOD;
                a[i + j + half] = u - v >= 0 ? u - v : u - v + MOD;
                w = w * wlen % MOD;
            }
        }
    }

    if (invert) {
        long long inv_n = pow_mod(n, MOD - 2, MOD);
        for (long long& x : a) x = x * inv_n % MOD;
    }
}

template <int MOD, int G>
std::vector<long long> conv_ntt(const std::vector<long long>& a,
                                const std::vector<long long>& b) {
    if (a.empty() || b.empty()) return {};
    int need = (int)a.size() + (int)b.size() - 1;
    int n = 1;
    while (n < need) n <<= 1;

    std::vector<long long> fa(n, 0), fb(n, 0);
    for (int i = 0; i < (int)a.size(); ++i) {
        long long x = a[i] % MOD;
        fa[i] = x < 0 ? x + MOD : x;
    }
    for (int i = 0; i < (int)b.size(); ++i) {
        long long x = b[i] % MOD;
        fb[i] = x < 0 ? x + MOD : x;
    }

    ntt<MOD, G>(fa, false);
    ntt<MOD, G>(fb, false);
    for (int i = 0; i < n; ++i) fa[i] = fa[i] * fb[i] % MOD;
    ntt<MOD, G>(fa, true);
    fa.resize(need);
    return fa;
}

} // namespace ntt_detail

// 模 998244353 卷积；空多项式返回空。
inline std::vector<long long> convolution(const std::vector<long long>& a,
                                          const std::vector<long long>& b) {
    return ntt_detail::conv_ntt<998244353, 3>(a, b);
}

// 任意模数卷积（三模 NTT + CRT）；要求 mod >= 1，
// 且规范到 [0, mod) 后的真实卷积值 < 7.8e25（mod <= 1e9+9, n <= 1e6 时恒满足）。
inline std::vector<long long> convolution_mod(const std::vector<long long>& a,
                                              const std::vector<long long>& b,
                                              long long mod) {
    assert(mod >= 1);
    if (a.empty() || b.empty()) return {};
    int need = (int)a.size() + (int)b.size() - 1;
    if (mod == 1) return std::vector<long long>(need, 0);

    std::vector<long long> na(a.size()), nb(b.size());
    for (int i = 0; i < (int)a.size(); ++i) {
        long long x = a[i] % mod;
        na[i] = x < 0 ? x + mod : x;
    }
    for (int i = 0; i < (int)b.size(); ++i) {
        long long x = b[i] % mod;
        nb[i] = x < 0 ? x + mod : x;
    }

    constexpr int M1 = 998244353, M2 = 167772161, M3 = 469762049;
    auto c1 = ntt_detail::conv_ntt<M1, 3>(na, nb);
    auto c2 = ntt_detail::conv_ntt<M2, 3>(na, nb);
    auto c3 = ntt_detail::conv_ntt<M3, 3>(na, nb);

    const long long inv12 = ntt_detail::pow_mod(M1, M2 - 2, M2);
    const long long m12_mod3 = (long long)((__int128)M1 * M2 % M3);
    const long long inv12_3 = ntt_detail::pow_mod(m12_mod3, M3 - 2, M3);
    const long long m12_mod = (long long)((__int128)M1 * M2 % mod);

    std::vector<long long> res(need);
    for (int i = 0; i < need; ++i) {
        long long r1 = c1[i], r2 = c2[i], r3 = c3[i];
        long long k1 = ((r2 - r1) % M2 + M2) % M2 * inv12 % M2;
        long long x12 = r1 + k1 * M1; // < M1 * M2 < 2e17
        long long k2 = ((r3 - x12) % M3 + M3) % M3 * inv12_3 % M3;
        res[i] = (long long)(((__int128)(x12 % mod) + (__int128)k2 * m12_mod) % mod);
    }
    return res;
}

// 多个多项式连乘（模 998244353）；按长度从小到大合并，O(S log^2 S)。
// 空列表返回 {1}；若含空多项式则返回 {}。
inline std::vector<long long> product_all(std::vector<std::vector<long long>> polys) {
    if (polys.empty()) return {1};
    auto cmp = [&](int i, int j) { return polys[i].size() > polys[j].size(); };
    std::priority_queue<int, std::vector<int>, decltype(cmp)> pq(cmp);
    for (int i = 0; i < (int)polys.size(); ++i) {
        if (polys[i].empty()) return {};
        pq.push(i);
    }
    while (pq.size() > 1) {
        int i = pq.top(); pq.pop();
        int j = pq.top(); pq.pop();
        polys[i] = convolution(polys[i], polys[j]);
        polys[j].clear();
        pq.push(i);
    }
    auto& res = polys[pq.top()];
    for (long long& x : res) {
        x %= 998244353;
        if (x < 0) x += 998244353;
    }
    return res;
}

} // namespace vc
