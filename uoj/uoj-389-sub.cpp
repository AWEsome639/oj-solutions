// UOJ #389 【UNR #3】白鸽   标准 IO，main 只读 stdin
#include <functional>
#include <string>
#include <map>
#include <set>
#include <deque>
#include <numeric>
#include <cstdint>
#include <tuple>
#include <array>
#include <climits>
#include <cmath>
#include <utility>
#include <iostream>
#include <limits>
//
// 模型（详见 uoj-389.md）：
//  1. 一条欧拉回路的总转向角 T = sum over 有向遍历 of t，其中 t 是「以原点看」这段有向线段的
//     带符号小角 (∈(-pi,pi))。由于闭合，sum(phi_head - phi_tail) 精确为 0，
//     故 T = -2*pi * sum(m)，答案 = 顺时针圈数 = sum(m) ∈ Z。
//  2. 每条边定向后贡献 m(u->v) ∈ {-1,0,+1}，只需整数叉积/半平面判定，与走法顺序无关：
//     上/下半平面用半开约定 above(p) = (y>0 || (y==0 && x>0))（把正 x 射线计入上半平面，
//     保证恰好计一次穿越；题目保证任意两点连线不过原点 => 叉积 != 0）。
//     m(u->v) = +1 若 above(u) && !above(v) && cross(u,v)<0
//             = -1 若 !above(u) && above(v) && cross(u,v)>0
//             =  0 否则
//  3. 合法走法 <-> 平衡定向（入度=出度）；连通 + 偶度 => 一定存在欧拉回路。
//     「平衡定向」= 基定向 + 一组翻转边，翻转边集合满足流守恒 =>
//     以「偏好方向（m=+1）」为基，求 源(a=+1) -> 汇 的单位容量最小费用流：
//     翻转一条 m=+1 边代价 1（答案 -2），翻转 m=0 边代价 0。
//     ans = k - 2*mincost，k = 有向贡献非零的边数。
//  4. 费用只有 0/1：先用 Dinic 把 0 费用流跑满（批量），再用 SPFA 逐单位补齐。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
typedef long long ll;

static const int MAXN = 20005;
static const int MAXE = 40005;      // 边数上限 2e4
static int n, m;
static ll X[MAXN], Y[MAXN];
static int eu[MAXE], ev[MAXE];
static int deg[MAXN];

static inline bool above_p(int i) { return Y[i] > 0 || (Y[i] == 0 && X[i] > 0); }

// 定向 u->v 的贡献
static inline int contrib(int u, int v) {
    ll c = X[u] * Y[v] - Y[u] * X[v];      // |c| <= 2e18 < 9.2e18
    bool au = above_p(u), av = above_p(v);
    if (au && !av && c < 0) return 1;
    if (!au && av && c > 0) return -1;
    return 0;
}

// ------------------- 图（含反向弧），费用 0/1 -------------------
struct Arc { int to, cap, cost, rev; };
static vector<Arc> g[MAXN + 4];
static inline void addArc(int u, int v, int cap, int cost) {
    Arc a; a.to = v; a.cap = cap; a.cost = cost; a.rev = (int)g[v].size();
    Arc b; b.to = u; b.cap = 0;   b.cost = -cost; b.rev = (int)g[u].size();
    g[u].push_back(a); g[v].push_back(b);
}

// ------------------- Dinic，只走 cost==0 的弧 -------------------
static int level[MAXN + 4], itpos[MAXN + 4];
static bool bfs0(int S, int T) {
    for (int i = 0; i <= n + 2; i++) level[i] = -1;
    static int q[MAXN + 8];
    int h = 0, t = 0; q[t++] = S; level[S] = 0;
    while (h < t) {
        int u = q[h++];
        for (int i = 0; i < (int)g[u].size(); i++) {
            Arc &e = g[u][i];
            if (e.cap <= 0 || e.cost != 0) continue;
            if (level[e.to] < 0) { level[e.to] = level[u] + 1; q[t++] = e.to; }
        }
    }
    return level[T] >= 0;
}
static int dfs0(int u, int T, int f) {
    if (u == T) return f;
    for (int &i = itpos[u]; i < (int)g[u].size(); i++) {
        Arc &e = g[u][i];
        if (e.cap <= 0 || e.cost != 0 || level[e.to] != level[u] + 1) continue;
        int d = dfs0(e.to, T, min(f, e.cap));
        if (d > 0) { e.cap -= d; g[e.to][e.rev].cap += d; return d; }
    }
    return 0;
}
static ll dinic0(int S, int T, int want) {
    int flow = 0;
    while (flow < want && bfs0(S, T)) {
        for (int i = 0; i <= n + 2; i++) itpos[i] = 0;
        int f;
        while ((f = dfs0(S, T, want - flow)) > 0) flow += f;
    }
    return flow;
}

// ------------------- SPFA 最小费用流（逐单位增广） -------------------
static int dist_[MAXN + 4], pv[MAXN + 4], pe[MAXN + 4];
static bool inq[MAXN + 4];
static int cq[MAXN + 8];
static pair<int, ll> spfa_flow(int S, int T, int want, int N) {
    int flow = 0; ll cost = 0;
    const int INF = 0x3f3f3f3f;
    const int QN = N + 4;
    while (flow < want) {
        for (int i = 0; i < N; i++) { dist_[i] = INF; inq[i] = false; }
        int qh = 0, qt = 0;
        dist_[S] = 0; cq[qt] = S; qt = (qt + 1) % QN; inq[S] = true;
        while (qh != qt) {
            int u = cq[qh]; qh = (qh + 1) % QN; inq[u] = false;
            int du = dist_[u];
            for (int i = 0; i < (int)g[u].size(); i++) {
                Arc &e = g[u][i];
                if (e.cap <= 0) continue;
                int nd = du + e.cost;
                if (nd < dist_[e.to]) {
                    dist_[e.to] = nd;
                    pv[e.to] = u; pe[e.to] = i;
                    if (!inq[e.to]) { inq[e.to] = true; cq[qt] = e.to; qt = (qt + 1) % QN; }
                }
            }
        }
        if (dist_[T] == INF) break;
        int addf = want - flow;
        for (int v = T; v != S; v = pv[v]) addf = min(addf, g[pv[v]][pe[v]].cap);
        for (int v = T; v != S; v = pv[v]) {
            Arc &e = g[pv[v]][pe[v]];
            e.cap -= addf; g[v][e.rev].cap += addf;
        }
        flow += addf; cost += (ll)addf * dist_[T];
    }
    return make_pair(flow, cost);
}

static int par_[MAXN];
static int find_(int x) { while (par_[x] != x) { par_[x] = par_[par_[x]]; x = par_[x]; } return x; }

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; i++) if (scanf("%lld %lld", &X[i], &Y[i]) != 2) return 0;
    for (int i = 1; i <= m; i++) {
        if (scanf("%d %d", &eu[i], &ev[i]) != 2) return 0;
        deg[eu[i]]++; deg[ev[i]]++;
    }
    if (m == 0) { puts("0"); return 0; }
    for (int i = 1; i <= n; i++) if (deg[i] & 1) { puts("-1"); return 0; }
    for (int i = 1; i <= n; i++) par_[i] = i;
    for (int i = 1; i <= m; i++) {
        int a = find_(eu[i]), b = find_(ev[i]);
        if (a != b) par_[a] = b;
    }
    int root = find_(1);
    for (int i = 1; i <= m; i++) if (find_(eu[i]) != root) { puts("-1"); return 0; }
    if (deg[1] == 0) { puts("-1"); return 0; }

    static int b[MAXN];
    static int baseFrom[MAXE];
    static int flipCost[MAXE];
    for (int i = 0; i <= n; i++) b[i] = 0;
    int k = 0;
    for (int i = 1; i <= m; i++) {
        int u = eu[i], v = ev[i];
        int c1 = contrib(u, v), a, d, cost;
        if (c1 == 1)       { a = u; d = v; cost = 1; k++; }
        else if (c1 == -1) { a = v; d = u; cost = 1; k++; }
        else               { a = u; d = v; cost = 0; }
        baseFrom[i] = a; flipCost[i] = cost;
        b[a]++; b[d]--;
    }
    int F = 0;
    for (int i = 1; i <= n; i++) {
        if (b[i] & 1) { puts("-1"); return 0; }
        if (b[i] > 0) F += b[i] / 2;
    }
    int S = n + 1, T = n + 2;
    for (int i = 1; i <= n; i++) {
        if (b[i] > 0) addArc(S, i, b[i] / 2, 0);
        else if (b[i] < 0) addArc(i, T, -b[i] / 2, 0);
    }
    for (int i = 1; i <= m; i++) {
        int u = baseFrom[i], v = eu[i] + ev[i] - u;
        addArc(u, v, 1, flipCost[i]);
    }
    ll f0 = dinic0(S, T, F);                       // 0 费用批量
    pair<int, ll> res = spfa_flow(S, T, F - (int)f0, n + 3);
    if ((int)f0 + res.first < F) { puts("-1"); return 0; }
    ll ans = (ll)k - 2 * res.second;
    printf("%lld\n", ans);
    return 0;
}
