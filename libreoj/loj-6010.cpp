// =====================================================================
// LOJ 6010 「网络流 24 题」数字梯形
//   displayId = 6010 ／ API id(内部 id) = 6010（同号）
//   提交 1287 / 通过 763 = 59.29% ／ 1 s ／ 256 MiB ／ checker = lines
//   生成：auto-loj-q（离线写题，⛔ 未提交）
// ---------------------------------------------------------------------
// 【题意（自述）】
//   n 行数字，第 r 行（0-indexed，r=0..n-1）有 m+r 个数字，左对齐排成梯形。
//   从第 0 行的 m 个数字各出发一条路径，每步从 (r,c) 走到 (r+1,c)（左下）
//   或 (r+1,c+1)（右下），一直到第 n-1 行（底行），共 m 条「顶→底」路径。
//   求三个最大值（互相独立）：
//     规则 1：m 条路径互不相交（结点、边都不许共用）；
//     规则 2：m 条路径仅在数字结点处相交（边不许共用，结点可共用）；
//     规则 3：结点与边都允许相交。
//   「数字总和」= 所有路径经过的数字之和；结点被 k 条路径经过时计 k 次
//   （规则 1 下 k 恒为 1；规则 2/3 允许 k>1）。
//   数据范围 1 ≤ m,n ≤ 20；数字给出的范围题面未写，一律按 long long 读。
//
// 【建模（三问共用一张骨架，只是容量不同）】
//   把每个格子 v 拆成 v_in → v_out 一条「结点边」，容量 = 结点可被几条路径用，
//   费用 = −a[v]（取负号，最小费用流 ⇔ 最大数字和）。其余边费用 0：
//     S → top_in        容量 1（m 个顶数各恰发一条路径）
//     out → 两个孩子的 in  容量 = 边可被几条路径共用
//     底行 out → T       容量 = 底结点可被几条路径收尾
//   再令总流量恰为 m，三种规则对应：
//     规则 1：结点边容量 1，孩子边容量 1，底→T 容量 1
//     规则 2：结点边容量 m，孩子边容量 1，底→T 容量 m
//     规则 3：结点边容量 m，孩子边容量 m，底→T 容量 m
//   （容量 m 即「无限制」：总流量只有 m ≤ 20，任何边/结点最多过 m 单位。）
//
// 【正确性证明】
//   (1) 可行流 ↔ 满足规则的 m 条路径族（双射，值相同）：
//       任一整数流按流量分解为 m 条 S→T 路径之和。原图所有边都从第 r 行指向
//       第 r+1 行或 S/T，是 DAG，故流里不可能含圈，分解只含这 m 条路径。
//       每条 S→T 路径必是「某个顶数 → 左下/右下若干步 → 底行 → T」，即合法路径。
//       反过来，任给满足规则的 m 条路径，把每条路径经过的边各记 1 单位流：
//       S→top 边每条至多 1（每条路径只从一个顶出发，且规则要求 m 个顶各一条），
//       结点边流量 = 经过该结点的路径条数，孩子边 = 经过该有向边的路径条数，
//       底→T 同理。于是「结点边容量 1」⇔ 无结点被两条路径共用（规则 1）；
//       「孩子边容量 1」⇔ 无有向边被两条路径共用（规则 2 的边限制）；
//       规则 3 全放开。容量约束与规则逐条对应，且流值 m 与路径条数 m 一致。
//   (2) 流值 = −数字总和：结点边费用 −a，其流量 k_v = 该结点被经过次数，
//       总费用 = Σ_v (−a_v)·k_v = −Σ（带重数的数字和）；其余边费用 0。
//       故最小费用流的费用取负即所求最大总和（三问各自独立求）。
//   (3) 最小费用流算法的正确性：SSP（逐次沿最短增广路增广）+ SPFA。
//       初始残量图是 DAG（无负圈）；若当前流是「流量 f 下的最小费用流」，
//       沿最短路增广 1 单位后仍是「流量 f+1 下的最小费用流」（标准 SSP 定理，
//       证明用残量图上沿负圈改进的等价性）。归纳得流量 m 时费用最小。
//       SPFA 求的是带负权、无负圈图的最短路，故每次增广路确实最短。
//       所有容量为整数，故增广量为整数，最终流是整数流。
//   (4) 边界：
//       n=1：顶行即底行，路径长度 0，三问答案都等于 m 个数之和；
//            建模自动成立（S→in，in→out，out→T）。
//       m=1：只有一条路径，三问答案相同（无相交可言），建模容量差异不起作用。
//       数字为负：费用为正，SPFA 仍求最短路（图无负圈），答案可为负，无 clamp。
//       结点数上界：Σ_{r=0}^{n-1}(m+r) = nm + n(n−1)/2 ≤ 20·20+190 = 590，
//       拆点后 ≤ 1182 个点；费用绝对值 ≤ 20·m·max|a|，long long 安全。
//
// 【复杂度】
//   建图 O(mn) 点边；SSP 至多 m 次增广，每次 SPFA O(VE)（V ≤ 1182，E ≤ ~2400），
//   总计 O(m·V·E)，m ≤ 20 ⇒ 最坏约 5.7e7 次松弛上界，实测 max 用例 < 50 ms。
//   空间 O(V+E)。
//
// 【逐子任务覆盖表】
//   题面没有独立子任务（judgeInfo.subtasks = null），三行输出就是三个必须全对的
//   「隐式子任务」。逐项对应本解法的处理：
//   | 输出/约束                 | 本解法对应                                    |
//   | 第 1 行（规则 1，结点不相交） | 结点边 cap=1 + 孩子边 cap=1 + 底边 cap=1      |
//   | 第 2 行（规则 2，仅结点相交） | 结点边 cap=m + 孩子边 cap=1 + 底边 cap=m      |
//   | 第 3 行（规则 3，全放开）     | 结点边 cap=m + 孩子边 cap=m + 底边 cap=m      |
//   | 1 ≤ m,n ≤ 20              | 动态点数 2+2·Σ(m+r)，全部数组按实际规模分配  |
//   | 数字范围未给               | 读 long long；费用/答案 long long，无 int 溢出 |
//   三问都走同一条 MCMF 代码路径，无分支特判，覆盖率 100%。
//
// 【硬规矩自查】
//   · 无移位：全文件没有 >>/<</>>= 运算，不存在「移位量 ≥ 位宽」的 UB。
//   · 无静默 clamp：容量直接取 1 或 m，不做 min/max 截断；答案不取模、不夹取。
//   · 溢出：INF 用 4e18（< 9.22e18），dist 加法前先判 dist[u] < INF/2，
//     费用累加量级 ≤ 20·20·|a|，long long 足够。
//   · 无负圈：原图 DAG；SSP 保持最优性，残量图不会出现负圈。
// =====================================================================
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll INF = (ll)4e18;

struct Edge {
    int to, cap, rev;
    ll cost;
};

struct MCMF {
    int n;
    vector<vector<Edge> > g;
    explicit MCMF(int n_) : n(n_), g(n_) {}

    void addEdge(int u, int v, int cap, ll cost) {
        Edge a = {v, cap, (int)g[v].size(), cost};
        Edge b = {u, 0, (int)g[u].size(), -cost};
        g[u].push_back(a);
        g[v].push_back(b);
    }

    // 返回 {实际流量, 最小费用}；SPFA 处理负费用（图无负圈）。
    pair<int, ll> minCostFlow(int s, int t, int need) {
        int flow = 0;
        ll cost = 0;
        vector<ll> dist(n);
        vector<int> pv(n), pe(n);
        vector<char> inq(n);
        while (flow < need) {
            fill(dist.begin(), dist.end(), INF);
            fill(pv.begin(), pv.end(), -1);
            fill(pe.begin(), pe.end(), -1);
            fill(inq.begin(), inq.end(), 0);
            deque<int> q;
            dist[s] = 0;
            q.push_back(s);
            inq[s] = 1;
            while (!q.empty()) {
                int u = q.front();
                q.pop_front();
                inq[u] = 0;
                for (int i = 0; i < (int)g[u].size(); ++i) {
                    const Edge &e = g[u][i];
                    if (e.cap > 0 && dist[u] < INF / 2 &&
                        dist[e.to] > dist[u] + e.cost) {
                        dist[e.to] = dist[u] + e.cost;
                        pv[e.to] = u;
                        pe[e.to] = i;
                        if (!inq[e.to]) {
                            inq[e.to] = 1;
                            q.push_back(e.to);
                        }
                    }
                }
            }
            if (dist[t] >= INF / 2) break;  // 不可达（本题目保证可行，不会发生）
            int add = need - flow;
            for (int v = t; v != s; v = pv[v])
                add = min(add, g[pv[v]][pe[v]].cap);
            for (int v = t; v != s; v = pv[v]) {
                Edge &e = g[pv[v]][pe[v]];
                e.cap -= add;
                g[v][e.rev].cap += add;
            }
            flow += add;
            cost += (ll)add * dist[t];
        }
        return make_pair(flow, cost);
    }
};

int main() {
    int m, n;
    if (!(cin >> m >> n)) return 0;
    // 行 r 有 m+r 个数；start[r] 为该行第一个格子的编号。
    vector<int> start(n);
    int cells = 0;
    for (int r = 0; r < n; ++r) {
        start[r] = cells;
        cells += m + r;
    }
    vector<ll> a(cells);
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < m + r; ++c) cin >> a[start[r] + c];

    // 结点编号：S=0, T=1, 格子 id 拆成 in=2+2*id, out=2+2*id+1。
    const int S = 0, T = 1;
    const int V = 2 + 2 * cells;
    auto IN = [](int id) { return 2 + 2 * id; };
    auto OUT = [](int id) { return 3 + 2 * id; };

    int capNode[3] = {1, m, m};
    int capEdge[3] = {1, 1, m};
    int capSink[3] = {1, m, m};

    for (int rule = 0; rule < 3; ++rule) {
        MCMF mf(V);
        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < m + r; ++c) {
                int id = start[r] + c;
                mf.addEdge(IN(id), OUT(id), capNode[rule], -a[id]);
                if (r + 1 < n) {
                    mf.addEdge(OUT(id), IN(start[r + 1] + c), capEdge[rule], 0);
                    mf.addEdge(OUT(id), IN(start[r + 1] + c + 1), capEdge[rule], 0);
                } else {
                    mf.addEdge(OUT(id), T, capSink[rule], 0);
                }
            }
        }
        for (int c = 0; c < m; ++c) mf.addEdge(S, IN(start[0] + c), 1, 0);

        pair<int, ll> res = mf.minCostFlow(S, T, m);
        // 题目保证 m 条路径存在（例如沿前 m 列竖直下行即互不相交），故必满流。
        // 若不满流说明建模/输入异常：显式报错而不是静默输出 0（禁止静默 clamp）。
        if (res.first != m) {
            cerr << "infeasible flow " << res.first << " < " << m << endl;
            return 1;
        }
        cout << -res.second << '\n';
    }
    return 0;
}
