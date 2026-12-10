#pragma once
#include <bits/stdc++.h>

namespace vc {

// 快速沃尔什变换（FWT）：位运算卷积（OR / AND / XOR），O(n log n)。
// 场景：集合并/交卷积、异或和计数（c[k] = sum_{i op j = k} a[i] * b[j]）。
// 用法：
//   auto c = vc::conv_or(a, b, mod);
//   auto d = vc::conv_and(a, b, mod);
//   auto e = vc::conv_xor(a, b, mod); // XOR 卷积要求 mod 为奇数

namespace fwt_detail {

inline void norm(std::vector<long long>& a, long long mod) {
    for (long long& x : a) {
        x %= mod;
        if (x < 0) x += mod;
    }
}

template <class Transform>
std::vector<long long> conv_impl(const std::vector<long long>& a,
                                 const std::vector<long long>& b,
                                 long long mod,
                                 Transform tf) {
    assert(mod >= 1);
    if (a.empty() || b.empty()) return {};
    int need = (int)std::max(a.size(), b.size());
    int n = 1;
    while (n < need) n <<= 1;

    std::vector<long long> fa(n, 0), fb(n, 0);
    std::copy(a.begin(), a.end(), fa.begin());
    std::copy(b.begin(), b.end(), fb.begin());
    norm(fa, mod);
    norm(fb, mod);

    tf(fa, false, mod);
    tf(fb, false, mod);
    for (int i = 0; i < n; ++i) fa[i] = (long long)((__int128)fa[i] * fb[i] % mod);
    tf(fa, true, mod);
    return fa;
}

} // namespace fwt_detail

// OR 变换；要求 a.size() 为 2 的幂，mod >= 1。
inline void fwt_or(std::vector<long long>& a, bool invert, long long mod = 998244353) {
    int n = (int)a.size();
    assert(n > 0 && (n & (n - 1)) == 0 && mod >= 1);
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += len << 1) {
            for (int j = 0; j < len; ++j) {
                if (!invert) {
                    a[i + j + len] = (a[i + j + len] + a[i + j]) % mod;
                } else {
                    a[i + j + len] = (a[i + j + len] - a[i + j] + mod) % mod;
                }
            }
        }
    }
}

// AND 变换；要求 a.size() 为 2 的幂，mod >= 1。
inline void fwt_and(std::vector<long long>& a, bool invert, long long mod = 998244353) {
    int n = (int)a.size();
    assert(n > 0 && (n & (n - 1)) == 0 && mod >= 1);
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += len << 1) {
            for (int j = 0; j < len; ++j) {
                if (!invert) {
                    a[i + j] = (a[i + j] + a[i + j + len]) % mod;
                } else {
                    a[i + j] = (a[i + j] - a[i + j + len] + mod) % mod;
                }
            }
        }
    }
}

// XOR 变换；要求 a.size() 为 2 的幂，mod 为奇数（保证 2 有逆元）。
inline void fwt_xor(std::vector<long long>& a, bool invert, long long mod = 998244353) {
    int n = (int)a.size();
    assert(n > 0 && (n & (n - 1)) == 0 && mod >= 1 && (mod & 1));
    long long inv2 = (mod + 1) / 2;
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += len << 1) {
            for (int j = 0; j < len; ++j) {
                long long u = a[i + j], v = a[i + j + len];
                long long x = (u + v) % mod;
                long long y = (u - v + mod) % mod;
                if (invert) {
                    x = (long long)((__int128)x * inv2 % mod);
                    y = (long long)((__int128)y * inv2 % mod);
                }
                a[i + j] = x;
                a[i + j + len] = y;
            }
        }
    }
}

// 按位 OR 卷积：c[i | j] += a[i] * b[j] (mod)。自动补齐到 2 的幂长度。
inline std::vector<long long> conv_or(const std::vector<long long>& a,
                                      const std::vector<long long>& b,
                                      long long mod = 998244353) {
    return fwt_detail::conv_impl(a, b, mod, fwt_or);
}

// 按位 AND 卷积：c[i & j] += a[i] * b[j] (mod)。自动补齐到 2 的幂长度。
inline std::vector<long long> conv_and(const std::vector<long long>& a,
                                       const std::vector<long long>& b,
                                       long long mod = 998244353) {
    return fwt_detail::conv_impl(a, b, mod, fwt_and);
}

// 按位 XOR 卷积：c[i ^ j] += a[i] * b[j] (mod)。要求 mod 为奇数，自动补齐到 2 的幂长度。
inline std::vector<long long> conv_xor(const std::vector<long long>& a,
                                       const std::vector<long long>& b,
                                       long long mod = 998244353) {
    assert(mod >= 1 && (mod & 1)); // XOR 逆变换需要 2 的逆元
    return fwt_detail::conv_impl(a, b, mod, fwt_xor);
}

} // namespace vc
