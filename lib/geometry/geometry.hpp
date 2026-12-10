#pragma once
#include <bits/stdc++.h>

namespace vc {

namespace geometry_detail {

inline constexpr long double EPS = 1e-9L;

template <class T>
bool eq(T a, T b) {
    if constexpr (std::is_floating_point_v<T>)
        return std::fabs((long double)a - (long double)b) <= EPS;
    else
        return a == b;
}

} // namespace geometry_detail

// 几何：2D 点/向量；point<long long> 的 dot/cross 用 __int128 防止溢出。
// 浮点坐标（如 point_d）的几何判定使用 EPS = 1e-9。
// point::operator< / == 保持精确比较，以保证 std::sort 等容器的严格弱序。
template <class T>
struct point {
    T x{}, y{};

    point() = default;
    point(T x_, T y_) : x(x_), y(y_) {}

    point operator+(const point& p) const { return {x + p.x, y + p.y}; }
    point operator-(const point& p) const { return {x - p.x, y - p.y}; }
    point operator*(T k) const { return {x * k, y * k}; }
    point operator/(T k) const { return {x / k, y / k}; }

    bool operator<(const point& p) const {
        return x != p.x ? x < p.x : y < p.y;
    }
    bool operator==(const point& p) const { return x == p.x && y == p.y; }
};

// 返回 -1/0/1；浮点类型使用 EPS = 1e-9。
template <class T>
int sgn(T x) {
    if constexpr (std::is_floating_point_v<T>) {
        if (x > geometry_detail::EPS) return 1;
        if (x < -geometry_detail::EPS) return -1;
        return 0;
    } else {
        return (x > T{}) - (x < T{});
    }
}

template <class T>
T dot(point<T> a, point<T> b) {
    return a.x * b.x + a.y * b.y;
}

// 整数点积用 __int128，防止溢出。
inline __int128 dot(point<long long> a, point<long long> b) {
    return (__int128)a.x * b.x + (__int128)a.y * b.y;
}

// 二维叉积；point<long long> 返回 __int128。
template <class T>
T cross(point<T> a, point<T> b) {
    return a.x * b.y - a.y * b.x;
}

// 整数叉积用 __int128，防止溢出。
inline __int128 cross(point<long long> a, point<long long> b) {
    return (__int128)a.x * b.y - (__int128)a.y * b.x;
}

template <class T>
auto cross(point<T> o, point<T> a, point<T> b) { // (a-o)×(b-o)，正数左转
    return cross(a - o, b - o);
}

template <class T>
auto norm2(point<T> a) {
    return dot(a, a);
}

// 输入点集；返回逆时针凸包，去重且不含共线点。
// 空集/单点原样返回；point<long long> 叉积用 __int128。
template <class T>
std::vector<point<T>> convex_hull(std::vector<point<T>> p) {
    std::sort(p.begin(), p.end());
    p.erase(std::unique(p.begin(), p.end(), [](const point<T>& a, const point<T>& b) {
                return geometry_detail::eq(a.x, b.x) && geometry_detail::eq(a.y, b.y);
            }),
            p.end());
    if ((int)p.size() <= 1) return p;

    std::vector<point<T>> h;
    for (auto pt : p) {
        while (h.size() >= 2 && sgn(cross(h[h.size() - 2], h.back(), pt)) <= 0)
            h.pop_back();
        h.push_back(pt);
    }
    int lower = (int)h.size();
    for (int i = (int)p.size() - 2; i >= 0; --i) {
        while ((int)h.size() > lower && sgn(cross(h[h.size() - 2], h.back(), p[i])) <= 0)
            h.pop_back();
        h.push_back(p[i]);
    }
    h.pop_back();
    return h;
}

// 返回二倍有向面积；符号随点序方向；空多边形 0。
template <class T>
auto area2(const std::vector<point<T>>& p) {
    using R = decltype(cross(point<T>{}, point<T>{}));
    R s{};
    for (int i = 0; i < (int)p.size(); ++i)
        s += cross(p[i], p[(i + 1) % p.size()]);
    return s;
}

// 返回绝对面积；空多边形 0。
template <class T>
long double polygon_area(const std::vector<point<T>>& p) {
    return std::fabs((long double)area2(p)) / 2;
}

// 点 p 是否在闭线段 ab 上（含端点）。
template <class T>
bool on_segment(point<T> a, point<T> b, point<T> p) {
    return sgn(cross(b - a, p - a)) == 0 && sgn(dot(a - p, b - p)) <= 0;
}

// 两条闭线段是否相交；端点接触、共线重叠都算相交。
template <class T>
bool segment_intersect(point<T> a, point<T> b, point<T> c, point<T> d) {
    int o1 = sgn(cross(b - a, c - a));
    int o2 = sgn(cross(b - a, d - a));
    int o3 = sgn(cross(d - c, a - c));
    int o4 = sgn(cross(d - c, b - c));
    if (o1 != o2 && o3 != o4) return true;
    return (o1 == 0 && on_segment(a, b, c)) ||
           (o2 == 0 && on_segment(a, b, d)) ||
           (o3 == 0 && on_segment(c, d, a)) ||
           (o4 == 0 && on_segment(c, d, b));
}

// 简单多边形；边界算内部；空多边形 false。
// 整数坐标全程使用 __int128 叉积，无浮点误差。
template <class T>
bool point_in_polygon(point<T> p, const std::vector<point<T>>& poly) {
    int n = (int)poly.size();
    if (n == 0) return false;
    bool in = false;
    for (int i = 0, j = n - 1; i < n; j = i++) {
        point<T> a = poly[i], b = poly[j];
        if (on_segment(a, b, p)) return true;
        if ((sgn(a.y - p.y) > 0) != (sgn(b.y - p.y) > 0)) {
            if (sgn(a.y - b.y) > 0) std::swap(a, b);
            if (sgn(cross(a, b, p)) > 0) in = !in;
        }
    }
    return in;
}

using point_i = point<long long>;
using point_d = point<long double>;

} // namespace vc
