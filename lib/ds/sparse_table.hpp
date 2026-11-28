#pragma once
#include <bits/stdc++.h>

namespace vc {

// 静态区间查询，要求 M::op 可结合且幂等（min/max/gcd）。
// M 需要提供：
//   using S;
//   static S op(S, S);
//   static S e();
//
// 用法：
//   struct min_monoid {
//       using S = long long;
//       static S op(S a, S b) { return std::min(a, b); }
//       static S e() { return std::numeric_limits<long long>::max(); }
//   };
//   sparse_table<min_monoid> st(a);
//   st.prod(l, r); // [l, r)
template <class M>
struct sparse_table {
    using S = typename M::S;

    int n, lg; // 长度、层数
    std::vector<std::vector<S>> st; // st[k][i] 覆盖 [i, i+2^k)

    sparse_table() : n(0), lg(0) {}

    explicit sparse_table(const std::vector<S>& a) : n((int)a.size()) {
        lg = n ? (int)std::__lg((unsigned)n) + 1 : 0;
        st.assign(lg, std::vector<S>(n, M::e()));
        if (n) st[0] = a;
        for (int k = 1; k < lg; ++k) {
            int len = 1 << k;
            int half = len >> 1;
            for (int i = 0; i + len <= n; ++i)
                st[k][i] = M::op(st[k - 1][i], st[k - 1][i + half]);
        }
    }

    S prod(int l, int r) const { // [l, r)
        if (l >= r) return M::e();
        int k = (int)std::__lg((unsigned)(r - l));
        return M::op(st[k][l], st[k][r - (1 << k)]);
    }

    S all_prod() const { // 整个区间
        return prod(0, n);
    }
};

} // namespace vc
