// UOJ #487 最小费用最大流
// 目标: 最大流, 并在"最大流"前提下求最小总费用
//   注意题面样例二: 合法流只需满足容量限制与流量平衡, 与 s/t 不连通的负环也可以有流量,
//   因此最终流 = "s-t 流量 + 任何负环上的环流" ⇒ 必须先做负环消除(cycle canceling)
// 做法:
//   1) 负环消除: 每次用 SPFA(全源, 等价于虚拟源) 找一条负环, 沿环推满瓶颈流量, 直到无负环
//   2) 容量缩放 SSP (capacity scaling + 势能 Dijkstra):
//      Δ = 最大的不超过最大容量的 2 的幂, 只允许走残量 >= Δ 的弧, 沿最短路增广; Δ 逐次减半
//      每阶段开始用 SPFA 重算势能(保证约化费用非负), 再用 Dijkstra
//   复杂度: O(m log U · (m log n)) 量级的增广 + 每阶段一次 SPFA ⇒ 弱多项式
// 规模: n, m <= 500, cap <= 1e9, cost ∈ [-2e6, 2e6]; 答案可达 5e11 * 2e6 = 1e18 => long long
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <queue>
#include <deque>

namespace io {
static const int BUFS = 1 << 16;
static char buf[BUFS];
static int pos = 0, len = 0;
inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, BUFS, stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return buf[pos++];
}
inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    out = neg ? -x : x;
    return true;
}
} // namespace io

typedef long long ll;
static const ll INF = (ll)4e18;
static ll totalCost = 0;   // 累计费用(含负环环流)

static int n, m, S, T;
static std::vector<int> head, nxt, to;
static std::vector<ll> cap, cst;
static int ecnt = 0;

static inline void addEdge(int u, int v, ll c, ll w) {
    to[ecnt] = v; cap[ecnt] = c; cst[ecnt] = w;  nxt[ecnt] = head[u]; head[u] = ecnt++;
    to[ecnt] = u; cap[ecnt] = 0; cst[ecnt] = -w; nxt[ecnt] = head[v]; head[v] = ecnt++;
}

// ---------- 1) 负环消除 ----------
// 负环检测: SPFA(队列) + 记录"最短路用了几条边"; 边数 > n 即有负环
// 比固定 n 轮 Bellman-Ford 快一个数量级(实测 788 次消除的场景从 0.53s -> ~0.01s)
static std::vector<ll> dneg;
static std::vector<int> pre;
static std::deque<int> nq;
static std::vector<int> edgecnt;
static bool cancelOneNegativeCycle(ll &totalCost) {
    dneg.assign((size_t)n + 1, 0);
    pre.assign((size_t)n + 1, -1);
    edgecnt.assign((size_t)n + 1, 0);
    std::vector<char> inq2((size_t)n + 1, 1);
    nq.clear();
    for (int v = 1; v <= n; ++v) nq.push_back(v);
    int detected = -1;
    while (!nq.empty()) {
        int u = nq.front();
        nq.pop_front();
        inq2[u] = 0;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            if (cap[e] <= 0) continue;
            int v = to[e];
            if (dneg[u] + cst[e] < dneg[v]) {
                dneg[v] = dneg[u] + cst[e];
                pre[v] = e;
                edgecnt[v] = edgecnt[u] + 1;
                if (edgecnt[v] > n) { detected = v; break; }
                if (!inq2[v]) {
                    inq2[v] = 1;
                    // SLF: 距离更小的点优先扩展, 负环通常几轮就能抓到
                    if (!nq.empty() && dneg[v] < dneg[nq.front()]) nq.push_front(v);
                    else nq.push_back(v);
                }
            }
        }
        if (detected != -1) break;
    }
    if (detected == -1) return false;

    int x = detected;
    for (int i = 0; i < n; ++i) {
        if (pre[x] == -1) return false;
        x = to[pre[x] ^ 1];
    }
    std::vector<int> cyc;
    int y = x;
    do {
        if (pre[y] == -1) return false;
        cyc.push_back(pre[y]);
        y = to[pre[y] ^ 1];
        if ((int)cyc.size() > n) return false;
    } while (y != x);

    ll push = INF, csum = 0;
    for (size_t i = 0; i < cyc.size(); ++i) {
        int e = cyc[i];
        if (cap[e] < push) push = cap[e];
        csum += cst[e];
    }
    if (push <= 0 || csum >= 0) return false;
    for (size_t i = 0; i < cyc.size(); ++i) {
        int e = cyc[i];
        cap[e] -= push;
        cap[e ^ 1] += push;
    }
    totalCost += push * csum;
    return true;
}

// 只消除"从 S 可达"的负环（阶段内修复用，O(nm) 一次）
static bool cancelNegativeCycleFromS() {
    dneg.assign((size_t)n + 1, INF);
    pre.assign((size_t)n + 1, -1);
    dneg[S] = 0;
    int x = -1;
    for (int it = 0; it < n; ++it) {
        x = -1;
        for (int e = 0; e < ecnt; ++e) {
            if (cap[e] <= 0) continue;
            int u = to[e ^ 1], v = to[e];
            if (dneg[u] == INF) continue;
            if (dneg[u] + cst[e] < dneg[v]) {
                dneg[v] = dneg[u] + cst[e];
                pre[v] = e;
                x = v;
            }
        }
        if (x == -1) return false;
    }
    for (int i = 0; i < n; ++i) { if (pre[x] == -1) return false; x = to[pre[x] ^ 1]; }
    std::vector<int> cyc;
    int y = x;
    do {
        if (pre[y] == -1) return false;
        cyc.push_back(pre[y]);
        y = to[pre[y] ^ 1];
        if ((int)cyc.size() > n) return false;
    } while (y != x);
    ll push = INF, csum = 0;
    for (size_t i = 0; i < cyc.size(); ++i) { int e = cyc[i]; if (cap[e] < push) push = cap[e]; csum += cst[e]; }
    if (push <= 0 || csum >= 0) return false;
    for (size_t i = 0; i < cyc.size(); ++i) { int e = cyc[i]; cap[e] -= push; cap[e ^ 1] += push; }
    totalCost += push * csum;
    return true;
}

// ---------- 2) 逐次最短路 SSP（Dijkstra + 势能） ----------
// 每轮用 Dijkstra(约化费用) 找一条最短增广路, 推瓶颈流量; 沿最短路增广保证残量图始终无负环
static std::vector<ll> pot, dist;
static std::vector<int> pv, bcur;
static std::vector<char> done;

// 全局负环消除: 反复找负环推满, 直到残量图无负环(保持流量不变, 只降费用)
static void cancelAllNegativeCycles() {
    for (int guard = 0; guard < 500000; ++guard)
        if (!cancelOneNegativeCycle(totalCost)) break;
}

// 势能初始化: 无负环时用 Bellman-Ford 从 S 求最短路(负费用边也正确)
static bool bellmanPotentials(ll delta) {
    pot.assign((size_t)n + 1, INF);
    pot[S] = 0;
    for (int it = 0; it < n; ++it) {
        bool upd = false;
        for (int e = 0; e < ecnt; ++e) {
            if (cap[e] < delta) continue;
            int u = to[e ^ 1], v = to[e];
            if (pot[u] == INF) continue;
            if (pot[u] + cst[e] < pot[v]) { pot[v] = pot[u] + cst[e]; upd = true; }
        }
        if (!upd) {
            for (int v = 1; v <= n; ++v) if (pot[v] == INF) pot[v] = 0;
            return true;
        }
    }
    return false;
}

typedef std::pair<ll, int> Node;

int main() {
    if (!io::readInt(n)) return 0;
    io::readInt(m);
    io::readInt(S);
    io::readInt(T);
    if (m < 0) m = 0;

    head.assign((size_t)n + 1, -1);
    nxt.assign((size_t)2 * m + 2, -1);
    to.assign((size_t)2 * m + 2, 0);
    cap.assign((size_t)2 * m + 2, 0);
    cst.assign((size_t)2 * m + 2, 0);
    ecnt = 0;

    ll maxCap = 0;
    for (int i = 0; i < m; ++i) {
        int u, v, c, w;
        if (!io::readInt(u)) break;
        io::readInt(v);
        io::readInt(c);
        io::readInt(w);
        if (u < 1 || u > n || v < 1 || v > n) continue;   // 题面保证合法
        if (c <= 0) continue;
        addEdge(u, v, (ll)c, (ll)w);
        if ((ll)c > maxCap) maxCap = (ll)c;
    }

    // 1) 先消灭所有负环（题面样例二那种与 s/t 不连通的负环也算费用）
    cancelAllNegativeCycles();

    // 2) 势能: 此时残量图无负环, Bellman-Ford 有定义
    if (!bellmanPotentials(1)) cancelAllNegativeCycles(), bellmanPotentials(1);

    // 3) Δ-缩放 SSP: 每阶段只允许走残量 >= Δ 的弧, Δ 逐次减半
    ll flow = 0;
    pv.assign((size_t)n + 1, -1);
    dist.assign((size_t)n + 1, 0);
    done.assign((size_t)n + 1, 0);

    ll delta = 1;
    while (delta <= maxCap / 2) delta <<= 1;
    if (delta < 1) delta = 1;

    while (delta >= 1) {
        // 阶段切换: 新解锁的边可能带负约化费用 => 先消掉 S 可达的负环, 再求势能
        for (int guard = 0; guard < 200000; ++guard) {
            if (bellmanPotentials(delta)) break;
            if (!cancelNegativeCycleFromS()) break;
        }
        for (;;) {
            dist.assign((size_t)n + 1, INF);
            done.assign((size_t)n + 1, 0);
            std::priority_queue<Node, std::vector<Node>, std::greater<Node> > pq;
            dist[S] = 0;
            pq.push(Node(0, S));
            while (!pq.empty()) {
                Node cur = pq.top();
                pq.pop();
                int u = cur.second;
                if (done[u]) continue;
                done[u] = 1;
                for (int e = head[u]; e != -1; e = nxt[e]) {
                    if (cap[e] < delta) continue;
                    int v = to[e];
                    ll nd = cur.first + cst[e] + pot[u] - pot[v];
                    if (nd < dist[v]) { dist[v] = nd; pv[v] = e; pq.push(Node(nd, v)); }
                }
            }
            if (dist[T] == INF) break;
            for (int v = 1; v <= n; ++v) if (dist[v] < INF) pot[v] += dist[v];
            ll add = INF;
            int v = T;
            while (v != S) {
                int e = pv[v];
                if (e < 0) { add = 0; break; }
                if (cap[e] < add) add = cap[e];
                v = to[e ^ 1];
            }
            if (add <= 0 || add == INF) break;
            ll pc = 0;
            v = T;
            while (v != S) {
                int e = pv[v];
                pc += cst[e];
                cap[e] -= add;
                cap[e ^ 1] += add;
                v = to[e ^ 1];
            }
            flow += add;
            totalCost += add * pc;
        }
        delta >>= 1;
    }

    // 4) 收尾: 缩放各阶段可能留下"从 S 不可达"的负环(费用次优), 全局消一次保证最优
    cancelAllNegativeCycles();

    std::printf("%lld %lld\n", flow, totalCost);
    return 0;
}
