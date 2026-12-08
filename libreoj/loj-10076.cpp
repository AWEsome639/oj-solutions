// LibreOJ #10076 「一本通 3.2 练习 2」Roadblocks
// 题意：无向图，求 1 -> N 的严格次短路（walk，允许重复经过同一条边）。
// 约束：N <= 5000，R <= 1e5，1 <= 边权 D <= 5000（1 <= R）。
//
// ============================ 自己的推导 ============================
// 两个势函数 + 一条「非紧边」的刻画（不是「最短路上某条边改长」的近似）：
//   d1[v] = 1 到 v 的最短距离            （Dijkstra 从 1 出发）
//   dN[v] = v 到 N 的最短距离 = d(N, v)  （Dijkstra 从 N 出发；无向图所以对称）
//   对每条无向边 e = (a, b, w) 的两个方向 (u -> v)：
//       c(u->v) = d1[u] + w + dN[v]
//   c 就是「1->u 的最短路 + 边 e + v->N 的最短路」拼成的一条 walk 的长度。
//   答案 = min{ c(u->v) : c(u->v) > d1[N] }。
//
// 正确性（两向夹逼，逐条写清）：
//   (a) 可达性方向：任一 c > d1[N] 处，c 本身是一条真实 walk 的长度且严格大于最短路，
//       故 答案 <= min_c。   [拼接三条 walk 仍是 walk，允许重复顶点/边]
//   (b) 下界方向：设 W = v0 v1 ... vm 是所有「长度 > d1[N]」的 walk 里最短的一条，
//       记 pre_i = W 前 i 条边长度和，L = pre_m = len(W)。
//         pre_i >= d1[v_i] 恒成立；又 pre_m = L > d1[v_m] = d1[N]，
//         故存在 i 使 pre_i > d1[v_i]；取最小的这种 i（必有 i >= 1，因 pre_0 = 0 = d1[v_0]）。
//       最小性给出 pre_{i-1} = d1[v_{i-1}]。看第 i 条边 (v_{i-1}, v_i, w)：
//          c_i = d1[v_{i-1}] + w + dN[v_i] = pre_{i-1} + w + dN[v_i]
//              <= pre_{i-1} + w + (L - pre_i) = L
//              （后缀 v_i..N 本身是一条 v_i->N 的 walk，故 dN[v_i] <= L - pre_i）
//          c_i = pre_i + dN[v_i] > d1[v_i] + dN[v_i] >= d1[N]
//              （「1->v_i 最短路」+「v_i->N 最短路」是一条 1->N 的 walk，长度 >= d1[N]）
//       于是 c_i 是一个 > d1[N] 的合法候选且 c_i <= L，即 min_c <= L = 答案。
//   (a)(b) 夹逼 ⇒ 答案 = min_c。
//
//   为什么这不是近似：W 完全可以整体绕开最短路（例如先去 N 再折返再回 N），
//   刻画中 u、v 是任意边的两端，d1 与 dN 也各自走各自的最短路，不要求二者拼成最短路。
//   反例：单边 1--N(5)，答案 15 = d1[N] + 5 + dN[1]，来自弧 N->1；任何「改长某条边」的
//   做法在只有一条边时根本无从改起。
//
// 复杂度：O((N + R) log N) 时间，O(N + R) 空间。
// 其他：不使用 <cmath>/gcd/lcm/clamp/optional；无移位运算（故无 >>32 的 UB 风险）；
//       任何量都不做静默 clamp；不可达时输出 -1（题面保证连通，此分支只为定义行为）。
// ====================================================================

#include <bits/stdc++.h>
using namespace std;

static const long long INF = (long long)4e18;  // 真实距离上界 < 1e8，4e18 仅作「不可达」

int n, m;
vector<int> head_, nxt_, to_;
vector<int> wt_;

void addArc(int u, int v, int w) {
    to_.push_back(v);
    wt_.push_back(w);
    nxt_.push_back(head_[u]);
    head_[u] = (int)to_.size() - 1;
}

// 单源最短路；无向图上从 N 出发即得 dN
void dijkstra(int src, vector<long long> &d) {
    d.assign((size_t)n + 1, INF);
    priority_queue<pair<long long, int>,
                   vector<pair<long long, int> >,
                   greater<pair<long long, int> > > pq;
    d[src] = 0;
    pq.push(make_pair(0LL, src));
    while (!pq.empty()) {
        int u = pq.top().second;
        long long du = pq.top().first;
        pq.pop();
        if (du != d[u]) continue;  // 过期条目
        for (int e = head_[u]; e != -1; e = nxt_[e]) {
            int v = to_[e];
            long long nd = du + (long long)wt_[e];
            if (nd < d[v]) {
                d[v] = nd;
                pq.push(make_pair(nd, v));
            }
        }
    }
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;

    head_.assign((size_t)n + 1, -1);
    nxt_.reserve((size_t)2 * (size_t)m);
    to_.reserve((size_t)2 * (size_t)m);
    wt_.reserve((size_t)2 * (size_t)m);

    for (int i = 0; i < m; ++i) {
        int a, b, d;
        if (scanf("%d %d %d", &a, &b, &d) != 3) break;
        // 题面保证 1 <= A,B <= N；这里仅做越界防护（否则访问 head_[2..n] 之外是 UB），
        // 不是对答案做任何 clamp：合法数据的每条边都会被原样加进图里。
        if (a < 1 || b < 1 || a > n || b > n) continue;
        // 无向边拆两条弧；重边、自环原样保留（自环不会改善最短路，也不会变小答案）
        addArc(a, b, d);
        addArc(b, a, d);
    }

    vector<long long> d1, dN;
    dijkstra(1, d1);
    dijkstra(n, dN);

    if (d1[n] >= INF) {  // 1 到 N 不可达：题面保证连通，此分支只为给出确定行为
        printf("-1\n");
        return 0;
    }

    const long long shortest = d1[n];
    long long best = INF;
    for (int u = 1; u <= n; ++u) {
        if (d1[u] >= INF) continue;          // 从 1 到不了 u，该弧无意义
        for (int e = head_[u]; e != -1; e = nxt_[e]) {
            int v = to_[e];
            if (dN[v] >= INF) continue;      // v 到不了 N
            long long c = d1[u] + (long long)wt_[e] + dN[v];
            if (c > shortest && c < best) best = c;  // 严格大于最短路
        }
    }

    if (best >= INF) {
        // 只有 N == 1 且 1 没有任何邻边时才会到这里（此时「严格次短路」本身无定义）
        printf("-1\n");
        return 0;
    }
    printf("%lld\n", best);
    return 0;
}
