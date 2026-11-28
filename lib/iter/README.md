# iter

迭代版参考 / 百科。默认模板和顶层别名都使用主库的递归版；
只有确实需要迭代实现时，才手动 include 这里的文件。

| 迭代版 | 对应主库递归版 |
|---|---|
| `iter/segtree.hpp` | `ds/segtree.hpp` |
| `iter/scc.hpp` | `graph/scc.hpp` |
| `iter/two_sat.hpp` | `graph/two_sat.hpp` |

顶层的 `lib/segtree.hpp`、`lib/scc.hpp`、`lib/two_sat.hpp` 以及
`lib/ds.hpp`、`lib/graph.hpp`、`lib/all.hpp` 默认都使用主库递归版。

不要同时 include 同一算法的递归版和迭代版，`vc::segtree`、`vc::scc`、
`vc::two_sat` 会重定义。
