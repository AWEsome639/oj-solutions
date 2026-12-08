// LOJ #3052 「十二省联考 2019」春节十二响
// 算法：贪心 + 启发式合并（小堆并入大堆）
//
// 记号：子树 u 的「费用向量」V(u) = 把 subtree(u) 划分成互不为祖先-后代的
// 若干段后，每段代价（段内 M 的最大值）排成的降序多重集，取最优的那一个。
//
// 结论 1：u 必须独占一段（它是子树内所有点的祖先），故 V(u) = 合并所有儿子
//         的 V 之后，再插入 M(u) 这一个元素。
// 结论 2：两个儿子（或两个已合并集合）的向量按「最大配最大」逐位取 max 合并
//         最优：若 x>=y、p>=q，则 max(x,p)+max(y,q) <= max(x,q)+max(y,p)，
//         交换即可把错配改成同序配对而不变差（经典交换论证）。
// 结论 3：不同儿子子树的段两两可比地合并（互不为祖先-后代），所以合并只需
//         对多重集做「排序后逐位 max」，与合并的先后次序无关。
// 于是：从 n 到 1 逆序处理（f_i < i 保证儿子下标更大、先处理完），
//       每个点把自己堆并入父亲堆；小堆并入大堆保证复杂度 O(n log^2 n)。
// 答案 = 根节点堆中所有元素之和（long long，最大约 2e5*1e9 = 2e14）。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MAXN = 200005;
static int n, fa[MAXN];
static ll mval[MAXN];
static priority_queue<ll> pq[MAXN];  // 大根堆：某棵已处理子树的段代价
static ll tmp[MAXN];                 // 合并时的暂存

// 快速读入（整数全部非负，空白分隔）
static char ib[1 << 22];
static size_t ip = 0, in = 0;
static inline char gc() {
    if (ip == in) {
        in = fread(ib, 1, sizeof(ib), stdin);
        ip = 0;
        if (in == 0) return 0;
    }
    return ib[ip++];
}
static inline ll rd() {
    char c = gc();
    while (c && (c < '0' || c > '9')) c = gc();
    ll x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

int main() {
    n = (int)rd();
    for (int i = 1; i <= n; ++i) mval[i] = rd();
    for (int i = 2; i <= n; ++i) fa[i] = (int)rd();

    // f_i < i => 儿子下标恒大于父亲，逆序枚举时儿子已全部并入自己
    for (int i = n; i >= 1; --i) {
        pq[i].push(mval[i]);  // u 独占一段
        if (i == 1) continue;
        int p = fa[i];
        // 小堆并入大堆：保证 O(n log^2 n)
        if (pq[p].size() < pq[i].size()) swap(pq[p], pq[i]);
        int cnt = 0;
        // 两边同时弹最大元，逐位取 max（最大配最大）
        while (!pq[i].empty()) {
            ll a = pq[p].top();
            pq[p].pop();
            ll b = pq[i].top();
            pq[i].pop();
            tmp[cnt++] = a > b ? a : b;
        }
        for (int k = 0; k < cnt; ++k) pq[p].push(tmp[k]);
    }

    ll ans = 0;
    while (!pq[1].empty()) {
        ans += pq[1].top();
        pq[1].pop();
    }
    printf("%lld\n", ans);
    return 0;
}
