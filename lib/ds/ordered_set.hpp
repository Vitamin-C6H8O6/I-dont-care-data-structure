#pragma once
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

namespace vc {

// 有序集合（PBDS），仅 GCC 可用。
//
// 用法：
//   #include "lib/ordered_set.hpp"
//   vc::ordered_set<int> s;
//
//   s.insert(x);              // 插入；重复元素不会插入
//   s.erase(x);               // 删除所有等于 x 的元素，返回删除个数
//   s.order_of_key(x);        // 严格小于 x 的元素个数，0-indexed
//   *s.find_by_order(k);      // 第 k 小（0-indexed），要求 k < s.size()
//   s.lower_bound(x);         // 第一个 >= x 的迭代器
//   s.upper_bound(x);         // 第一个 > x 的迭代器
//   s.find(x);                // 查找；找不到返回 s.end()
//   s.size(); s.empty(); s.clear();
//
// 例子：
//   vc::ordered_set<int> s;
//   s.insert(3); s.insert(1); s.insert(4);
//   s.order_of_key(3);        // 1，只有 1 比 3 小
//   *s.find_by_order(1);      // 3，第 2 小
//
// 注意：
// - 这是 set，不允许重复元素。
//   需要 multiset 可以用 ordered_set<pair<T, int>>，插入 {x, id}。
// - find_by_order(k) 在 k >= size() 时返回 end()，不要直接解引用。
// - order_of_key(x) 统计的是严格小于 x 的个数。
// - 复杂度：插入/删除/排名/第 k 小均为 O(log n)。
template <class T>
using ordered_set = __gnu_pbds::tree<
    T, __gnu_pbds::null_type, std::less<T>,
    __gnu_pbds::rb_tree_tag,
    __gnu_pbds::tree_order_statistics_node_update>;

} // namespace vc
