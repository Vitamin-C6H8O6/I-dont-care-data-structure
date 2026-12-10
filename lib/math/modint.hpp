#pragma once
#include <bits/stdc++.h>

namespace vc {

namespace modint_detail {
inline long long inv_mod(long long a, long long m) {
    assert(std::gcd(a, m) == 1); // 必须互质
    long long b = m, u = 1, v = 0;
    while (b) {
        long long t = a / b;
        a -= t * b;
        std::swap(a, b);
        u -= t * v;
        std::swap(u, v);
    }
    u %= m;
    if (u < 0) u += m;
    return u;
}
} // namespace modint_detail

// 静态模数 modint。要求 MOD 与运算数互质（通常为质数）。
template <int MOD>
struct modint {
    static_assert(MOD >= 1);

    using mint = modint;

    static constexpr int mod = MOD;
    int v; // 值域 [0, mod)

    modint() : v(0) {}
    modint(long long x) {
        x %= MOD;
        if (x < 0) x += MOD;
        v = (int)x;
    }

    static mint raw(int x) {
        mint m;
        m.v = x;
        return m;
    }

    int val() const { return v; }

    mint& operator++() {
        if (++v == MOD) v = 0;
        return *this;
    }

    mint& operator--() {
        if (v-- == 0) v = MOD - 1;
        return *this;
    }

    mint operator-() const {
        return raw(v ? MOD - v : 0);
    }

    mint& operator+=(const mint& a) {
        long long s = (long long)v + a.v;
        if (s >= MOD) s -= MOD;
        v = (int)s;
        return *this;
    }

    mint& operator-=(const mint& a) {
        long long s = (long long)v - a.v;
        if (s < 0) s += MOD;
        v = (int)s;
        return *this;
    }

    mint& operator*=(const mint& a) {
        v = (long long)v * a.v % MOD;
        return *this;
    }

    mint& operator/=(const mint& a) {
        return *this *= a.inv();
    }

    mint pow(long long n) const {
        assert(n >= 0); // 指数不能为负
        mint r = 1, x = *this;
        while (n) {
            if (n & 1) r *= x;
            x *= x;
            n >>= 1;
        }
        return r;
    }

    // 要求 v 非零且与 MOD 互质。
    mint inv() const {
        return raw((int)modint_detail::inv_mod(v, MOD));
    }

    friend mint operator+(mint a, const mint& b) { return a += b; }
    friend mint operator-(mint a, const mint& b) { return a -= b; }
    friend mint operator*(mint a, const mint& b) { return a *= b; }
    friend mint operator/(mint a, const mint& b) { return a /= b; }

    friend bool operator==(const mint& a, const mint& b) { return a.v == b.v; }
    friend bool operator!=(const mint& a, const mint& b) { return a.v != b.v; }

    friend std::ostream& operator<<(std::ostream& os, const mint& a) {
        return os << a.v;
    }

    friend std::istream& operator>>(std::istream& is, mint& a) {
        long long x;
        is >> x;
        a = mint(x);
        return is;
    }
};

using modint998244353 = modint<998244353>;
using modint1000000007 = modint<1000000007>;

// 动态模数 modint。使用前调用 set_mod。
struct dynamic_modint {
    using mint = dynamic_modint;

    static inline int mod = 998244353;
    int v; // 值域 [0, mod)

    // 设置全局动态模数。
    static void set_mod(int m) {
        assert(m >= 1);
        mod = m;
    }

    dynamic_modint() : v(0) {}
    dynamic_modint(long long x) {
        x %= mod;
        if (x < 0) x += mod;
        v = (int)x;
    }

    static mint raw(int x) {
        mint m;
        m.v = x;
        return m;
    }

    int val() const { return v; }

    mint& operator++() {
        if (++v == mod) v = 0;
        return *this;
    }

    mint& operator--() {
        if (v-- == 0) v = mod - 1;
        return *this;
    }

    mint operator-() const {
        return raw(v ? mod - v : 0);
    }

    mint& operator+=(const mint& a) {
        long long s = (long long)v + a.v;
        if (s >= mod) s -= mod;
        v = (int)s;
        return *this;
    }

    mint& operator-=(const mint& a) {
        long long s = (long long)v - a.v;
        if (s < 0) s += mod;
        v = (int)s;
        return *this;
    }

    mint& operator*=(const mint& a) {
        v = (long long)v * a.v % mod;
        return *this;
    }

    mint& operator/=(const mint& a) {
        return *this *= a.inv();
    }

    mint pow(long long n) const {
        assert(n >= 0); // 指数不能为负
        mint r = 1, x = *this;
        while (n) {
            if (n & 1) r *= x;
            x *= x;
            n >>= 1;
        }
        return r;
    }

    // 要求 v 与 mod 互质。
    mint inv() const {
        return raw((int)modint_detail::inv_mod(v, mod));
    }

    friend mint operator+(mint a, const mint& b) { return a += b; }
    friend mint operator-(mint a, const mint& b) { return a -= b; }
    friend mint operator*(mint a, const mint& b) { return a *= b; }
    friend mint operator/(mint a, const mint& b) { return a /= b; }

    friend bool operator==(const mint& a, const mint& b) { return a.v == b.v; }
    friend bool operator!=(const mint& a, const mint& b) { return a.v != b.v; }

    friend std::ostream& operator<<(std::ostream& os, const mint& a) {
        return os << a.v;
    }

    friend std::istream& operator>>(std::istream& is, mint& a) {
        long long x;
        is >> x;
        a = mint(x);
        return is;
    }
};

} // namespace vc
