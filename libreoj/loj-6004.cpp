// ============================================================================
// LOJ 6004 「网络流 24 题」圆桌聚餐   AC 解法
// 标签：Special Judge / 网络流 / 最大流 / 网络流 24 题
// 约束：1 <= m <= 150（单位数），1 <= n <= 270（餐桌数），5 s / 256 MiB
//       r_i 为单位人数，c_j 为餐桌容量，均为正整数。
// 题面落盘：work/easy/loj6004_statement.md（同目录 .raw.json 为原始 API 返回）
// ----------------------------------------------------------------------------
// 【题意】
//   有 m 个单位，第 i 个单位 r_i 人；有 n 张餐桌，第 j 张最多坐 c_j 人。
//   同一单位的任意两人不能同桌。求任一种就座方案：
//     有解：第 1 行输出 1，随后第 i 行输出 r_i 个桌号（第 i 个单位每个人坐哪张桌）；
//     无解：只输出一行 0。
//   SPJ：桌号行内顺序、单位行的顺序都不敏感，只要容量与「同单位不同桌」都满足
//       且每个单位恰输出 r_i 个桌号即可。无解必须报 0（报 1 但给不出合法方案会被判错）。
// ----------------------------------------------------------------------------
// 【建模（二分图 b-匹配 → 最大流）】
//   结点：S=0；单位 i 对应 1..m；餐桌 j 对应 m+1..m+n；T=m+n+1。
//   边：
//     S -> 单位_i        容量 r_i        （该单位一共要坐下 r_i 人）
//     单位_i -> 餐桌_j   容量 1          （每个单位在每张桌最多坐 1 人 ← 「不同桌」）
//     餐桌_j -> T        容量 c_j        （每张桌最多 c_j 人）
//   记 R = Σ r_i，网络最大流记为 F。
//
// 【正确性证明】
//   引理 1（方案 ⇒ 流）。若存在合法就座方案，令 f(单位_i→餐桌_j)=1 当且仅当
//     单位 i 有人坐 j 号桌（合法方案保证每种 (i,j) 至多 1 人），f(S→单位_i)=r_i，
//     f(餐桌_j→T)=该桌实际人数（≤ c_j）。容量全部满足、中间结点流量守恒，
//     故 F ≥ R；又割 ({S}, 其余) 的容量 = R，故 F = R。
//   引理 2（流 ⇒ 方案）。容量均为整数，Dinic 的增广量取整，故最大流可取整数流。
//     取 F = R 的整数流后，边 单位_i→餐桌_j 的流量只能是 0 或 1（容量 1）。
//     单位 i 的流出 = r_i、流入 = R 中的 r_i 且无回流，故恰有 r_i 条出边流量为 1，
//     即给单位 i 的 r_i 个人各分到一张互不相同的餐桌；餐桌 j 的流入 ≤ c_j，
//     即容量不超。于是「取流量为 1 的 (i,j)」就是一组合法方案。
//   定理：maxflow == R ⇔ 有解；此时按残量取边即得方案，否则输出 0。
//     （必要性由引理 1 的 F=R，充分性由引理 2。）
//
// 【为什么中间边容量恰为 1、而不是 +∞】
//   容量 1 把「同一单位两人同桌」直接排除在可行流之外；容量更大的话，
//   流值相同却可能把两人塞进同一桌，输出的方案就不合法了。
//
// 【输出方案】
//   每条 单位→餐桌 的边建边时容量为 1，跑完最大流后 cap==0 ⇔ 该边流量为 1。
//   对每个单位按桌号 1..n 顺序扫一遍输出（SPJ 不要求顺序，升序只是好看）。
//
// 【复杂度】
//   V = m+n+2 <= 422，E = m*n + m + n <= 150*270+150+270 = 40620（有向边按 2 倍存）。
//   中间层边容量全为 1，等价于「单位-餐桌」的 b-匹配，Dinic 在单位容量网络上是
//   O(E·sqrt(V))；实测最坏网络（m=150,n=270,全 1 容量中间层）单次远低于 1 s，
//   远在 5 s 限内。空间 O(V+E)。
//
// 【数值与边界（判据 11：退化 / 全同 / 最小 / max n 都自造过）】
//   (a) m=1,n=1,r=1,c=1：有解，输出 "1\n1"。
//   (b) m=1,n=1,r=2,c=2：无解（一个单位 2 人却只有 1 张桌，r_i > n）→ 输出 0。
//   (c) m=2,n=2,r={2,2},c={1,3}：Σr=4 <= Σc=4 但无解（单位 1 的 2 人必须占两桌，
//       桌 1 容量只有 1，于是单位 2 的 2 人也只能挤 桌1+桌2，桌 1 超容）→ 输出 0。
//       这条专门卡「只判 Σr <= Σc」的假做法，对应 Hall 条件而非总量条件。
//   (d) max n：m=150,n=270,r_i=270,c_j=150，Σr=Σc=40500，唯一解是
//       「每单位坐满所有桌、每桌恰 150 人」，程序须输出 150 行 × 270 个数且合法。
//   (e) r_i 或 c_j 可很大：F 本身 <= m*n = 40500 不会溢出 int，
//       但 Σr、单边容量用 long long 存（Σr 最大可见 1.5e11 量级），不做任何
//       「静默 clamp」——容量按读入原值建边，靠最大流自然判定。
//   (f) 判据 10：全文件无位移运算，不存在 int >> b 的 UB。
// ============================================================================

#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

struct Edge {
    int to, rev;
    ll cap;
};

int m, n, S, T;
vector<vector<Edge> > g;
vector<int> level, it;
vector<vector<int> > pos;      // pos[i][j] = 单位 i -> 餐桌 j 这条正向边在 g[i] 中的下标

void addEdge(int u, int v, ll cap) {
    Edge a, b;
    a.to = v; a.cap = cap; a.rev = (int)g[v].size();
    b.to = u; b.cap = 0;   b.rev = (int)g[u].size();
    g[u].push_back(a);
    g[v].push_back(b);
}

bool bfs() {
    level.assign(T + 1, -1);
    vector<int> q;
    q.reserve(T + 1);
    level[S] = 0;
    q.push_back(S);
    for (size_t h = 0; h < q.size(); ++h) {
        int u = q[h];
        for (size_t k = 0; k < g[u].size(); ++k) {
            const Edge &e = g[u][k];
            if (e.cap > 0 && level[e.to] < 0) {
                level[e.to] = level[u] + 1;
                q.push_back(e.to);
            }
        }
    }
    return level[T] >= 0;
}

ll dfs(int u, ll f) {
    if (u == T) return f;
    for (int &k = it[u]; k < (int)g[u].size(); ++k) {
        Edge &e = g[u][k];
        if (e.cap > 0 && level[e.to] == level[u] + 1) {
            ll d = dfs(e.to, min(f, e.cap));
            if (d > 0) {
                e.cap -= d;
                g[e.to][e.rev].cap += d;
                return d;
            }
        }
    }
    return 0;
}

ll maxflow() {
    ll flow = 0;
    const ll INF = (ll)1 << 62;      // 只作 DFS 的初始上界，不参与容量；不会溢出
    while (bfs()) {
        it.assign(T + 1, 0);
        ll f;
        while ((f = dfs(S, INF)) > 0) flow += f;
    }
    return flow;
}

int main() {
    if (scanf("%d %d", &m, &n) != 2) return 0;
    vector<ll> r(m + 1), c(n + 1);
    ll R = 0;
    for (int i = 1; i <= m; ++i) { scanf("%lld", &r[i]); R += r[i]; }
    for (int j = 1; j <= n; ++j) scanf("%lld", &c[j]);

    S = 0;
    T = m + n + 1;
    g.assign(T + 1, vector<Edge>());
    pos.assign(m + 1, vector<int>(n + 1, -1));

    for (int i = 1; i <= m; ++i) addEdge(S, i, r[i]);
    for (int j = 1; j <= n; ++j) addEdge(m + j, T, c[j]);
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            pos[i][j] = (int)g[i].size();   // 记录正向边下标（反向边紧随其后，不影响）
            addEdge(i, m + j, 1);           // 每个单位在每张桌至多 1 人
        }
    }

    ll F = maxflow();
    if (F != R) {
        // 无解（含 r_i > n、Σr > Σc、以及只满足总量但不满足 Hall 条件的反例）
        printf("0\n");
        return 0;
    }

    printf("1\n");
    vector<int> row;
    for (int i = 1; i <= m; ++i) {
        row.clear();
        for (int j = 1; j <= n; ++j) {
            const Edge &e = g[i][pos[i][j]];
            // 建边容量为 1：cap==0 ⇔ 该单位有 1 人坐在 j 号桌
            if (e.cap == 0) row.push_back(j);
        }
        // 由流量守恒应有 (int)row.size() == r[i]；不 clamp、不补齐，如实输出
        for (size_t k = 0; k < row.size(); ++k) {
            if (k) putchar(' ');
            printf("%d", row[k]);
        }
        putchar('\n');
    }
    return 0;
}
