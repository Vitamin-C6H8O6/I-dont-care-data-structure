#pragma once
#include <bits/stdc++.h>

namespace vc {

// 答案二分：在闭区间 [l, r] 中找最小的 x，使 check(x) 为真。
// check 需单调（false ... false true ... true），且 check(r) == true。
template <class F>
long long binary_search_min(long long l, long long r, F check) {
    assert(l <= r); // 区间非空
    while (l < r) {
        long long m = l + (long long)(((__int128)r - l) / 2);
        if (check(m)) r = m;
        else l = m + 1;
    }
    return l;
}

// 答案二分：在闭区间 [l, r] 中找最大的 x，使 check(x) 为真。
// check 需单调（true ... true false ... false），且 check(l) == true。
template <class F>
long long binary_search_max(long long l, long long r, F check) {
    assert(l <= r); // 区间非空
    while (l < r) {
        long long m = l + (long long)(((__int128)r - l + 1) / 2);
        if (check(m)) l = m;
        else r = m - 1;
    }
    return l;
}

// 浮点二分：已知 check(ng) == false, check(ok) == true，返回边界。
// iterations = 100 对 double 足够。
template <class F>
double binary_search_real(double ng, double ok, F check, int iterations = 100) {
    for (int i = 0; i < iterations; ++i) {
        double m = (ng + ok) / 2;
        if (check(m)) ok = m;
        else ng = m;
    }
    return ok;
}

// 三分求单峰函数在闭区间 [l, r] 上的最大值。返回最大值本身。
template <class F>
auto ternary_max(long long l, long long r, F f) {
    assert(l <= r); // 区间非空
    using T = decltype(f(l));
    while (r - l > 3) {
        long long m1 = l + (r - l) / 3;
        long long m2 = r - (r - l) / 3;
        if (f(m1) < f(m2)) l = m1 + 1;
        else r = m2 - 1;
    }
    T res = f(l);
    for (long long x = l + 1; x <= r; ++x) res = std::max(res, f(x));
    return res;
}

// 三分求单峰函数在闭区间 [l, r] 上的最小值。返回最小值本身。
template <class F>
auto ternary_min(long long l, long long r, F f) {
    assert(l <= r); // 区间非空
    using T = decltype(f(l));
    while (r - l > 3) {
        long long m1 = l + (r - l) / 3;
        long long m2 = r - (r - l) / 3;
        if (f(m1) > f(m2)) l = m1 + 1;
        else r = m2 - 1;
    }
    T res = f(l);
    for (long long x = l + 1; x <= r; ++x) res = std::min(res, f(x));
    return res;
}

// 连续三分：单峰函数在闭区间 [l, r] 上的最大值点。
template <class F>
double ternary_max_real(double l, double r, F f, int iterations = 100) {
    assert(l <= r); // 区间非空
    for (int i = 0; i < iterations; ++i) {
        double m1 = l + (r - l) / 3;
        double m2 = r - (r - l) / 3;
        if (f(m1) < f(m2)) l = m1;
        else r = m2;
    }
    return (l + r) / 2;
}

// 连续三分：单峰函数在闭区间 [l, r] 上的最小值点。
template <class F>
double ternary_min_real(double l, double r, F f, int iterations = 100) {
    assert(l <= r); // 区间非空
    for (int i = 0; i < iterations; ++i) {
        double m1 = l + (r - l) / 3;
        double m2 = r - (r - l) / 3;
        if (f(m1) > f(m2)) l = m1;
        else r = m2;
    }
    return (l + r) / 2;
}

} // namespace vc
