#pragma once
#include <bits/stdc++.h>

namespace vc {

// Li Chao 树：维护直线 y = kx + b 在闭区间 [l, r] 整数 x 上的最大值；O(log C)。
// 查询前必须至少 add_line 一次。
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

    // 查询 x 处的最大值；要求至少插入过一条直线。
    long long query(long long x) const {
        assert(xmin <= x && x <= xmax);
        assert(tr[0].ln.has); // 必须先 add_line
        return query(0, xmin, xmax, x);
    }

private:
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
        long long res = tr[p].ln.eval(x); // p 一定有直线
        if (l == r) return res;
        long long mid = l + (r - l) / 2;
        if (x <= mid && tr[p].l) res = std::max(res, query(tr[p].l, l, mid, x));
        if (x > mid && tr[p].r) res = std::max(res, query(tr[p].r, mid + 1, r, x));
        return res;
    }
};

} // namespace vc
