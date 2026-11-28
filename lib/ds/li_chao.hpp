#pragma once
#include <bits/stdc++.h>

namespace vc {

// Li Chao 树：维护直线 y = kx + b 在整数 x 上的最大值；O(log C)。
struct li_chao {
    struct line {
        long long k = 0, b = 0;
        bool has = false;
        long long eval(long long x) const { return k * x + b; }
    };

    struct node {
        line ln;
        int l = 0, r = 0;
    };

    long long xmin, xmax;
    std::vector<node> tr;

    li_chao(long long l, long long r) : xmin(l), xmax(r) {
        assert(l <= r);
        tr.emplace_back();
    }

    void add_line(long long k, long long b) {
        add_line(0, xmin, xmax, {k, b, true});
    }

    // 查询 x 处的最大值；没有直线时返回 NEG。
    long long query(long long x) const {
        assert(xmin <= x && x <= xmax);
        return query(0, xmin, xmax, x);
    }

private:
    static constexpr long long NEG = std::numeric_limits<long long>::min() / 4;

    int new_node() {
        tr.emplace_back();
        return (int)tr.size() - 1;
    }

    void add_line(int p, long long l, long long r, line nw) {
        if (!tr[p].ln.has) {
            tr[p].ln = nw;
            return;
        }

        long long mid = l + (r - l) / 2;
        bool left = nw.eval(l) > tr[p].ln.eval(l);
        bool middle = nw.eval(mid) > tr[p].ln.eval(mid);
        if (middle) std::swap(tr[p].ln, nw);
        if (l == r) return;

        if (left != middle) {
            int child = tr[p].l ? tr[p].l : new_node();
            tr[p].l = child;
            add_line(child, l, mid, nw);
        } else {
            int child = tr[p].r ? tr[p].r : new_node();
            tr[p].r = child;
            add_line(child, mid + 1, r, nw);
        }
    }

    long long query(int p, long long l, long long r, long long x) const {
        long long res = tr[p].ln.has ? tr[p].ln.eval(x) : NEG;
        if (l == r) return res;
        long long mid = l + (r - l) / 2;
        if (x <= mid && tr[p].l) res = std::max(res, query(tr[p].l, l, mid, x));
        if (x > mid && tr[p].r) res = std::max(res, query(tr[p].r, mid + 1, r, x));
        return res;
    }
};

} // namespace vc
