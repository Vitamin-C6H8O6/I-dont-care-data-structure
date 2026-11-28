#pragma once
#include <bits/stdc++.h>

namespace vc {

// 图：邻接矩阵，0-indexed；无向图对称。
// 接收：d[u][v] = 边权，不可达传 inf。
// 返回：原地修改为最短路。
// 条件：允许负边，不允许负环；自定义 INF 需传入 inf。
template <class T>
void floyd(std::vector<std::vector<T>>& d,
           T inf = std::numeric_limits<T>::max() / 4) {
    int n = (int)d.size();
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            if (d[i][k] == inf) continue;
            for (int j = 0; j < n; ++j) {
                if (d[k][j] == inf) continue;
                T nd = d[i][k] + d[k][j];
                if (nd < d[i][j]) d[i][j] = nd;
            }
        }
    }
}

} // namespace vc
