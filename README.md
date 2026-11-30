# vc 模板库

个人 ICPC / Codeforces C++17 模板库。

- 每个实现文件自包含，只依赖标准库，不 include 其他模板文件。
- 只保留 `lib/all.hpp` 一个顶层聚合头；没有单文件转发头。
- 平时写题直接 include 子目录文件，或本地调试时 include `lib/all.hpp`。
- `iter/` 是迭代版参考，不进入 `all.hpp`，避免和递归版重定义。

## 使用

```cpp
#include "lib/ds/segtree.hpp"
#include "lib/graph/dijkstra.hpp"
#include "lib/string/suffix_array.hpp"
```

本地调试可以：

```cpp
#include "lib/all.hpp"
```

`all.hpp` 不包含 `iter/`。不要同时 include 同一算法的递归版和迭代版，`vc::segtree` / `vc::scc` / `vc::two_sat` 会重定义。

## 文件与练习

“练习”一列是洛谷上对应的模板题或直接应用题。基础工具没有严格模板题，给了适合做编译/调试练习的题。

### base

| 文件 | 内容 | 洛谷练习 |
|---|---|---|
| `base/debug.hpp` | `dbg(...)` 调试输出 | [P1001 A+B Problem](https://www.luogu.com.cn/problem/P1001) |
| `base/fast_io.hpp` | `fread/fwrite` 快速整数读写 | [P10815【模板】快速读入](https://www.luogu.com.cn/problem/P10815) |
| `base/hash.hpp` | `splitmix64` / `custom_hash` | [P1102 A-B 数对](https://www.luogu.com.cn/problem/P1102) |
| `base/int_utils.hpp` | `__int128`、`isqrt`、`floor_div` | [P1001 A+B Problem](https://www.luogu.com.cn/problem/P1001) |

### ds

| 文件 | 内容 | 洛谷练习 |
|---|---|---|
| `ds/dsu.hpp` | 普通 / 带权 / 可撤销并查集 | [P3367【模板】并查集](https://www.luogu.com.cn/problem/P3367)、[P2024 食物链](https://www.luogu.com.cn/problem/P2024)、[P5787 线段树分治](https://www.luogu.com.cn/problem/P5787) |
| `ds/fenwick.hpp` | 一维 / 二维 / 区间树状数组 | [P3374【模板】树状数组 1](https://www.luogu.com.cn/problem/P3374)、[P3368【模板】树状数组 2](https://www.luogu.com.cn/problem/P3368)、[P4054 计数问题](https://www.luogu.com.cn/problem/P4054) |
| `ds/segtree.hpp` | 单点修改、区间查询线段树 | [P1531 I Hate It](https://www.luogu.com.cn/problem/P1531) |
| `ds/lazy_segtree.hpp` | 区间修改、区间查询线段树 | [P3372【模板】线段树 1](https://www.luogu.com.cn/problem/P3372)、[P3373【模板】线段树 2](https://www.luogu.com.cn/problem/P3373) |
| `ds/ordered_set.hpp` | PBDS 有序集合 | [P3369【模板】普通平衡树](https://www.luogu.com.cn/problem/P3369) |
| `ds/sparse_table.hpp` | 静态 RMQ ST 表 | [P3865【模板】ST 表](https://www.luogu.com.cn/problem/P3865) |
| `ds/li_chao.hpp` | Li Chao 树（整条直线） | [P4254 Blue Mary 开公司](https://www.luogu.com.cn/problem/P4254) |
| `ds/persistent_segtree.hpp` | 可持久化线段树，区间第 k 小 | [P3834【模板】可持久化线段树 2](https://www.luogu.com.cn/problem/P3834) |
| `ds/treap.hpp` | FHQ Treap 普通平衡树 | [P3369【模板】普通平衡树](https://www.luogu.com.cn/problem/P3369) |

### math

| 文件 | 内容 | 洛谷练习 |
|---|---|---|
| `math/comb.hpp` | 组合数、排列数 | [P1313 计算系数](https://www.luogu.com.cn/problem/P1313) |
| `math/crt.hpp` | CRT / exCRT | [P1495【模板】中国剩余定理](https://www.luogu.com.cn/problem/P1495)、[P4777【模板】扩展中国剩余定理](https://www.luogu.com.cn/problem/P4777) |
| `math/exgcd.hpp` | exgcd、模逆元、线性同余 | [P1082 同余方程](https://www.luogu.com.cn/problem/P1082) |
| `math/linear_basis.hpp` | 异或线性基 | [P3812【模板】线性基](https://www.luogu.com.cn/problem/P3812) |
| `math/matrix.hpp` | 矩阵乘法 / 快速幂 / 行列式 / 高斯消元 | [P3390【模板】矩阵快速幂](https://www.luogu.com.cn/problem/P3390)、[P3389【模板】高斯消元法](https://www.luogu.com.cn/problem/P3389)、[P7112【模板】行列式求值](https://www.luogu.com.cn/problem/P7112) |
| `math/miller_rabin_pollard.hpp` | 64 位 Miller-Rabin / Pollard-Rho | [P4718【模板】Pollard-Rho](https://www.luogu.com.cn/problem/P4718) |
| `math/modint.hpp` | 静态 / 动态模整数 | [P1226【模板】快速幂](https://www.luogu.com.cn/problem/P1226)、[P3811【模板】乘法逆元](https://www.luogu.com.cn/problem/P3811) |
| `math/sieve.hpp` | 线性筛、phi、mu、因数分解 | [P3383【模板】线性筛素数](https://www.luogu.com.cn/problem/P3383) |

### misc

| 文件 | 内容 | 洛谷练习 |
|---|---|---|
| `misc/binary_search.hpp` | 答案二分、浮点二分、三分 | [P1873 砍树](https://www.luogu.com.cn/problem/P1873)、[P3382【模板】三分法](https://www.luogu.com.cn/problem/P3382) |
| `misc/compress.hpp` | 离散化 | [P1955 程序自动分析](https://www.luogu.com.cn/problem/P1955) |
| `misc/difference.hpp` | 一维 / 二维差分 | [P2367 语文成绩](https://www.luogu.com.cn/problem/P2367)、[P3397 地毯](https://www.luogu.com.cn/problem/P3397) |
| `misc/lis.hpp` | 最长上升子序列 | [B3637 最长上升子序列](https://www.luogu.com.cn/problem/B3637) |
| `misc/offline_dynamic_connectivity.hpp` | 线段树分治 + 回滚 DSU | [P2147 洞穴勘测](https://www.luogu.com.cn/problem/P2147)、[P5787 线段树分治](https://www.luogu.com.cn/problem/P5787) |
| `misc/prefix_sum.hpp` | 一维 / 二维前缀和 | [P8218 求区间和](https://www.luogu.com.cn/problem/P8218)、[P2004 领地选择](https://www.luogu.com.cn/problem/P2004) |
| `misc/segment_tree_dc.hpp` | 时间线段树分治骨架 | [P5787【模板】线段树分治](https://www.luogu.com.cn/problem/P5787) |

### string

| 文件 | 内容 | 洛谷练习 |
|---|---|---|
| `string/hash.hpp` | 双 64 位字符串哈希 | [P3370【模板】字符串哈希](https://www.luogu.com.cn/problem/P3370) |
| `string/kmp.hpp` | KMP、前缀函数 | [P3375【模板】KMP](https://www.luogu.com.cn/problem/P3375) |
| `string/manacher.hpp` | Manacher 回文半径 | [P3805【模板】Manacher](https://www.luogu.com.cn/problem/P3805) |
| `string/z_function.hpp` | Z 函数 | [P5410【模板】扩展 KMP（Z 函数）](https://www.luogu.com.cn/problem/P5410) |
| `string/suffix_array.hpp` | 后缀数组 + LCP | [P3809【模板】后缀排序](https://www.luogu.com.cn/problem/P3809) |
| `string/trie.hpp` | 字典树 | [P8306【模板】字典树](https://www.luogu.com.cn/problem/P8306) |
| `string/aho_corasick.hpp` | AC 自动机 | [P3808【模板】AC 自动机（简单版）](https://www.luogu.com.cn/problem/P3808)、[P3796【模板】AC 自动机（加强版）](https://www.luogu.com.cn/problem/P3796)、[P5357【模板】AC 自动机（二次加强版）](https://www.luogu.com.cn/problem/P5357) |

### graph

| 文件 | 内容 | 洛谷练习 |
|---|---|---|
| `graph/bellman_ford.hpp` | Bellman-Ford、负环、差分约束 | [P3371 单源最短路（弱化版）](https://www.luogu.com.cn/problem/P3371)、[P3385 负环](https://www.luogu.com.cn/problem/P3385)、[P5960 差分约束](https://www.luogu.com.cn/problem/P5960) |
| `graph/bridges.hpp` | 桥、割点 | [P3388【模板】割点](https://www.luogu.com.cn/problem/P3388)、[P1656 炸铁路](https://www.luogu.com.cn/problem/P1656) |
| `graph/centroid_static.hpp` | 静态点分治：`find_centroid` / `centroid_decompose` | [P3806【模板】点分治1](https://www.luogu.com.cn/problem/P3806)、[P4178 Tree](https://www.luogu.com.cn/problem/P4178) |
| `graph/centroid_tree.hpp` | 点分树 `fa/dep/anc` | [P6329【模板】点分树 / 震波](https://www.luogu.com.cn/problem/P6329) |
| `graph/dijkstra.hpp` | Dijkstra 最短路 | [P4779【模板】单源最短路径（标准版）](https://www.luogu.com.cn/problem/P4779) |
| `graph/euler_path.hpp` | 欧拉路径 | [P7771【模板】欧拉路径](https://www.luogu.com.cn/problem/P7771)、[P2731 骑马修栅栏](https://www.luogu.com.cn/problem/P2731) |
| `graph/floyd.hpp` | Floyd 全源最短路 | [B3647【模板】Floyd](https://www.luogu.com.cn/problem/B3647) |
| `graph/hld.hpp` | 树链剖分 | [P3384【模板】重链剖分](https://www.luogu.com.cn/problem/P3384) |
| `graph/kruskal.hpp` | Kruskal 最小生成树 | [P3366【模板】最小生成树](https://www.luogu.com.cn/problem/P3366) |
| `graph/lca.hpp` | 倍增 LCA | [P3379【模板】最近公共祖先](https://www.luogu.com.cn/problem/P3379) |
| `graph/matching.hpp` | 二分图最大匹配 | [P3386【模板】二分图最大匹配](https://www.luogu.com.cn/problem/P3386) |
| `graph/max_flow.hpp` | Dinic 最大流 | [P3376【模板】网络最大流](https://www.luogu.com.cn/problem/P3376) |
| `graph/min_cost_flow.hpp` | 最小费用最大流 | [P3381【模板】最小费用最大流](https://www.luogu.com.cn/problem/P3381) |
| `graph/scc.hpp` | 强连通分量 | [P3387【模板】缩点](https://www.luogu.com.cn/problem/P3387) |
| `graph/topo_sort.hpp` | 拓扑排序 | [B3644【模板】拓扑排序](https://www.luogu.com.cn/problem/B3644) |
| `graph/two_sat.hpp` | 2-SAT | [P4782【模板】2-SAT 问题](https://www.luogu.com.cn/problem/P4782) |
| `graph/weighted_lca.hpp` | 带权 LCA、树上距离 | [P2680 运输计划](https://www.luogu.com.cn/problem/P2680) |

### geometry

| 文件 | 内容 | 洛谷练习 |
|---|---|---|
| `geometry/geometry.hpp` | 点、叉积、凸包、面积、线段交、点在多边形内 | [P2742【模板】二维凸包](https://www.luogu.com.cn/problem/P2742) |

### iter（迭代版参考，不进入 all.hpp）

| 文件 | 内容 | 洛谷练习 |
|---|---|---|
| `iter/segtree.hpp` | 迭代版线段树 | [P1531 I Hate It](https://www.luogu.com.cn/problem/P1531) |
| `iter/scc.hpp` | 迭代版 SCC | [P3387【模板】缩点](https://www.luogu.com.cn/problem/P3387) |
| `iter/two_sat.hpp` | 迭代版 2-SAT | [P4782【模板】2-SAT 问题](https://www.luogu.com.cn/problem/P4782) |

## 说明

- `graph/centroid_static.hpp` 提供质心/回调骨架，路径统计自己写；`graph/centroid_tree.hpp` 只提供点分树和祖先距离，动态数据结构自己写。
- `ds/li_chao.hpp` 只支持整条直线；P4097 需要线段插入。
- `ds/persistent_segtree.hpp` 是值域第 k 小版本；P3919 的持久化数组接口不同。
- `misc/offline_dynamic_connectivity.hpp` 只维护连通性；P5787 的二分图判定需要带奇偶信息的回滚 DSU。
- `base/debug.hpp`、`base/int_utils.hpp` 没有严格模板题，表里用 P1001 做编译/调试练习。
