#pragma once
#include <bits/stdc++.h>

namespace vc {

// 扩展欧几里得：返回 gcd(a,b)，并求出 a*x + b*y = gcd(a,b)。
inline long long exgcd(long long a, long long b, long long& x, long long& y) {
    if (!b) {
        x = 1;
        y = 0;
        return a;
    }
    long long g = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return g;
}

// 模逆元，要求 gcd(a,m) = 1。
inline long long inv_mod(long long a, long long m) {
    a %= m;
    if (a < 0) a += m;
    assert(std::gcd(a, m) == 1);
    long long x, y;
    exgcd(a, m, x, y);
    x %= m;
    if (x < 0) x += m;
    return x;
}

// 解 a*x = b (mod m)，返回最小非负解；无解返回 nullopt。
inline std::optional<long long> linear_congruence(long long a, long long b, long long m) {
    a %= m;
    if (a < 0) a += m;
    b %= m;
    if (b < 0) b += m;
    long long x, y;
    long long g = exgcd(a, m, x, y);
    if (b % g) return std::nullopt;
    long long mod = m / g;
    x = (long long)((__int128)(b / g) * x % mod);
    if (x < 0) x += mod;
    return x;
}

} // namespace vc
