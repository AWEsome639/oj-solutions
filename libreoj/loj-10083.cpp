// LOJ #10083 「一本通 3.3 例 2」双调路径（BalticOI 2002）
// 给 n 点 m 边无向图，边有费用 c、时间 t（均 >= 0）。路径的 (总费用, 总时间) 若被
// 另一条路径在费用、时间上都不劣且至少一项严格占优，则被支配。求未被支配的
// (费用, 时间) 点对个数；同一 (费用, 时间) 的多条路径只算一次。
//
// ---------------------------------------------------------------------------
// 正确性推导（自己证的，不是抄结论）
// ---------------------------------------------------------------------------
// 记一条路径（walk）的指标为二元组 (C, T)。定义 (C1,T1) 支配 (C2,T2) 当且仅当
// C1<=C2 且 T1<=T2 且 (C1,T1)!=(C2,T2)。题目要数的是不被任何路径点支配的点数，
// 等价于「不同 (C,T) 二元组个数」中处于下包络的那部分。
//
// 命题 1（每个费用的点只看最小时间）：固定费用 C，若存在时间 T1<T2 的两条路径，
//   则 (C,T2) 被 (C,T1) 支配，不可能计入答案。故对每个 C 只保留 best[C]=min T。
//
// 命题 2（最优可达点可由简单路径实现）：若一条走法重复经过某点，删去两次出现之
//   间的闭环得到 C'<=C、T'<=T（边权非负）。若 (C,T) 不被支配，则删环后必须仍有
//   C'=C 且 T'=T（否则被删环后的点支配），继续删到简单路径，点的值不变。故任意
//   可计入答案的点都能由简单路径（边数 <= n-1）实现，从而费用上界 CMAX=100*(n-1)。
//   —— 这条同时给出费用维度的截断上界：费用 > CMAX 的点必被其简单化简支配，丢弃不亏。
//
// 命题 3（按费用扫描的计数规则）：设 best[C] 如上（无路径则 +inf）。点 (C,best[C])
//   不被支配 <=> 对所有 C'<C 有 best[C']>best[C]。因为 C'<C 时能支配它的最好候选
//   就是 (C',best[C'])；同费用点按命题 1 只剩 best[C] 自己。故答案 = best[] 在
//   C 递增方向上的「严格下降记录」个数（严格：相等的 (C',T) 不构成支配）。
//
// 命题 4（状态图上的 Dijkstra 正确）：状态取 (v, C)=到达 v 且费用恰为 C 的最小时间，
//   转移沿边加 (c,t)，边权 t>=0，非负权最短路 Dijkstra 成立；c=0 的边只是在费用层
//   内跳，t=0 的边只是时间不变，都不破坏非负性。前缀费用 <= 终费用（c>=0），故在
//   nc<=CMAX 内搜索不会漏掉任何费用 <= CMAX 的最优走法。
//
// ---------------------------------------------------------------------------
// 复杂度
// ---------------------------------------------------------------------------
// 状态数 (CMAX+1)*n <= 9901*100 ≈ 1e6，每次弹出松弛 deg(v) 条边。总时间
// O(n*CMAX * (m/n) * log(n*CMAX)) = O(CMAX*m*log(n*CMAX))，m<=300 时约 3e6 量级
// 松弛；空间 O(n*CMAX) 个 int（约 4MB）。
//
// 本题数据只有单档（n<=100, m<=300, c,t<=100），无子任务分档。
// ---------------------------------------------------------------------------
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, s, e;
    if (scanf("%d %d %d %d", &n, &m, &s, &e) != 4) return 0;
    --s;
    --e;

    // 邻接表：to, 费用, 时间。重边按多条独立边存（题目允许）。
    vector<vector<array<int, 3>>> adj((size_t)n);
    for (int i = 0; i < m; ++i) {
        int p, r, c, t;
        if (scanf("%d %d %d %d", &p, &r, &c, &t) != 4) return 0;
        --p;
        --r;
        adj[p].push_back({r, c, t});
        adj[r].push_back({p, c, t});
    }

    const int CMAX = 100 * (n - 1);      // 命题 2：可计入答案的点费用上界
    const int INF = 0x3f3f3f3f;
    const int total = (CMAX + 1) * n;    // n<=100 时 <= 990100，int 足够
    vector<int> dist((size_t)total, INF);

    // 状态 id = C*n + v，按时间做 Dijkstra。
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    dist[(size_t)s] = 0;                  // C=0, v=s
    pq.push({0, s});

    while (!pq.empty()) {
        pair<int, int> top = pq.top();
        pq.pop();
        int t = top.first, uid = top.second;
        if (t != dist[(size_t)uid]) continue;  // 过期条目
        int c = uid / n, v = uid % n;
        for (size_t k = 0; k < adj[(size_t)v].size(); ++k) {
            int u = adj[(size_t)v][k][0];
            int ec = adj[(size_t)v][k][1];
            int et = adj[(size_t)v][k][2];
            int nc = c + ec;
            if (nc > CMAX) continue;      // 命题 2 的截断，丢弃不亏
            int nt = t + et;
            int nid = nc * n + u;
            if (nt < dist[(size_t)nid]) {
                dist[(size_t)nid] = nt;
                pq.push({nt, nid});
            }
        }
    }

    // 命题 3：按费用递增数「严格下降记录」= 最小点个数。
    int ans = 0;
    int preMin = INF;
    for (int c = 0; c <= CMAX; ++c) {
        int t = dist[(size_t)(c * n + e)];
        if (t < preMin) {                 // 严格小于：同时间不同费用不算新点
            ++ans;
            preMin = t;
        }
    }
    printf("%d\n", ans);
    return 0;
}
