#pragma once
#include <bits/stdc++.h>

namespace vc {

namespace debug_detail {
template <class T>
void print(const T& x) {
    std::cerr << x;
}

template <class T, class U>
void print(const std::pair<T, U>& p) {
    std::cerr << '(';
    print(p.first);
    std::cerr << ", ";
    print(p.second);
    std::cerr << ')';
}

template <class T>
void print(const std::vector<T>& v) {
    std::cerr << '[';
    for (int i = 0; i < (int)v.size(); ++i) {
        if (i) std::cerr << ", ";
        print(v[i]);
    }
    std::cerr << ']';
}

inline void out() {
    std::cerr << '\n';
}

template <class T, class... Rest>
void out(const T& x, const Rest&... rest) {
    print(x);
    if constexpr (sizeof...(rest)) std::cerr << ' ';
    out(rest...);
}
} // namespace debug_detail

// 调试输出，提交时不会产生输出。
// 用法：vc::dbg(a, b, vector);
#ifdef LOCAL
template <class... Args>
void dbg(const Args&... args) {
    debug_detail::out(args...);
}
#else
template <class... Args>
void dbg(const Args&...) {}
#endif

} // namespace vc
