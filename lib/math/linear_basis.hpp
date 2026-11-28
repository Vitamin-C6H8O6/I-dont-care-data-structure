#pragma once
#include <bits/stdc++.h>

namespace vc {

// 异或线性基：处理非负 63 位整数；单次操作 O(63)。
struct linear_basis {
    static constexpr int B = 63;
    std::array<long long, B> d{}; // d[i] 的最高位为 i
    int cnt = 0; // 线性基大小

    bool insert(long long x) {
        for (int i = B - 1; i >= 0; --i) {
            if (!(x >> i & 1)) continue;
            if (!d[i]) {
                d[i] = x;
                ++cnt;
                return true;
            }
            x ^= d[i];
        }
        return false;
    }

    bool contains(long long x) const {
        for (int i = B - 1; i >= 0; --i)
            if (x >> i & 1) x ^= d[i];
        return x == 0;
    }

    // 与 x 异或能得到的最大值。
    long long max_xor(long long x = 0) const {
        for (int i = B - 1; i >= 0; --i)
            if ((x ^ d[i]) > x) x ^= d[i];
        return x;
    }

    int rank() const { return cnt; }

    // 第 k 小（0-indexed，包含 0）；越界返回 nullopt。
    std::optional<long long> kth(long long k) const {
        auto b = d;
        for (int i = 0; i < B; ++i)
            for (int j = 0; j < i; ++j)
                if (b[i] >> j & 1) b[i] ^= b[j];

        std::vector<long long> v;
        for (int i = 0; i < B; ++i)
            if (b[i]) v.push_back(b[i]);
        if (k < 0) return std::nullopt;
        if (cnt < 63 && k >= (1LL << cnt)) return std::nullopt;

        long long res = 0;
        for (int i = 0; i < (int)v.size(); ++i)
            if (k >> i & 1) res ^= v[i];
        return res;
    }

    // 最小非零异或；空基返回 0。
    long long min_xor() const {
        for (int i = 0; i < B; ++i)
            if (d[i]) return d[i];
        return 0;
    }
};

} // namespace vc
