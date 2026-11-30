#pragma once
#include <bits/stdc++.h>

namespace vc {

// 时间线段树分治：任务在 [l, r) 内生效，DFS 到每个时刻。
// 用法：
//   segment_tree_dc<Edge> dc(T);
//   dc.add(l, r, e);
//   dc.for_each(apply, undo, answer);
// 约定：
//   - 时间 0-indexed，范围 [0, T)，T >= 1。
//   - apply(task) 与 undo() 一一对应，undo 按逆序调用。
//   - answer(t) 按 t = 0..T-1 递增调用；t 是叶子下标。
//   - 同一时刻按“祖先→后代、同节点 add 顺序”应用；
//     不保证与全局 add 顺序一致，任务操作应可交换。
//   - answer 不得留下需要回滚的状态。
// 复杂度：add O(log T)；for_each O(T + m log T) 次 apply/undo。
// 空间：O(T + m log T)。
template <class Task>
struct segment_tree_dc {
    int T; // 时刻数
    std::vector<std::vector<Task>> seg; // 时间线段树节点上的任务

    explicit segment_tree_dc(int T_) : T(T_), seg(4 * T_ + 4) {
        assert(T >= 1);
    }

    // 任务在 [l, r) 内生效；空区间忽略。
    void add(int l, int r, const Task& task) {
        assert(0 <= l && l <= r && r <= T);
        if (l == r) return;
        add(1, 0, T, l, r, task);
    }

    // 遍历所有时刻；answer(t) 在时刻 t 的状态下调用。
    template <class Apply, class Undo, class Answer>
    void for_each(Apply apply, Undo undo, Answer answer) const {
        dfs(1, 0, T, apply, undo, answer);
    }

private:
    void add(int p, int l, int r, int ql, int qr, const Task& task) {
        if (qr <= l || r <= ql) return;
        if (ql <= l && r <= qr) {
            seg[p].push_back(task);
            return;
        }
        int m = (l + r) >> 1;
        add(p << 1, l, m, ql, qr, task);
        add(p << 1 | 1, m, r, ql, qr, task);
    }

    template <class Apply, class Undo, class Answer>
    void dfs(int p, int l, int r, Apply& apply, Undo& undo, Answer& answer) const {
        int cnt = 0;
        for (const Task& task : seg[p]) {
            apply(task);
            ++cnt;
        }

        if (r - l == 1) {
            answer(l);
        } else {
            int m = (l + r) >> 1;
            dfs(p << 1, l, m, apply, undo, answer);
            dfs(p << 1 | 1, m, r, apply, undo, answer);
        }

        while (cnt--) undo();
    }
};

} // namespace vc
