// UOJ #1048 新年的年货 —— 函数式交互题：实现 guess(n,Q)，不含 main。
// 查询语义（由附件 interactor.cpp 取证）：给定重量 w_i 与预算 W，返回一组
// 重量和不超过 W 的最优子集。取 w_i∈{0,1} 时：重量为 0 的物品必被选中，
// 余下预算 W 全部用于在重量为 1 的集合 S 中取价值最大的 W 个 —— 即 S 的 top-W。
// 因为 v 是 1..n 的排列（两两不同），最优集合唯一，故不受交互库 tie-break 影响。
// 每次 query 恰好把当前未知组 S 切成"高值半 / 低值半"，累计 n-1 次即可定序。
#include <vector>
#include <algorithm>
#include <utility>

#include "bag.h"

std::vector<int> guess(int n, int Q) {
    std::vector<int> val(n, 0);
    if (n <= 0) return val;
    // 组：成员下标 + 该组占据的连续值区间 [lo,hi]
    struct Group { std::vector<int> mem; int lo, hi; };
    std::vector<Group> st;
    {
        Group g;
        g.mem.resize(n);
        for (int i = 0; i < n; ++i) g.mem[i] = i;
        g.lo = 1; g.hi = n;
        st.push_back(g);
    }
    std::vector<int> w(n, 0);
    while (!st.empty()) {
        Group g = st.back();
        st.pop_back();
        int sz = (int)g.mem.size();
        if (sz == 1) { val[g.mem[0]] = g.lo; continue; }
        int k = sz / 2;                      // 高值半的大小，1 <= k <= sz-1
        std::vector<char> inS(n, 0);
        for (int i = 0; i < sz; ++i) inS[g.mem[i]] = 1;
        for (int i = 0; i < n; ++i) w[i] = inS[i] ? 1 : 0;
        std::vector<int> c = query(w, k);    // 1 <= k <= n <= n*n，合法
        Group hi, lo;
        hi.lo = g.hi - k + 1; hi.hi = g.hi;
        lo.lo = g.lo;         lo.hi = g.hi - k;
        for (int i = 0; i < sz; ++i) {
            int idx = g.mem[i];
            if (c[idx]) hi.mem.push_back(idx);
            else        lo.mem.push_back(idx);
        }
        if (!lo.mem.empty()) st.push_back(lo);
        if (!hi.mem.empty()) st.push_back(hi);
    }
    return val;
}
