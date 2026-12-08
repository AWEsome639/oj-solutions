// UOJ #389 【UNR #3】白鸽      标准 IO：main 只读 stdin，最终输出一个整数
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
// ============================ 模型（与 uoj-389c.md 一致） ============================
// 记 phi(p)=atan2(y,x) ∈ [0,2π)。一条有向线段 u->v 对原点张成的带符号小角
//   t(u->v) ∈ (-π,π)，满足 phi(v)-phi(u) = t(u->v) + 2π·m(u->v)，m∈{-1,0,1}。
// 闭合欧拉回路上 Σ(phi(head)-phi(tail)) 精确望远镜为 0，所以总转过的角
//   T = Σt = -2π·Σm，而 T 是 2π 的整数倍 ⇒ 顺时针绕原点圈数 = Σm，
// 只由每条边被走的方向决定，与走法顺序无关。
//
// m(u->v) 的整数判定（题面保证「任意两点所确定的直线不过原点」⇒ 叉积 c≠0）：
//   above(p) = (y>0 || (y==0 && x>0))        // 半开：正 x 轴归上半平面，保证跨越只计一次
//   m(u->v) = +1  若 above(u) && !above(v) && c<0    // 自上而下穿过正 x 半轴 = 顺时针
//           = -1  若 !above(u) && above(v) && c>0
//           =  0  其余
// 几何含义：只有跨过「负 x 轴（atan2 的割线）」的边 m=0，跨正 x 半轴的边 m=±1。
//
// 合法走法 ⟺ 平衡定向（每点入度=出度）：
//   * 连通 + 全偶度 ⇒ 沿任一欧拉回路定向即得平衡定向 —— 所以「平衡定向」总是存在，
//     -1 只可能来自「奇度」或「边不全在含 1 的连通块」。
//   * 反之平衡定向 + 连通 + 偶度 ⇒ 从 1 出发的欧拉回路存在。
// 以「偏好方向（m=+1）」为基定向，b_v = out_v - in_v；翻转边集 S 需要满足
//   out_S(v) - in_S(v) = b_v/2，
// 即单位容量最小费用流：S→v(b_v/2)、v→T(-b_v/2)、每条边 base 方向容量 1，代价 = 翻转代价
// （原 m=+1 边翻转代价 1，答案 -2；m=0 边代价 0）。答案 = k - 2·mincost，k=#(m≠0)。
//
// ============================ 本版相对上一版的改动 ============================
// 上一版：Dinic 跑完 0 费用后，用 SPFA 逐单位增广补齐，A4 满规模 2.17s。
// 本版：primal-dual（势能 Dijkstra）+ **按费用层阻塞流**（在 reduced cost==0 的容许弧上跑
// Dinic 一次推完整层），复杂度从 O(F·E) 降到 O(相位数 · (E log V + E))。
// 关键正确性：初始势能为 0 合法（所有正向弧 cost≥0，反向弧容量 0 不参与）；
// 每次 Dijkstra 后 pot += dist，容许弧（reduced cost 0）上的路径真实费用恒为 pot[T]-pot[S]，
// 故按层累加 cost 与逐单位增广的结果逐位相同。已与 SPFA 版在 400 组随机图上 0 失配。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
typedef long long ll;

static const int MAXN = 20005;      // n ≤ 2e4
static const int MAXE = 40005;      // m ≤ 2e4
static int n, m;
static ll X[MAXN], Y[MAXN];
static int eu[MAXE], ev[MAXE];
static int deg[MAXN];

// 半开上半平面：正 x 轴算「上」，使跨越正 x 半轴恰好被计数一次
static inline bool above_p(int i) { return Y[i] > 0 || (Y[i] == 0 && X[i] > 0); }

// 定向 u->v 对 Σm 的贡献；|c| ≤ 2e18 < 9.2e18 不溢出 int64
static inline int contrib(int u, int v) {
    ll c = X[u] * Y[v] - Y[u] * X[v];
    bool au = above_p(u), av = above_p(v);
    if (au && !av && c < 0) return 1;
    if (!au && av && c > 0) return -1;
    return 0;
}

// ------------------------- 费用网络（0/1 费用 + 反向弧） -------------------------
struct Arc { int to, cap, cost, rev; };
static vector<Arc> g[MAXN + 4];
static inline void addArc(int u, int v, int cap, int cost) {
    Arc a; a.to = v; a.cap = cap; a.cost = cost;  a.rev = (int)g[v].size();
    Arc b; b.to = u; b.cap = 0;   b.cost = -cost; b.rev = (int)g[u].size();
    g[u].push_back(a); g[v].push_back(b);
}

static const int INF = 0x3f3f3f3f;
static int S, T;
static int pot[MAXN + 4], dist_[MAXN + 4], done_[MAXN + 4];
static int lvl[MAXN + 4], itpos[MAXN + 4];

// 势能 Dijkstra：reduced cost = cost + pot[u] - pot[v] >= 0
static void dijkstra() {
    for (int i = 0; i <= n + 2; i++) { dist_[i] = INF; done_[i] = 0; }
    typedef pair<int, int> P;
    priority_queue<P, vector<P>, greater<P> > pq;
    dist_[S] = 0; pq.push(P(0, S));
    while (!pq.empty()) {
        P tp = pq.top(); pq.pop();
        int u = tp.second;
        if (done_[u]) continue;
        done_[u] = 1;
        for (int i = 0; i < (int)g[u].size(); i++) {
            Arc &e = g[u][i];
            if (e.cap <= 0) continue;
            int rc = e.cost + pot[u] - pot[e.to];
            if (rc < 0) rc = 0;                     // 势能有效时恒 >= 0，这里只是防御
            int nd = dist_[u] + rc;
            if (nd < dist_[e.to]) { dist_[e.to] = nd; pq.push(P(nd, e.to)); }
        }
    }
}

// 只走 reduced cost == 0 且有容量的弧，BFS 分层
static bool bfsAdmissible() {
    for (int i = 0; i <= n + 2; i++) lvl[i] = -1;
    static int q[MAXN + 8];
    int h = 0, t = 0;
    q[t++] = S; lvl[S] = 0;
    while (h < t) {
        int u = q[h++];
        for (int i = 0; i < (int)g[u].size(); i++) {
            Arc &e = g[u][i];
            if (e.cap <= 0) continue;
            if (e.cost + pot[u] - pot[e.to] != 0) continue;
            if (lvl[e.to] < 0) { lvl[e.to] = lvl[u] + 1; q[t++] = e.to; }
        }
    }
    return lvl[T] >= 0;
}

static int dfsAdmissible(int u, int f) {
    if (u == T) return f;
    for (int &i = itpos[u]; i < (int)g[u].size(); i++) {
        Arc &e = g[u][i];
        if (e.cap <= 0) continue;
        if (e.cost + pot[u] - pot[e.to] != 0) continue;
        if (lvl[e.to] != lvl[u] + 1) continue;
        int d = dfsAdmissible(e.to, min(f, e.cap));
        if (d > 0) { e.cap -= d; g[e.to][e.rev].cap += d; return d; }
    }
    return 0;
}

static int par_[MAXN];
static int find_(int x) { while (par_[x] != x) { par_[x] = par_[par_[x]]; x = par_[x]; } return x; }

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    if (n <= 0 || m < 0) return 0;
    for (int i = 1; i <= n; i++) if (scanf("%lld %lld", &X[i], &Y[i]) != 2) return 0;
    for (int i = 1; i <= m; i++) {
        if (scanf("%d %d", &eu[i], &ev[i]) != 2) return 0;
        deg[eu[i]]++; deg[ev[i]]++;
    }
    if (m == 0) { puts("0"); return 0; }                 // 无边：0 圈（也是唯一自洽答案）

    // ① 奇度 ⇒ 不存在欧拉回路
    for (int i = 1; i <= n; i++) if (deg[i] & 1) { puts("-1"); return 0; }

    // ② 所有边必须与 1 同连通块
    for (int i = 1; i <= n; i++) par_[i] = i;
    for (int i = 1; i <= m; i++) {
        int a = find_(eu[i]), b = find_(ev[i]);
        if (a != b) par_[a] = b;
    }
    int root = find_(1);
    for (int i = 1; i <= m; i++) if (find_(eu[i]) != root) { puts("-1"); return 0; }

    // ③ 基定向 = 每条边取向 m=+1 的方向（否则任意），b = out-in
    static int b[MAXN];
    static int baseFrom[MAXE], flipCost[MAXE];
    for (int i = 1; i <= n; i++) b[i] = 0;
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
        if (b[i] & 1) { puts("-1"); return 0; }          // 偶度下不会发生，保留为防御
        if (b[i] > 0) F += b[i] / 2;
    }

    // ④ 单位容量最小费用流
    S = n + 1; T = n + 2;
    for (int i = 1; i <= n; i++) {
        if (b[i] > 0)      addArc(S, i, b[i] / 2, 0);
        else if (b[i] < 0) addArc(i, T, -b[i] / 2, 0);
    }
    for (int i = 1; i <= m; i++) {
        int u = baseFrom[i], v = eu[i] + ev[i] - u;
        addArc(u, v, 1, flipCost[i]);
    }

    int flow = 0; ll cost = 0;
    for (int i = 0; i <= n + 2; i++) pot[i] = 0;         // 初始势能 0 合法
    while (flow < F) {
        dijkstra();
        if (dist_[T] == INF) break;
        for (int i = 0; i <= n + 2; i++) if (dist_[i] < INF) pot[i] += dist_[i];
        int unitCost = pot[T] - pot[S];                  // 本层每单位流量的真实费用
        while (bfsAdmissible()) {                        // 费用层阻塞流：一次推完整层
            for (int i = 0; i <= n + 2; i++) itpos[i] = 0;
            int f;
            while ((f = dfsAdmissible(S, F - flow)) > 0) { flow += f; cost += (ll)f * unitCost; }
        }
    }
    if (flow < F) { puts("-1"); return 0; }              // 理论上不会发生（见模型注记）

    printf("%lld\n", (ll)k - 2 * cost);
    return 0;
}
