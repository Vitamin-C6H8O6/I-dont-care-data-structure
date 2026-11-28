#pragma once
#include <bits/stdc++.h>

// __int128 的流输入输出。放在全局命名空间，std::cin >> x 才能直接找到。
inline std::ostream& operator<<(std::ostream& os, __int128 x) {
    if (x == 0) return os << '0';
    if (x < 0) {
        os << '-';
        x = -x;
    }
    std::string s;
    while (x) {
        s.push_back(char('0' + x % 10));
        x /= 10;
    }
    std::reverse(s.begin(), s.end());
    return os << s;
}

inline std::istream& operator>>(std::istream& is, __int128& x) {
    std::string s;
    if (!(is >> s)) return is;
    bool neg = false;
    int i = 0;
    if (!s.empty() && s[0] == '-') {
        neg = true;
        i = 1;
    }
    x = 0;
    for (; i < (int)s.size(); ++i) x = x * 10 + (s[i] - '0');
    if (neg) x = -x;
    return is;
}

namespace vc {

using i128 = __int128_t;
using u128 = __uint128_t;

// 整数平方根，n >= 0。
inline long long isqrt(long long n) {
    assert(n >= 0);
    long long r = (long long)std::sqrt((long double)n);
    while ((i128)(r + 1) * (r + 1) <= n) ++r;
    while ((i128)r * r > n) --r;
    return r;
}

// b > 0，向下取整。
inline long long floor_div(long long a, long long b) {
    assert(b > 0);
    long long q = a / b, r = a % b;
    if (r < 0) --q;
    return q;
}

// b > 0，向上取整。
inline long long ceil_div(long long a, long long b) {
    assert(b > 0);
    long long q = a / b, r = a % b;
    if (r > 0) ++q;
    return q;
}

} // namespace vc
