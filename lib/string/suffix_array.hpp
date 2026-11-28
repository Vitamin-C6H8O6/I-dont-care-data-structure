#pragma once
#include <bits/stdc++.h>

namespace vc {

// 后缀数组 + LCP；sa/rank 0-indexed，lcp[i] = LCP(sa[i-1], sa[i])。
// 支持字符串，或值非负的整数序列；O(n log n) 建表，O(n) 求 LCP。
struct suffix_array {
    int n = 0;
    std::vector<int> sa, rank, lcp;

    explicit suffix_array(const std::string& s) {
        build(std::vector<int>(s.begin(), s.end()));
    }

    explicit suffix_array(const std::vector<int>& s) { build(s); }

private:
    void build(const std::vector<int>& s) {
        n = (int)s.size();
        if (n == 0) return;

        int N = n + 1;
        std::vector<int> a(N);
        for (int i = 0; i < n; ++i) a[i] = s[i] + 1; // s[i] 必须非负
        a[n] = 0; // 哨兵

        std::vector<int> p(N), c(N);
        std::iota(p.begin(), p.end(), 0);
        std::sort(p.begin(), p.end(),
                  [&](int i, int j) { return a[i] < a[j]; });
        c[p[0]] = 0;
        for (int i = 1; i < N; ++i)
            c[p[i]] = c[p[i - 1]] + (a[p[i]] != a[p[i - 1]]);

        std::vector<int> cnt(N), pn(N), cn(N);
        int classes = c[p[N - 1]] + 1;
        for (int len = 1; len < N; len <<= 1) {
            for (int i = 0; i < N; ++i) pn[i] = (p[i] - len + N) % N;

            std::fill(cnt.begin(), cnt.begin() + classes, 0);
            for (int i = 0; i < N; ++i) ++cnt[c[pn[i]]];
            for (int i = 1; i < classes; ++i) cnt[i] += cnt[i - 1];
            for (int i = N - 1; i >= 0; --i)
                p[--cnt[c[pn[i]]]] = pn[i];

            cn[p[0]] = 0;
            for (int i = 1; i < N; ++i) {
                std::pair<int, int> cur = {c[p[i]], c[(p[i] + len) % N]};
                std::pair<int, int> pre = {c[p[i - 1]], c[(p[i - 1] + len) % N]};
                cn[p[i]] = cn[p[i - 1]] + (cur != pre);
            }
            c.swap(cn);
            classes = c[p[N - 1]] + 1;
            if (classes == N) break;
        }

        sa.assign(p.begin() + 1, p.end());
        rank.assign(n, 0);
        for (int i = 0; i < n; ++i) rank[sa[i]] = i;

        lcp.assign(n, 0);
        int k = 0;
        for (int i = 0; i < n; ++i) {
            int r = rank[i];
            if (r == 0) continue;
            int j = sa[r - 1];
            while (i + k < n && j + k < n && s[i + k] == s[j + k]) ++k;
            lcp[r] = k;
            if (k) --k;
        }
    }
};

} // namespace vc
