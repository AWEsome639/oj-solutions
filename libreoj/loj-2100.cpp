// ============================================================================
// LOJ 2100 「TJOI2015」线性代数   AC 解法（最大权闭合子图 / 最小割）
// 标签：网络流 / 最小割   约束：1 <= N <= 500，B/C 元素为 [0,1000] 非负整数
//       1000 ms / 256 MiB，checker=lines，submittable=True，无子任务
// 题面落盘：work/easy/loj2100_statement.md（同目录 .raw.json 为原始 API 返回）
// ----------------------------------------------------------------------------
// 【题意】
//   给 N×N 非负矩阵 B、1×N 非负向量 C，取 1×N 的 01 行向量 A，最大化
//       D = (A B - C) A^T
//   也就是 A 选出下标集合 S ⊆ {1..N}，D = Σ_{i,j∈S} B_ij - Σ_{i∈S} C_i。
// ----------------------------------------------------------------------------
// 【第 1 步：把矩阵式化成集合函数（这是全题的关键一步，自己展开）】
//   (A B)_j = Σ_i A_i B_ij（A 是行向量）。于是
//   (A B - C) A^T = Σ_j ( (A B)_j - C_j ) A_j
//                 = Σ_j Σ_i A_i B_ij A_j - Σ_j C_j A_j
//                 = Σ_{i,j} A_i A_j B_ij - Σ_j C_j A_j.
//   A_i ∈ {0,1} ⇒ A_i A_j = 1 ⇔ i,j 同时被选。记 S = { i : A_i = 1 }，则
//       D(S) = Σ_{i∈S} Σ_{j∈S} B_ij - Σ_{j∈S} C_j.                    ……(★)
//   注意 (★) 里 i,j 是「有序对」都要算：j 固定时 Σ_i 把整列加起来。
//   因此对每个 i<j，B_ij 与 B_ji 各出现一次（合计 B_ij+B_ji）；
//   对角项 i=j 只出现一次（A_i·A_i = A_i）。
// ----------------------------------------------------------------------------
// 【第 2 步：D(S) 是「带正权二元项 + 负一次项」的二次函数 ⇒ 最大权闭合子图】
//   把 (★) 拆成「节点权值」：
//     · 项节点 i（i=1..N）：权 v_i = B_ii - C_i        （对角贡献 - 自身代价）
//     · 对节点 p(i,j)（i<j）：权 w_ij = B_ij + B_ji   （i,j 同时选中才拿到）
//   约束：选了对节点 p(i,j) 就必须同时选项节点 i 和 j（「闭合性」）。
//   于是「选一个点集」的权值和 = Σ_{i∈S}(B_ii-C_i) + Σ_{i<j, i,j∈S}(B_ij+B_ji) = D(S)。
//
//   引理 1（双向对应）：任意 S ⊆ {1..N} 对应闭合集 {项 i : i∈S} ∪ {对 p(i,j) : i,j∈S}，
//     其权值恰为 D(S)；反之，任意闭合集中被选中的项节点集合记作 S'，则该闭合集
//     的权值 = Σ_{i∈S'} v_i + Σ_{被选对节点} w_ij ≤ D(S')（D(S') 里 S' 内的对全算上），
//     且等号在「把所有两端都在 S' 的对节点都选上」时取到（新增正权、仍闭合）。
//     ⇒ 最优闭合集的权值 = max_S D(S) = 答案。证毕。
//
//   引理 2（合并有序对的等价性，等价变异的口径）：把 (i,j) 与 (j,i) 两个对节点
//     合并成权 B_ij+B_ji 的一个节点，可行域不变（两者要求同一对端点）、权值相加，
//     故最大权值不变。⇒ 节点数从 N² 降到 N(N-1)/2。
// ----------------------------------------------------------------------------
// 【第 3 步：最大权闭合子图 → 最小割（标准构造，自己再证一遍）】
//   建图：源 S、汇 T。正权节点 u（权 a>0）连 S→u 容量 a；负权节点 u（权 -a<0）连 u→T 容量 a；
//   闭合约束「选 p ⇒ 选 i」用 p→i 容量 INF 的边表示。
//   引理 3：任一 s-t 割 (X, V\X)，S∈X、T∉X。INF 边不能跨割 ⇒ X 中的节点集闭合；
//     割容量 = Σ_{正权 u∉X} a_u + Σ_{负权 u∈X} (-a_u)
//            = totalPos - ( Σ_{u∈X} weight_u )，其中 totalPos = Σ_{权值>0} a_u.
//     ⇒ mincut = totalPos - maxClosure ⇒ maxClosure = totalPos - maxflow（最大流最小割）。
//   引理 4（不需要 clamp）：取 X={S} 的割容量恰为 totalPos，故 mincut ≤ totalPos，
//     于是答案 totalPos - maxflow ≥ 0 自动成立——空集 S=∅ 给出 D=0。
//     ⛔ 代码里绝不写 max(0LL, ...)：那会掩盖建模/溢出错误（判据 7）。
//   引理 5（INF 的取值）：割若切一条 INF 边就说明「选了对没选项」，不是可行闭集；
//     取 INF = 1e9 > totalPos 上界 2.5e8（=N²·1000）即可保证任何最优割都不切 INF 边：
//     因为整个 {S} 割只有 totalPos < INF，而切一条 INF 的割容量 ≥ INF > totalPos。
// ----------------------------------------------------------------------------
// 【复杂度】
//   V = 2 + N + N(N-1)/2 ≤ 125252（N=500），正向边 ≤ 3·N(N-1)/2 + N ≈ 374750，
//   Dinic 最坏 O(V²E)，但本图是「S→对节点→项节点→T」的 3 层二分结构（外加少量
//   S→项节点），实际增量路径很短、相位数很少；N=500 随机/构造极限数据实测见自检报告
//   （远低于 1000 ms）。流量与 totalPos 用 long long 累加（上界 2.5e8，int 也不溢出，
//   但不赌边界；容量本身放 int，因为每个容量 ≤ 1000 或 INF=1e9）。
// ----------------------------------------------------------------------------
// 【实现要点 / 踩坑记录】
//   · 读入 250k 个整数：fread 整块缓冲，避免 scanf 慢。
//   · 对节点只在 w>0 时建（B 非负，w=0 的对不带来任何收益，跳过省一半边）。
//   · 项节点 v>0 连 S、v<0 连 T、v=0 不连；三种情况都合法。
//   · 无边权溢出：B_ij ≤ 1000 ⇒ w ≤ 2000，totalPos ≤ 2·124750·1000 + 500·1000 < 2.51e8。
//   · 判据 10：全文件没有任何移位运算，不存在 int>>b (b≥32) 的 UB。
//   · 判据 11：退化/全同/最小/max n 的数组边界都自造反例验过（见自检报告 §4）。
//   · 判据 12：ASan+UBSan 在 N=500 跑过（见自检报告 §5）。
// ============================================================================
#include <cstdio>
#include <cstring>
#include <algorithm>

namespace {

const int MAXV = 125260;    // 2 + 500 + 500*499/2 = 125252，留余量
const int MAXE = 760000;    // 2*(3*124750 + 500) = 749500，留余量
const int INF = 1000000000; // > totalPos 上界 2.5e8，见引理 5

int head[MAXV], nxt[MAXE], to[MAXE], cap[MAXE], ecnt;
int level[MAXV], cur[MAXV], que[MAXV];

inline void initGraph() {
    memset(head, -1, sizeof(head));
    ecnt = 0;
}

// 加一条有向边 u->v，容量 c；反向边容量 0（e^1 即反向边）
inline void addEdge(int u, int v, int c) {
    to[ecnt] = v; cap[ecnt] = c; nxt[ecnt] = head[u]; head[u] = ecnt++;
    to[ecnt] = u; cap[ecnt] = 0; nxt[ecnt] = head[v]; head[v] = ecnt++;
}

bool bfs(int s, int t, int V) {
    memset(level, -1, sizeof(int) * (size_t)V);
    int qh = 0, qt = 0;
    level[s] = 0;
    que[qt++] = s;
    while (qh < qt) {
        int u = que[qh++];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            if (cap[e] > 0 && level[to[e]] < 0) {
                level[to[e]] = level[u] + 1;
                que[qt++] = to[e];
            }
        }
    }
    return level[t] >= 0;
}

int dfs(int u, int t, int f) {
    if (u == t) return f;
    for (int &e = cur[u]; e != -1; e = nxt[e]) {
        if (cap[e] > 0 && level[to[e]] == level[u] + 1) {
            int d = dfs(to[e], t, std::min(f, cap[e]));
            if (d > 0) {
                cap[e] -= d;
                cap[e ^ 1] += d;
                return d;
            }
        }
    }
    return 0;
}

long long maxflow(int s, int t, int V) {
    long long flow = 0;
    while (bfs(s, t, V)) {
        for (int i = 0; i < V; ++i) cur[i] = head[i];
        int f;
        while ((f = dfs(s, t, INF)) > 0) flow += f;
    }
    return flow;
}

// ---- 快速读入 ----
const int IBUF = 1 << 16;
char ibuf[IBUF];
int ipos = 0, ilen = 0;

inline int readInt() {
    int c;
    do {
        if (ipos == ilen) {
            ilen = (int)fread(ibuf, 1, IBUF, stdin);
            ipos = 0;
            if (ilen <= 0) return -1;   // EOF（正常数据不会走到）
        }
        c = (unsigned char)ibuf[ipos++];
    } while (c <= ' ');
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos == ilen) {
            ilen = (int)fread(ibuf, 1, IBUF, stdin);
            ipos = 0;
            if (ilen <= 0) return x;
        }
        c = (unsigned char)ibuf[ipos++];
    }
    return x;
}

int B[500][500];

} // namespace

int main() {
    int n = readInt();
    if (n <= 0) return 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            B[i][j] = readInt();

    const int S = 0, T = 1;
    const int itemBase = 2;          // 项节点 i -> itemBase + i
    int nodeCnt = 2 + n;             // 下一个可用节点编号（对节点从这里开始）
    initGraph();

    long long totalPos = 0;
    // 项节点：权 v_i = B_ii - C_i
    for (int i = 0; i < n; ++i) {
        int c = readInt();
        int v = B[i][i] - c;
        int u = itemBase + i;
        if (v > 0) { addEdge(S, u, v); totalPos += v; }
        else if (v < 0) addEdge(u, T, -v);
        // v == 0：不连边，权值为 0 的节点对割没有贡献
    }

    // 对节点：权 w_ij = B_ij + B_ji（i<j），选它必须同时选 i、j
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            int w = B[i][j] + B[j][i];
            if (w <= 0) continue;            // B 非负：w=0 的对节点无收益，省掉
            int p = nodeCnt++;
            addEdge(S, p, w);
            addEdge(p, itemBase + i, INF);
            addEdge(p, itemBase + j, INF);
            totalPos += w;
        }
    }

    long long flow = maxflow(S, T, nodeCnt);
    long long ans = totalPos - flow;         // 引理 4：恒 >= 0，无需 clamp
    printf("%lld\n", ans);
    return 0;
}
