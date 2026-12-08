// LOJ #3384 「COCI 2020.11」Sjekira
//
// 题意：给一棵 n 个点的树，点 i 有权 t_i。每次砍掉一条边，代价为砍断后
// 两侧连通块各自最大权之和。求把整棵树切成 n 个单点的最小总代价。
// 答案无取模（精确整数），n <= 1e5，t_i <= 1e9。
//
// 做法：把点按硬度从小到大「激活」，并查集维护已激活点之间的连通块。
// 激活点 v 时，若它已激活的邻居落在 k_v 个不同连通块里，则
//     ans = sum_v ( k_v * t_v ) + ( sum_v t_v - t_root ),
// 其中 root 是最后一个被激活的点（即全体最大值之一）。
//
// 理由：把砍边顺序倒过来看就是「不断加边合并连通块」，合并 A,B 的代价是
// max(A)+max(B) = max(A∪B) + min(maxA, maxB)。块内最大值越小的越该先合并，
// 于是最优结构就是递归的：区域最大点 r 的每个子区域各自先合并成一块，
// 再一个个挂到 r 上，每次挂接代价恰为 t_r + 该子区域最大值。展开后每个点
// v 作为「区域最大值」出现一次，贡献 k_v 次 t_v；而每个子区域的最大值又由
// 它自己的区域最大值贡献一次，于是除根以外每个点恰被算一次 -> sum t - t_root。
// （同一硬度并列时按编号破平，结论不变；这两种取法都对应合法的合并顺序。）
//
// 数值：sum k_v <= n-1，故答案 <= (n-1)*1e9 + n*1e9 ~ 2e14，必须 64 位。

#include <algorithm>
#include <cstdio>

static const int MAXN = 100000 + 5;

static int n;
static long long hard_[MAXN];
static int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], ecnt;
static int par[MAXN];
static int mark[MAXN];
static int ord[MAXN];
static bool on[MAXN];

static inline void addEdge(int u, int v) {
    to[ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt++;
}

static int findRoot(int x) {
    while (par[x] != x) {
        par[x] = par[par[x]];
        x = par[x];
    }
    return x;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    long long sum = 0;
    for (int i = 1; i <= n; ++i) {
        if (scanf("%lld", &hard_[i]) != 1) return 0;
        sum += hard_[i];
    }
    for (int i = 1; i <= n; ++i) {
        head[i] = -1;
        par[i] = i;
        ord[i] = i;
        on[i] = false;
        mark[i] = 0;
    }
    ecnt = 0;
    for (int i = 1; i < n; ++i) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        addEdge(u, v);
        addEdge(v, u);
    }
    std::sort(ord + 1, ord + n + 1, [](int a, int b) {
        if (hard_[a] != hard_[b]) return hard_[a] < hard_[b];
        return a < b;
    });

    long long ans = 0;
    for (int i = 1; i <= n; ++i) {
        int v = ord[i];
        on[v] = true;
        int k = 0;
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            if (!on[u]) continue;
            int r = findRoot(u);
            if (mark[r] != v) {  // 用 v 当去重标记，避免同一块重复计数
                mark[r] = v;
                ++k;
            }
        }
        ans += (long long)k * hard_[v];
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            if (!on[u]) continue;
            int ru = findRoot(u), rv = findRoot(v);
            if (ru != rv) par[ru] = rv;
        }
    }
    ans += sum - hard_[ord[n]];  // 除根以外每个点再算一次自己的硬度
    printf("%lld\n", ans);
    return 0;
}
