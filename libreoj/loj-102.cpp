// ============================================================================
// LOJ #102  最小费用流
//   displayId = 102，API id = 102（本地索引 loj_problems_index.json 中
//   d['102']['id'] == 102，同号；已用 getProblem 返回的 title「最小费用流」核对）
//   题面：n 点 m 条有向边，边有容量 c、单位费用 w（w>=0）；源点 1、汇点 n。
//         求 (最大流, 该最大流下的最小费用)。n<=400, m<=15000；保证输入、
//         中间结果与答案都在 32 位有符号整数范围内。4 s / 256 MiB，checker=lines。
//
// 子任务：judgeInfo.subtasks == null —— 本题无子任务；数据覆盖表见 loj102_selfcheck.md。
// ============================================================================
//
// 一、算法
//   SSP（连续最短路）求最小费用最大流：
//   残量网络 R(f) 中，原边 (u,v,c,w) 给正向 (v,cap=c,cost=w) 与反向 (u,cap=0,cost=-w)。
//   每轮用 Dijkstra + 势函数 h 求 1->n 的费用最短路 d，沿该路把瓶颈 delta 送满；
//   然后 h[v] += d[v]（只对可达点）。当 n 不可达时当前流即最大流，其费用最小。
//
//   势函数必要求：残量边 reduced cost c'(u,v) = c(u,v) + h[u] - h[v] >= 0。
//   初始 h ≡ 0 合法，因为题面保证 w>=0，而初始残量里反向边容量都是 0（不可用）。
//
// 二、正确性（自己的推导，不抄题解）
//   (1) 势函数下的最短路等价：对任一路径 P，cost(P) = cost'(P) + h[t] - h[s]，
//       后两项是与 P 无关的常数，所以"按 c' 最短"⇔"按 c 最短"。故 Dijkstra 在
//       非负的 c' 上跑出来的 d 对应真实费用最短路。
//   (2) 势函数更新后仍合法：对残量边 (u,v)，Dijkstra 给出 d[v] <= d[u] + c'(u,v)，
//       于是 c'(u,v) + d[u] - d[v] >= 0，即新势 h'[v]=h[v]+d[v] 下 reduced cost 非负。
//       特别地，本轮被增广的路径上的正向边满足 c'(u,v)+d[u]-d[v]=0，其反向边在
//       新势下 c'_{-c}(v,u) = -c + h'[v] - h'[u] = 0，仍非负。
//   (3) 增广不破坏可行性：沿 R(f) 的 s-t 路推 delta <= 路径上各边残量，则正向边
//       f+=delta、反向边 f-=delta，容量区间 [0,c] 保持；中间点进出成对，守恒保持；
//       只有源/汇的值 ±delta。故仍是可行流。
//   (4) 关键引理：设 f 是值为 |f| 的最小费用流，P 是 R(f) 中 s->n 的最短路（费用 d），
//       则 f' = f + delta*P 是值 |f|+delta 的最小费用流。
//       证明：任取值为 |f|+delta 的流 f*，则 g = f* - f 是 R(f) 中值 delta 的可行流。
//       把 g 分解成 delta 条 s-n 路与若干环。因为 f 在同值下最优，R(f) 中必无负环
//       （若有负环 C，沿 C 推 1 单位：可行、值不变、费用严格下降，矛盾），所以各环
//       费用 >= 0；又每条 s-n 路费用 >= d。故 cost(f*) - cost(f) >= delta*d。
//       而 cost(f') = cost(f) + delta*d，于是 cost(f') <= cost(f*)。f' 对所有 f* 最小。∎
//   (5) 归纳：一开始 f=零流，R(f) 只有原图正向边（w>=0），无负环，f 是值 0 的最小
//       费用流。每轮用 (4) 保持该性质；找不到 s-n 路时，由最大流最小割定理当前值就是
//       最大流，性质"同值下费用最小"正是题目要的第二问。输出即答案。∎
//   注：即使出现题面禁止的 w<0（SPFA/Bellman-Ford 才能处理初始负边），只要初始残量
//   无负环，上述归纳仍成立；本实现按题面假设 w>=0 使用 Dijkstra。
//
// 三、终止性与复杂度
//   每轮 delta 为整数且 >=1（容量是整数），流值严格上升，且流值 <= 2^31-1（题面对
//   中间结果的保证），所以必然终止。单轮 Dijkstra O(m log n)，总 O(K*m log n)，
//   K 为增广轮数（每次至少打空一条边的残量）。n=400/m=15000 时单轮约 1.5e5 次操作，
//   4 s 余量很大。空间 O(n+m)。
//
// 四、溢出 / 不静默 clamp / 无 UB 位移
//   样例里容量直接是 2147483647，路径瓶颈、流量求和一律 long long。
//   dist/h 上界约 400*2^31 ≈ 8.6e11，用 long long 足够；且只在 d[u] != INF 时做
//   d[u] + w（否则 INF+w 溢出，属 UB）。
//   费用用 __int128 累加并原样打印：题面保证答案在 int32 内，正常数据下与 long long
//   结果一致；若数据越界也照实输出真值，绝不 clamp / 截断。
//   本程序无任何位移运算，不存在 int >> b (b>=32) 的 UB。
//
// 五、边界处理
//   - n == 1：源点==汇点，最大流按定义 0、费用 0，直接输出（否则"路径"没有边、
//     瓶颈为 INF，会死循环）。
//   - 自环 (u,u)：w>=0 时 dist[u]+w < dist[u] 不成立，永远不会被用；保留也不出错。
//   - 平行边、容量 0 的边（样例里就有）、权重 0 的边都自然支持；容量 0 的边直接跳过
//     （它不可能承载任何流）。
// ============================================================================

#include <cstdio>
#include <cstring>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

typedef long long ll;

static const int MAXN = 405;
static const ll  INF  = (1LL << 62);   // 4.6e18；任何合法 dist <= 400*2^31

struct Edge {
    int to;
    ll  cap;
    ll  cost;
    int rev;                 // 反向边在 g[to] 里的下标
};

int n, m;
vector<Edge> g[MAXN];

static inline void addEdge(int u, int v, ll c, ll w) {
    Edge a = {v, c,  w, (int)g[v].size()};
    Edge b = {u, 0, -w, (int)g[u].size()};
    g[u].push_back(a);
    g[v].push_back(b);
}

ll   h[MAXN];        // 势函数（初始 0；w>=0 保证合法）
ll   d[MAXN];        // 本轮按 reduced cost 的最短路
int  preV[MAXN], preE[MAXN];
bool done[MAXN];

// 返回 true 表示 n 可达；d 为真实费用距离，preV/preE 为最短路树上前驱。
static bool dijkstra(int s, int t) {
    for (int i = 1; i <= n; ++i) { d[i] = INF; done[i] = false; preV[i] = -1; preE[i] = -1; }
    d[s] = 0;
    typedef pair<ll, int> P;                 // (按 c' 的距离, 点)
    priority_queue<P, vector<P>, greater<P> > pq;
    pq.push(P(0, s));
    while (!pq.empty()) {
        P cur = pq.top(); pq.pop();
        int u = cur.second;
        if (done[u]) continue;               // 迟到的旧值
        done[u] = true;                      // 出堆即定稿 => preV 链严格按定稿顺序，必无环
        for (int i = 0; i < (int)g[u].size(); ++i) {
            Edge &e = g[u][i];
            if (e.cap <= 0) continue;                       // 残量 0 不可走
            ll w = e.cost + h[u] - h[e.to];                 // reduced cost，由不变式恒 >= 0
            ll nd = d[u] + w;                               // d[u] 有限才会被松弛到
            if (nd < d[e.to]) {
                d[e.to] = nd;
                preV[e.to] = u;
                preE[e.to] = i;
                pq.push(P(nd, e.to));
            }
        }
    }
    return d[t] != INF;
}

static void printInt128(__int128 x) {
    if (x == 0) { putchar('0'); return; }
    char buf[64]; int len = 0;
    while (x > 0) { buf[len++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (len) putchar(buf[--len]);
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;

    for (int i = 0; i < m; ++i) {
        int s, t; ll c, w;
        if (scanf("%d %d %lld %lld", &s, &t, &c, &w) != 4) break;
        if (c <= 0) continue;                  // 容量 0：永远不可能承载流
        addEdge(s, t, c, w);
    }

    if (n == 1) { printf("0 0\n"); return 0; } // 源点==汇点

    ll flow = 0;
    __int128 cost = 0;
    while (dijkstra(1, n)) {
        // 真路费用 = h[t](更新前) + d[t]；h[s] 恒为 0（见下）
        ll pathCost = h[n] + d[n];
        ll delta = INF;
        for (int v = n; v != 1; v = preV[v]) {
            delta = min(delta, g[preV[v]][preE[v]].cap);
        }
        for (int v = n; v != 1; v = preV[v]) {
            Edge &e = g[preV[v]][preE[v]];
            e.cap -= delta;
            g[v][e.rev].cap += delta;
        }
        flow += delta;
        cost += (__int128)delta * pathCost;
        // 更新势：只对可达点；s 的距离恒 0，所以 h[s] 永远为 0
        for (int v = 1; v <= n; ++v) if (d[v] != INF) h[v] += d[v];
    }

    printInt128((__int128)flow);
    putchar(' ');
    printInt128(cost);
    putchar('\n');
    return 0;
}
