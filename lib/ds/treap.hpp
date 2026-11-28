#pragma once
#include <bits/stdc++.h>

namespace vc {

// FHQ Treap（按值分裂）；支持重复值，期望 O(log n)。
struct fhq_treap {
    struct node {
        int l = 0, r = 0, sz = 0;
        unsigned prio = 0;
        int val = 0;
    };

    std::vector<node> tr;
    int root = 0;
    std::mt19937 rng;

    explicit fhq_treap(unsigned seed = 712367821) : rng(seed) {
        tr.emplace_back();
    }

    int size() const { return tr[root].sz; }
    bool empty() const { return root == 0; }

    void insert(int v) {
        int a, b;
        split(root, v, a, b);
        root = merge(merge(a, new_node(v)), b);
    }

    // 删除一个 v；不存在则不变。
    void erase(int v) {
        int a, b, c;
        split(root, v, a, b);
        split(b, (long long)v + 1, b, c);
        if (b) b = merge(tr[b].l, tr[b].r);
        root = merge(merge(a, b), c);
    }

    // 小于 v 的个数。
    int rank(int v) const {
        int p = root, res = 0;
        while (p) {
            if (tr[p].val < v) {
                res += tr[tr[p].l].sz + 1;
                p = tr[p].r;
            } else {
                p = tr[p].l;
            }
        }
        return res;
    }

    // 1-indexed 第 k 小。
    int kth(int k) const {
        assert(1 <= k && k <= size());
        int p = root;
        while (p) {
            int left = tr[tr[p].l].sz;
            if (k == left + 1) return tr[p].val;
            if (k <= left) {
                p = tr[p].l;
            } else {
                k -= left + 1;
                p = tr[p].r;
            }
        }
        return -1; // 不会到达
    }

    // 小于 v 的最大值；不存在返回 nullopt。
    std::optional<int> prev(int v) const {
        int p = root, res = 0;
        bool found = false;
        while (p) {
            if (tr[p].val < v) {
                res = tr[p].val;
                found = true;
                p = tr[p].r;
            } else {
                p = tr[p].l;
            }
        }
        if (!found) return std::nullopt;
        return res;
    }

    // 大于 v 的最小值；不存在返回 nullopt。
    std::optional<int> next(int v) const {
        int p = root, res = 0;
        bool found = false;
        while (p) {
            if (tr[p].val > v) {
                res = tr[p].val;
                found = true;
                p = tr[p].l;
            } else {
                p = tr[p].r;
            }
        }
        if (!found) return std::nullopt;
        return res;
    }

private:
    int new_node(int v) {
        tr.push_back({0, 0, 1, (unsigned)rng(), v});
        return (int)tr.size() - 1;
    }

    void pull(int p) {
        tr[p].sz = tr[tr[p].l].sz + tr[tr[p].r].sz + 1;
    }

    int merge(int a, int b) {
        if (!a || !b) return a | b;
        if (tr[a].prio > tr[b].prio) {
            tr[a].r = merge(tr[a].r, b);
            pull(a);
            return a;
        }
        tr[b].l = merge(a, tr[b].l);
        pull(b);
        return b;
    }

    // a 中的值 < v，b 中的值 >= v。
    void split(int p, long long v, int& a, int& b) {
        if (!p) {
            a = b = 0;
            return;
        }
        if (tr[p].val < v) {
            a = p;
            split(tr[p].r, v, tr[p].r, b);
            pull(a);
        } else {
            b = p;
            split(tr[p].l, v, a, tr[p].l);
            pull(b);
        }
    }
};

} // namespace vc
