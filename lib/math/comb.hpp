#pragma once
#include <bits/stdc++.h>

namespace vc {

// 组合数。mod 需要是质数，且 n < mod。
// 用法：
//   comb C(n, 998244353);
//   C.C(n, k);
//   C.P(n, k);
struct comb {
    int mod; // 模数
    std::vector<long long> fact, ifact; // 阶乘、逆阶乘

    explicit comb(int n = 0, int mod_ = 998244353)
        : mod(mod_), fact(n + 1), ifact(n + 1) {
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

    // 要求 x 非 0；mod 需为质数。
    long long inv(long long x) const {
        assert(x % mod != 0); // 0 没有逆元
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
