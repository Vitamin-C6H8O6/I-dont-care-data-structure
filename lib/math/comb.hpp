#pragma once
#include <bits/stdc++.h>

namespace vc {

// 组合数：C / P / H / catalan / lucas。mod 需为质数，预处理范围 n < mod。
// 用法：
//   comb C(n, 998244353);
//   C.C(n, k);       // 组合数
//   C.P(n, k);       // 排列数
//   C.H(n, k);       // 可重组合（n 类选 k 个）
//   C.catalan(n);    // 第 n 个卡特兰数（需预处理到 2n）
//   C.lucas(n, k);   // 大 n, k 对小质数 mod 的组合数（需预处理到 mod - 1）
struct comb {
    int mod; // 模数
    std::vector<long long> fact, ifact; // 阶乘、逆阶乘

    explicit comb(int n = 0, int mod_ = 998244353)
        : mod(mod_), fact(n + 1), ifact(n + 1) {
        assert(n >= 0 && mod >= 2); // 预处理范围非负且模数 >= 2
        fact[0] = 1;
        for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i % mod;
        ifact[n] = pow_mod(fact[n], mod - 2);
        for (int i = n; i >= 1; --i) ifact[i - 1] = ifact[i] * i % mod;
    }

    // 组合数；k 越界返回 0，n 不能超过预处理范围。
    long long C(int n, int k) const {
        if (k < 0 || k > n) return 0;
        assert(n < (int)fact.size()); // n 不能超过预处理范围
        return fact[n] * ifact[k] % mod * ifact[n - k] % mod;
    }

    // 排列数；k 越界返回 0，n 不能超过预处理范围。
    long long P(int n, int k) const {
        if (k < 0 || k > n) return 0;
        assert(n < (int)fact.size());
        return fact[n] * ifact[n - k] % mod;
    }

    // 可重组合 H(n, k) = C(n + k - 1, k)：n 类物品可重复选 k 个（隔板法）。
    // 场景：k 个无标号球放进 n 个有标号盒（允许空）、非负整数方程 x_1+...+x_n = k 解数。
    long long H(int n, int k) const {
        if (n < 0 || k < 0) return 0;
        if (n == 0) return k == 0 ? 1 : 0;
        return C(n + k - 1, k);
    }

    // 卡特兰数 C_n = C(2n, n) / (n + 1)；需预处理到 2n。
    // 场景：n 对合法括号序列、n 点二叉树形态、不越过对角线的格路、出栈序列计数。
    long long catalan(int n) const {
        if (n < 0) return 0;
        assert(2 * n < (int)fact.size()); // 需预处理到 2n
        return (C(2 * n, n) - C(2 * n, n - 1) + mod) % mod;
    }

    // 卢卡斯定理：求大 n, k (<= 1e18) 对小质数 mod 的组合数；O(log_mod n)。
    // 场景：n, k 很大但质数模数较小（如 mod <= 1e6）；需预处理至少到 mod - 1。
    long long lucas(long long n, long long k) const {
        if (k < 0 || k > n) return 0;
        if (k == 0) return 1;
        assert((int)fact.size() >= mod); // 预处理范围需至少到 mod - 1
        return lucas(n / mod, k / mod) * C((int)(n % mod), (int)(k % mod)) % mod;
    }

    // 要求 x 非 0（模 mod）；mod 需为质数。
    long long inv(long long x) const {
        x %= mod;
        if (x < 0) x += mod;
        assert(x != 0); // 0 没有逆元
        return pow_mod(x, mod - 2);
    }

private:
    long long pow_mod(long long a, long long e) const {
        long long r = 1;
        while (e) {
            if (e & 1) r = r * a % mod;
            a = a * a % mod;
            e >>= 1;
        }
        return r;
    }
};

} // namespace vc
