#pragma once
#include <bits/stdc++.h>

namespace vc {

inline std::uint64_t mix64(std::uint64_t x) {
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

inline std::uint64_t splitmix64_next(std::uint64_t& x) {
    return mix64(x += 0x9e3779b97f4a7c15ULL);
}

// splitmix64 随机数生成器。
struct splitmix64 {
    std::uint64_t x;

    explicit splitmix64(std::uint64_t seed = 0) : x(seed) {}

    std::uint64_t operator()() {
        return splitmix64_next(x);
    }
};

// 防卡哈希，给 unordered_map / unordered_set 用。
// 用法：unordered_map<long long, int, vc::custom_hash> mp;
struct custom_hash {
    std::size_t operator()(std::uint64_t x) const {
        static const std::uint64_t FIXED_RANDOM =
            std::chrono::steady_clock::now().time_since_epoch().count();
        return (std::size_t)mix64(x + FIXED_RANDOM);
    }
};

// pair 哈希。
template <class T, class U>
struct pair_hash {
    std::size_t operator()(const std::pair<T, U>& p) const {
        std::uint64_t h1 = std::hash<T>{}(p.first);
        std::uint64_t h2 = std::hash<U>{}(p.second);
        return custom_hash{}(h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2)));
    }
};

} // namespace vc
