#pragma once
#include <bits/stdc++.h>

namespace vc {

struct crt_result {
    long long x;   // 最小非负解
    long long mod; // 模数 lcm
};

namespace crt_detail {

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

} // namespace crt_detail

// 合并 x = a_i (mod m_i)，不要求模数互质；无解返回 nullopt。O(k log mod)。
inline std::optional<crt_result> crt(
    const std::vector<std::pair<long long, long long>>& equations) {
    long long a = 0, m = 1;
    for (auto [a2, m2] : equations) {
        assert(m2 > 0);
        a2 %= m2;
        if (a2 < 0) a2 += m2;

        long long g = std::gcd(m, m2);
        __int128 diff = (__int128)a2 - a;
        if (diff % g != 0) return std::nullopt;

        long long p, q;
        crt_detail::exgcd(m / g, m2 / g, p, q);
        long long mod2 = m2 / g;
        long long t = (long long)((diff / g % mod2 + mod2) % mod2 * p % mod2);
        if (t < 0) t += mod2;

        if (m / g > std::numeric_limits<long long>::max() / m2)
            return std::nullopt; // lcm 超出 long long
        long long lcm = m / g * m2;
        a = (long long)(((__int128)a + (__int128)m * t) % lcm);
        if (a < 0) a += lcm;
        m = lcm;
    }
    return crt_result{a, m};
}

inline std::optional<crt_result> crt(const std::vector<long long>& a,
                                     const std::vector<long long>& m) {
    assert(a.size() == m.size());
    std::vector<std::pair<long long, long long>> equations;
    equations.reserve(a.size());
    for (int i = 0; i < (int)a.size(); ++i)
        equations.push_back({a[i], m[i]});
    return crt(equations);
}

} // namespace vc
