#pragma once
#include <bits/stdc++.h>

namespace vc {

inline bool is_prime(unsigned long long n);

namespace mrp_detail {

using u64 = unsigned long long;
using u128 = __uint128_t;

inline u64 mul_mod(u64 a, u64 b, u64 mod) {
    return (u64)((u128)a * b % mod);
}

inline u64 pow_mod(u64 a, u64 e, u64 mod) {
    u64 r = 1 % mod;
    while (e) {
        if (e & 1) r = mul_mod(r, a, mod);
        a = mul_mod(a, a, mod);
        e >>= 1;
    }
    return r;
}

inline u64 gcd_u64(u64 a, u64 b) {
    while (b) {
        u64 t = a % b;
        a = b;
        b = t;
    }
    return a;
}

inline u64 rho(u64 n) {
    static std::mt19937_64 rng(
        std::chrono::steady_clock::now().time_since_epoch().count());
    while (true) {
        u64 c = rng() % (n - 1) + 1;
        u64 s = 0, t = 0, val = 1;
        for (u64 goal = 1;; goal <<= 1, s = t, val = 1) {
            for (u64 step = 1; step <= goal; ++step) {
                t = (mul_mod(t, t, n) + c) % n;
                u64 diff = t > s ? t - s : s - t;
                val = mul_mod(val, diff, n);
                if (val == 0) break;
                if ((step & 127) == 0) {
                    u64 d = gcd_u64(val, n);
                    if (d > 1) {
                        if (d != n) return d;
                        break;
                    }
                }
            }
            u64 d = gcd_u64(val, n);
            if (d > 1) {
                if (d != n) return d;
                break;
            }
            if (goal > std::numeric_limits<u64>::max() / 2) break;
        }
    }
}

inline void factor(u64 n, std::vector<u64>& out) {
    if (n == 1) return;
    if (is_prime(n)) {
        out.push_back(n);
        return;
    }
    u64 d = rho(n);
    factor(d, out);
    factor(n / d, out);
}

} // namespace mrp_detail

// 64 位确定性 Miller-Rabin；分解为期望 O(n^{1/4})。
inline bool is_prime(unsigned long long n) {
    using mrp_detail::u64;
    if (n < 2) return false;
    for (u64 p : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL,
                  23ULL, 29ULL, 31ULL, 37ULL}) {
        if (n % p == 0) return n == p;
    }

    u64 d = n - 1;
    int s = 0;
    while (!(d & 1)) {
        d >>= 1;
        ++s;
    }
    for (u64 a : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL,
                  23ULL, 29ULL, 31ULL, 37ULL}) {
        if (a % n == 0) continue;
        u64 x = mrp_detail::pow_mod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int i = 1; i < s; ++i) {
            x = mrp_detail::mul_mod(x, x, n);
            if (x == n - 1) {
                ok = true;
                break;
            }
        }
        if (!ok) return false;
    }
    return true;
}

// 返回 n 的一个非平凡因子；要求 n 为合数。
inline unsigned long long pollard_rho(unsigned long long n) {
    assert(n >= 4 && !is_prime(n));
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    return mrp_detail::rho(n);
}

// 质因数分解（升序，含重数）；要求 n >= 1，factorize(1) 返回空。
inline std::vector<unsigned long long> factorize(unsigned long long n) {
    assert(n >= 1); // 0 不能分解
    std::vector<unsigned long long> res;
    mrp_detail::factor(n, res);
    std::sort(res.begin(), res.end());
    return res;
}

// 最大质因子；要求 n >= 2。
inline unsigned long long max_prime_factor(unsigned long long n) {
    assert(n >= 2); // 至少有一个质因子
    auto f = factorize(n);
    return f.back();
}

} // namespace vc
