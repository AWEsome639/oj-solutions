// ============================================================================
// LibreOJ #6002 「网络流 24 题」最小路径覆盖
//   displayId = 6002 (URL /p/6002)    API id = 6002 (getProblem 一致)
//   tl 1000 ms / 256 MiB, checker = custom(testlib) => Special Judge
//   n <= 200, m <= 6000, 输入保证是「有向无环图」(DAG)
//   提交状态：未提交（本批明确不投）
// ----------------------------------------------------------------------------
// §0 题目
//   给 DAG G=(V,E)。P 是 G 的一组「顶点不相交」的简单路，若 V 中每个点恰好在 P
//   的一条路上，则 P 是路径覆盖。求路径条数最少的覆盖。输出：先每行一条路径
//   （路径上的顶点），最后一行为最少路径数。任意最优解均可（SPJ）。
//
// §1 推导（自己推，证在下面）
//   §1.1 关键等价：路径覆盖 <-> 二部图匹配
//     把每个点 v 拆成左点 v_out 与右点 v_in。一条被选中的匹配边 (u_out, v_in)
//     的语义就是「在路径里 u 的紧后一个是 v」。
//     · 任一 k 条路的覆盖：每条长度为 L 的路含 L-1 条"前驱-后继"关系，
//       全部关系共 n-k 条（所有路的 L 之和 = n）。这些关系给出一组合法匹配：
//       u 至多一个后继 => u_out 至多一条匹配边；v 至多一个前驱 => v_in 至多一条。
//       => 覆盖(k 条路)  ==> 匹配(n-k 条边)
//     · 任一 s 条边的匹配：「后继/前驱至多一个」保证选出的边在 G 上构成的子图
//       每个点出度<=1、入度<=1；而 G 无环 => 该子图也无有向环 => 它必然是若干条
//       （顶点不相交的）有向路 + 孤立点，路数 = n - s。
//       => 匹配(s 条边)  ==> 覆盖(n-s 条路)
//     两侧互为逆，故 min{k} = n - max{s}，即
//         **最小路径覆盖数 = n - 二部图最大匹配数**。
//     注意这里用到 DAG 无环：有环图上下式不成立（会出现"环状覆盖"），
//     这也是题意限定 DAG 的原因。
//
//   §1.2 为什么输出一定合法
//     匹配的边集 (u_out,v_in) 就是 G 里的边 (u,v)（下面建图时只放原图边），
//     所以"相邻两点之间确实有边"自动成立；出度/入度<=1 保证不会被两条路共用点；
//     无环保证顺着后继走必然停在某个出度为 0 的点，不会走成环。
//
//   §1.3 自环 u==v 一律丢弃
//     输入契约只说"有向无环图"，没显式说无自环。若把 (v_out,v_in) 也放进匹配，
//     会得到"v 是自己的后继"的荒谬关系（并可能成环、让遍历死循环）。
//     丢弃自环不会破坏最优性：DAG 不含自环，合法覆盖也从不使用自环，
//     所以丢弃后可行域与最优值与题意完全一致。（本机对拍里专门造了自环样例
//     验证"丢弃后结果 = 不含自环的同一张图的结果"。）
//
// §2 算法
//   建二部图 L={1..n}, R={1..n}，对原图每条边 (u,v) 加 L_u -- R_v。
//   用 Kuhn（匈牙利）求最大匹配：O(n*m) = 200*6000 = 1.2e6，远低于时限。
//   还原：L_u 匹配到 R_v 记 suc[u]=v；没有匹配前驱的点即路径起点；
//   从每个起点顺着 suc 走到底就是一条路径。
//   复杂度：时间 O(n*m)（Kuhn 最坏 O(V*E)），空间 O(n+m)。
//
// §3 边界
//   n=1 -> 输出 "1" 与 "1"；全孤立图 -> 每条路一个点，答案 n；链 -> 答案 1；
//   星形 1->其他 -> 答案 n-1；m=0（题面 m>=1，但代码能吃）同上。
// ============================================================================
#include <cstdio>
#include <cstring>

static const int MAXN = 205;
static const int MAXM = 6005;

static int n, m;
static int head[MAXN], nxt[MAXM], to[MAXM], ecnt;
static int matchL[MAXN], matchR[MAXN];  // matchL[u]=v: u 的后继是 v；0 表示无
static int vis[MAXN], visTag;           // 用时间戳代替 memset，省常数

static void addEdge(int u, int v) {
    to[++ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

// 给左点 u 找增广路。vis 只标记右点：同一次增广里右点不重复尝试。
static bool aug(int u) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v] == visTag) continue;
        vis[v] = visTag;
        if (matchR[v] == 0 || aug(matchR[v])) {
            matchR[v] = u;
            matchL[u] = v;
            return true;
        }
    }
    return false;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;

    for (int i = 0; i < m; i++) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) break;
        if (u == v) continue;  // §1.3 丢弃自环
        addEdge(u, v);         // 重边无害：只是多一条同样的候选边
    }

    int matched = 0;
    for (int u = 1; u <= n; u++) {
        visTag++;
        if (aug(u)) matched++;
    }

    // 路径起点 = 没有"匹配前驱"的点
    static char hasPred[MAXN];
    memset(hasPred, 0, sizeof(hasPred));
    for (int u = 1; u <= n; u++)
        if (matchL[u]) hasPred[matchL[u]] = 1;

    static char seen[MAXN];
    memset(seen, 0, sizeof(seen));
    int paths = 0;
    for (int s = 1; s <= n; s++) {
        if (hasPred[s]) continue;
        paths++;
        int x = s;
        bool first = true;
        while (x) {
            if (seen[x]) {  // 只可能在输入违背"无环"契约时触发
                fprintf(stderr, "input is not a DAG: cycle at vertex %d\n", x);
                break;
            }
            seen[x] = 1;
            if (!first) putchar(' ');
            printf("%d", x);
            first = false;
            x = matchL[x];
        }
        putchar('\n');
    }

    // 理论值 n - matched，与上面数出来的起点数必须一致（做题时的自检，不打进输出）
    if (paths != n - matched)
        fprintf(stderr, "internal mismatch: paths=%d n-matched=%d\n", paths, n - matched);

    printf("%d\n", paths);
    return 0;
}
