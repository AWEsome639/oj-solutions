// UOJ #575 【ULR #1】光伏元件
// 标准 IO，有 main。
//
// 建模（最小费用可行流 / 上下界最小费用流）：
//   对每个下标 i 建三个点：X_i（"计数器"节点）、R_i（第 i 行）、C_i（第 i 列），
//   另有两个公共节点 Z（差分汇合点）与 D（常数转运点）。
//   边（下界, 上界, 费用）：
//     X_i -> R_i  [dl_i, dr_i] 0        流 = 第 i 行元件个数 c0_i
//     C_i -> X_i  [dl_i, dr_i] 0        流 = 第 i 列元件个数 c1_i
//     R_i -> D    [ones_i, ones_i] 0    把 A 里本行的 "1" 个数以常数形式转出
//     D -> C_j    [ones_j, ones_j] 0    把 A 里本列的 "1" 个数以常数形式转入
//     X_i -> Z    [0, k_i] 0 ,  Z -> X_i [0, k_i] 0     差分边
//     单元格 (i,j)：
//        A_ij = 0 且 C_ij != -1： R_i -> C_j  [0,1] 费用 C_ij      （放元件 = 翻转）
//        A_ij = 1 且 C_ij != -1： C_j -> R_i  [0,1] 费用 C_ij      （拿掉元件 = 翻转）
//        C_ij = -1：不加边（状态不可改变）
//
//   守恒推导：
//     R_i: c0_i + (进 R_i 的翻转边) = (出 R_i 的翻转边) + ones_i
//          => c0_i = ones_i + adds_i - flips_i = 第 i 行元件个数  ✓
//     C_j: adds_j + ones_j = flips_j + c1_j
//          => c1_j = ones_j + adds_j - flips_j = 第 j 列元件个数  ✓
//     X_i: c1_i + f_{Z->X_i} = c0_i + f_{X_i->Z}
//          => c0_i - c1_i = f_{Z->X_i} - f_{X_i->Z} ∈ [-k_i, k_i]  ✓
//     D:   sum ones_i = sum ones_j（都是 A 里 1 的总数）  ✓
//     Z:   sum (c0_i - c1_i) = 0（元件总数按行数 = 按列数）  ✓
//
//   所有边费用 >= 0（翻转代价 C_ij >= 0 直接挂在单元格边上，不出现负费用），
//   于是化上下界为标准最小费用最大流后，初始势能全 0 合法，Dijkstra 直接可用。

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <vector>
#include <queue>
#include <functional>
#include <algorithm>

using namespace std;

static const long long INF = (long long)4e18;

struct MCMF {
    struct Edge { int to, cap, rev; long long cost; };
    int n;
    vector<vector<Edge> > g;
    vector<long long> pot, dist;
    vector<int> pv, pe;

    explicit MCMF(int n_) : n(n_), g(n_), pot(n_, 0), dist(n_), pv(n_), pe(n_) {}

    void addEdge(int u, int v, int cap, long long cost) {
        Edge a; a.to = v; a.cap = cap; a.cost = cost; a.rev = (int)g[v].size();
        Edge b; b.to = u; b.cap = 0;   b.cost = -cost; b.rev = (int)g[u].size();
        g[u].push_back(a);
        g[v].push_back(b);
    }

    // 返回 {flow, cost}
    pair<int, long long> run(int s, int t, int maxf) {
        int flow = 0;
        long long cost = 0;
        while (flow < maxf) {
            for (int i = 0; i < n; i++) { dist[i] = INF; }
            dist[s] = 0;
            priority_queue<pair<long long, int>, vector<pair<long long, int> >,
                           greater<pair<long long, int> > > pq;
            pq.push(make_pair((long long)0, s));
            while (!pq.empty()) {
                pair<long long, int> top = pq.top(); pq.pop();
                long long d = top.first; int u = top.second;
                if (d != dist[u]) continue;
                for (int i = 0; i < (int)g[u].size(); i++) {
                    Edge &e = g[u][i];
                    if (e.cap <= 0) continue;
                    long long nd = d + e.cost + pot[u] - pot[e.to];
                    if (nd < dist[e.to]) {
                        dist[e.to] = nd;
                        pv[e.to] = u; pe[e.to] = i;
                        pq.push(make_pair(nd, e.to));
                    }
                }
            }
            if (dist[t] >= INF) break;             // 无增广路
            // 必须跑完整 Dijkstra：只有全部点的 dist 才是最终最短路，势能才合法
            for (int v = 0; v < n; v++) if (dist[v] < INF) pot[v] += dist[v];
            int add = maxf - flow;
            for (int v = t; v != s; v = pv[v]) add = min(add, g[pv[v]][pe[v]].cap);
            for (int v = t; v != s; v = pv[v]) {
                Edge &e = g[pv[v]][pe[v]];
                e.cap -= add;
                g[v][e.rev].cap += add;
                cost += (long long)add * e.cost;
            }
            flow += add;
        }
        return make_pair(flow, cost);
    }
};

static char *ibuf;
static size_t ipos = 0, ilen = 0;

static int nextInt() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9') && ibuf[ipos] != '-') ipos++;
    int sign = 1;
    if (ipos < ilen && ibuf[ipos] == '-') { sign = -1; ipos++; }
    int x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') { x = x * 10 + (ibuf[ipos] - '0'); ipos++; }
    return x * sign;
}

int main() {
    ibuf = (char *)malloc(1 << 26);
    ilen = fread(ibuf, 1, 1 << 26, stdin);
    ipos = 0;

    int n = nextInt();
    if (n <= 0) { printf("0\n"); return 0; }

    vector<vector<int> > A(n, vector<int>(n)), C(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) A[i][j] = nextInt();
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) C[i][j] = nextInt();

    vector<int> dl(n), dr(n), kk(n);
    for (int i = 0; i < n; i++) { dl[i] = nextInt(); dr[i] = nextInt(); kk[i] = nextInt(); }

    vector<int> ones(n, 0), colones(n, 0);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) if (A[i][j] == 1) { ones[i]++; colones[j]++; }

    // 点编号
    const int Z  = 3 * n;
    const int D  = 3 * n + 1;
    const int SS = 3 * n + 2;
    const int TT = 3 * n + 3;
    const int N  = 3 * n + 4;

    MCMF mf(N);
    vector<int> need(N, 0);
    long long basecost = 0;

    // 加一条带上下界的边
    // 记录单元格边用于最后还原 R：[{边所在点 u, 边在其邻接表的下标}]
    vector<vector<pair<int, int> > > cellEdge(n, vector<pair<int, int> >(n, make_pair(-1, -1)));

#define ADDLB(u, v, lo, hi, c) do { \
        int _lo = (lo), _hi = (hi); \
        need[(v)] += _lo; need[(u)] -= _lo; \
        basecost += (long long)_lo * (long long)(c); \
        if (_hi > _lo) mf.addEdge((u), (v), _hi - _lo, (long long)(c)); \
    } while (0)

    for (int i = 0; i < n; i++) {
        ADDLB(i, n + i, dl[i], dr[i], 0);              // X_i -> R_i
        ADDLB(2 * n + i, i, dl[i], dr[i], 0);          // C_i -> X_i
        ADDLB(n + i, D, ones[i], ones[i], 0);          // R_i -> D
        ADDLB(D, 2 * n + i, colones[i], colones[i], 0);// D -> C_i
        ADDLB(i, Z, 0, kk[i], 0);                      // X_i -> Z
        ADDLB(Z, i, 0, kk[i], 0);                      // Z -> X_i
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (C[i][j] == -1) continue;
            if (A[i][j] == 0) {
                int u = n + i, v = 2 * n + j, lo = 0, hi = 1, c = C[i][j];
                need[v] += lo; need[u] -= lo;
                basecost += (long long)lo * c;
                cellEdge[i][j] = make_pair(u, (int)mf.g[u].size());
                if (hi > lo) mf.addEdge(u, v, hi - lo, (long long)c);
            } else {
                int u = 2 * n + j, v = n + i, lo = 0, hi = 1, c = C[i][j];
                need[v] += lo; need[u] -= lo;
                basecost += (long long)lo * c;
                cellEdge[i][j] = make_pair(u, (int)mf.g[u].size());
                if (hi > lo) mf.addEdge(u, v, hi - lo, (long long)c);
            }
        }
    }
#undef ADDLB

    int total = 0;
    for (int v = 0; v < N; v++) {
        if (need[v] > 0) { mf.addEdge(SS, v, need[v], 0); total += need[v]; }
        else if (need[v] < 0) { mf.addEdge(v, TT, -need[v], 0); }
    }

    pair<int, long long> res = mf.run(SS, TT, total);
    long long answer = basecost + res.second;
    // 题面保证至少存在一组解；若模型判出不可行，只往 stderr 报警（不影响 stdout 判题）
    if (res.first < total) fprintf(stderr, "WARN: infeasible instance (flow %d < %d)\n", res.first, total);

    // 还原 R
    vector<vector<int> > R(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (C[i][j] == -1) { R[i][j] = A[i][j]; continue; }
            int u = cellEdge[i][j].first, idx = cellEdge[i][j].second;
            int capLeft = mf.g[u][idx].cap;    // 该边当前剩余容量（初值 1）
            int used = 1 - capLeft;            // 该边上实际流过的量
            if (A[i][j] == 0) R[i][j] = used;       // 放上元件
            else R[i][j] = 1 - used;                // 拿掉元件
        }
    }

    // 输出
    {
        static char obuf[1 << 22];
        int op = 0;
        char tmp[24];
        int tl = 0;
        long long x = answer;
        if (x == 0) tmp[tl++] = '0';
        while (x > 0) { tmp[tl++] = (char)('0' + (int)(x % 10)); x /= 10; }
        while (tl > 0) obuf[op++] = tmp[--tl];
        obuf[op++] = '\n';
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                obuf[op++] = (char)('0' + R[i][j]);
                obuf[op++] = (j + 1 == n) ? '\n' : ' ';
            }
        }
        fwrite(obuf, 1, op, stdout);
    }
    return 0;
}
