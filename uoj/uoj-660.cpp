// UOJ #660 【IOI2021】candies
// 函数式题：引用 candies.h，只实现 distribute_candies，不写 main。
//
// 单盒模型：记覆盖该盒的操作为 v[1..m]（按天序），盒中糖果数为
//   p_k = clamp(0, c, p_{k-1} + v[k]), p_0 = 0.
// 该复合映射可写成 x -> clamp(x + S, L, R)（S 为总增量，L/R 为下/上截断值），
// L/R 满足窗口递推：从右往左扫后缀和 T_k = v[k]+...+v[m]，
//   [L,R] <- [L,R] ∩ [T_k, T_k + c]；交为空时窗口坍缩为一点，答案即该点
//   （T_k > R 塌到 R；T_k + c < L 塌到 L），之后不再变化。
// 若扫完（相当于最左侧补一个 v=0 的虚操作）窗口非空，答案 = clamp(S, L, R)。
// 于是每个盒子只要在「时间线段树」上从右往左贪心：节点存 (子树活跃 v 之和,
// 活跃天后缀和 min/max)，整段可整块吞下就 O(1) 吞，否则往右儿子下降找坍缩点。
// 盒子从左往右扫，用加/删天的线段树维护活跃操作，总复杂度 O((n+q) log q)。

#include "candies.h"

#include <algorithm>
#include <vector>

namespace {

typedef long long ll;
const ll INF = (ll)1 << 60;

struct Tree {
    int size;
    ll cap;  // 当前盒子的容量
    std::vector<ll> sum, mn, mx;  // mn/mx: 活跃天「到本节点右端点」的后缀和最小/最大值

    void init(int q) {
        size = 1;
        while (size < q) size <<= 1;
        sum.assign(2 * size, 0);
        mn.assign(2 * size, INF);
        mx.assign(2 * size, -INF);
        cap = 0;
    }

    void pull(int x) {
        int l = x << 1, r = l | 1;
        sum[x] = sum[l] + sum[r];
        mn[x] = std::min(mn[r], mn[l] + sum[r]);
        mx[x] = std::max(mx[r], mx[l] + sum[r]);
    }

    void setLeaf(int pos, ll v, bool active) {
        int p = pos + size;
        if (active) {
            sum[p] = v;
            mn[p] = mx[p] = v;
        } else {
            sum[p] = 0;
            mn[p] = INF;
            mx[p] = -INF;
        }
        for (p >>= 1; p; p >>= 1) pull(p);
    }

    // 从右往左处理 [nl,nr]；A = 严格位于 nr 右侧的活跃 v 之和。
    // 返回 true 表示窗口在本段内坍缩，ans 已定。
    bool proc(int x, int nl, int nr, ll A, ll &low, ll &high, ll &ans) {
        if (mx[x] == -INF) return false;  // 本段无活跃天
        // 整段可整块吞下 <=> 段内各区间的公共交非空（mx-mn<=cap）且与窗口相交
        if (mx[x] - mn[x] <= cap && A + mx[x] <= high && A + mn[x] + cap >= low) {
            low = std::max(low, A + mx[x]);
            high = std::min(high, A + mn[x] + cap);
            return false;
        }
        if (nl == nr) {
            ll T = A + sum[x];
            ans = (T > high) ? high : low;
            return true;
        }
        int mid = (nl + nr) >> 1;
        if (proc(x << 1 | 1, mid + 1, nr, A, low, high, ans)) return true;
        return proc(x << 1, nl, mid, A + sum[x << 1 | 1], low, high, ans);
    }

    ll query(ll c) {
        cap = c;
        ll low = 0, high = c, ans = 0;
        if (!proc(1, 0, size - 1, 0, low, high, ans))
            return std::min(high, std::max(low, sum[1]));
        return ans;
    }
};

}  // namespace

std::vector<int> distribute_candies(std::vector<int> c, std::vector<int> l,
                                    std::vector<int> r, std::vector<int> v) {
    int n = (int)c.size();
    int q = (int)v.size();
    std::vector<int> s(n, 0);
    if (q == 0) return s;

    // 按天挂桶：开始位置 l[j]、结束位置 r[j]
    std::vector<int> headS(n, -1), headE(n, -1), nxtS(q), nxtE(q);
    for (int j = 0; j < q; ++j) {
        nxtS[j] = headS[l[j]];
        headS[l[j]] = j;
        nxtE[j] = headE[r[j]];
        headE[r[j]] = j;
    }

    Tree tree;
    tree.init(q);
    for (int i = 0; i < n; ++i) {
        if (i > 0)
            for (int j = headE[i - 1]; j != -1; j = nxtE[j]) tree.setLeaf(j, 0, false);
        for (int j = headS[i]; j != -1; j = nxtS[j]) tree.setLeaf(j, (ll)v[j], true);
        s[i] = (int)tree.query((ll)c[i]);
    }
    return s;
}
