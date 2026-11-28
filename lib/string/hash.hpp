#pragma once
#include <bits/stdc++.h>

namespace vc {

// 双 64 位哈希。所有 string_hash 对象共享同一组随机 base。
// 用法：
//   string_hash H(s);
//   H.get(l, r); // [l, r)
struct string_hash {
    using hash_t = std::pair<unsigned long long, unsigned long long>;

    int n; // 串长
    unsigned long long b1, b2; // 随机 base
    std::vector<unsigned long long> h1, h2; // 前缀哈希
    std::vector<unsigned long long> p1, p2; // base 幂

    explicit string_hash(const std::string& s) : n((int)s.size()) {
        static const auto base = [] {
            std::mt19937_64 rng(
                std::chrono::steady_clock::now().time_since_epoch().count());
            unsigned long long x = rng() | 1;
            unsigned long long y = rng() | 1;
            if (x == y) y ^= 2;
            return std::pair{x, y};
        }();
        b1 = base.first;
        b2 = base.second;

        h1.assign(n + 1, 0);
        h2.assign(n + 1, 0);
        p1.assign(n + 1, 1);
        p2.assign(n + 1, 1);
        for (int i = 0; i < n; ++i) {
            unsigned long long c = (unsigned char)s[i];
            h1[i + 1] = h1[i] * b1 + c;
            h2[i + 1] = h2[i] * b2 + c;
            p1[i + 1] = p1[i] * b1;
            p2[i + 1] = p2[i] * b2;
        }
    }

    // 返回 [l, r) 的双 64 位哈希；概率碰撞。
    hash_t get(int l, int r) const { // [l, r)
        return {h1[r] - h1[l] * p1[r - l],
                h2[r] - h2[l] * p2[r - l]};
    }
};

} // namespace vc
