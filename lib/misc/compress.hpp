#pragma once
#include <bits/stdc++.h>

namespace vc {

// 离散化。
// 用法：
//   compress c(a);
//   c.id(x);     // x 的排名
//   c.value(i);  // 排名 i 对应的原值
//   c.size();    // 不同值个数
struct compress {
    std::vector<long long> xs; // 排序去重后的值

    explicit compress(std::vector<long long> a) : xs(std::move(a)) {
        std::sort(xs.begin(), xs.end());
        xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
    }

    int id(long long x) const {
        auto it = std::lower_bound(xs.begin(), xs.end(), x);
        assert(it != xs.end() && *it == x); // x 必须存在
        return (int)(it - xs.begin());
    }

    int operator()(long long x) const {
        return id(x);
    }

    long long value(int i) const {
        return xs[i];
    }

    int size() const {
        return (int)xs.size();
    }
};

} // namespace vc
