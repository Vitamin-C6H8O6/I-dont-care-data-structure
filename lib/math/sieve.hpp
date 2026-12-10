#pragma once
#include <bits/stdc++.h>

namespace vc {

// 线性筛：SPF、质数、phi、mu。
// 用法：
//   sieve sv(n);
//   sv.is_prime(x);
//   sv.factorize(x);
//   sv.divisors(x);
struct sieve {
    std::vector<int> spf; // 最小质因子
    std::vector<int> primes; // 质数表
    std::vector<int> phi; // 欧拉函数
    std::vector<int> mu; // 莫比乌斯函数

    explicit sieve(int n = 0) : spf(n + 1), phi(n + 1), mu(n + 1) {
        assert(n >= 0); // 筛的范围不能为负
        if (n >= 1) phi[1] = mu[1] = 1;
        for (int i = 2; i <= n; ++i) {
            if (!spf[i]) {
                spf[i] = i;
                primes.push_back(i);
                phi[i] = i - 1;
                mu[i] = -1;
            }
            for (int p : primes) {
                if (p > spf[i] || 1LL * i * p > n) break;
                int x = i * p;
                spf[x] = p;
                if (p == spf[i]) {
                    phi[x] = phi[i] * p;
                    mu[x] = 0;
                } else {
                    phi[x] = phi[i] * (p - 1);
                    mu[x] = -mu[i];
                }
            }
        }
    }

    // 0/1/负数返回 false；x 不能超过筛的范围。
    bool is_prime(int x) const {
        assert(x < (int)spf.size()); // 不能超过筛的范围
        return x >= 2 && spf[x] == x;
    }

    // 质因数分解为 (p,e)；要求 1 <= x <= n。
    std::vector<std::pair<int, int>> factorize(int x) const {
        assert(1 <= x && x < (int)spf.size()); // 不能超过筛的范围
        std::vector<std::pair<int, int>> res;
        while (x > 1) {
            int p = spf[x], e = 0;
            while (x % p == 0) {
                x /= p;
                ++e;
            }
            res.push_back({p, e});
        }
        return res;
    }
    
    // 返回 x 的乱序约数；要求 1 <= x <= n。
    std::vector<long long> divisors(int x) const {
        std::vector<long long> res{1};
        for (auto [p, e] : factorize(x)) {
            int sz = (int)res.size();
            long long pw = 1;
            for (int i = 1; i <= e; ++i) {
                pw *= p;
                for (int j = 0; j < sz; ++j) res.push_back(res[j] * pw);
            }
        }
        return res;
    }
};

} // namespace vc
