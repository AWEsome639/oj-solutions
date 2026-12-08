// ===========================================================================
//  LOJ #2621  「JSOI2008」星球大战   (displayId = 2621, API id = 2621)
//  https://loj.ac/p/2621   1000 ms / 125 MiB / checker = integers / 无子任务
//
//  题意：n 个星球（编号 0..n-1），m 条无向隧道；帝国按给定顺序摧毁 k 个互不
//        相同的星球。求：初始连通块个数，以及每次摧毁之后“现存星球”的连通
//        块个数（共 1+k 行）。数据 1<=m<=2e5, 1<=n<=2m, x!=y；k 未给上界，
//        由“攻击目标互不相同”得 0<=k<=n。
//
//  ------------------------------------------------------------------------
//  一、为什么不能正着做
//
//  并查集只支持“合并”，不支持“删除一个点并把它的连通块切开”。正着删点没有
//  可增量维护的信息；若每次删完重跑一遍 BFS/DFS，复杂度 O(k(n+m))，最坏
//  k=n=4e5 时约 1.6e11 次操作，必然超时。必须换方向。
//
//  二、离线反向（本题唯一的关键一步）
//
//  把攻击序列倒过来看：从“所有被攻击星球都不在”的终局图出发，每次把一个被
//  摧毁的星球“复活”，并把它与所有已经复活的邻居合并——这正是并查集擅长的
//  “只加边”过程。记 G_i 为前 i 次打击之后的图（G_0 是原图，G_k 是终局）。
//
//  引理（反向不变式）：倒序处理到第 i 次打击时，并查集恰好维护 G_i 的存活
//  点集，且 comp = G_i 的连通块数。
//
//  证明（对 i 从 k 到 0 归纳）：
//   (1) 基：i=k。先把所有被摧毁的点标记为不在图中，只对存活点建并查集、
//       只合并两端都存活的边，得到的正是 G_k；comp 初值取存活点数，再按
//       “每成功合并一次减 1” 维护，等于 G_k 的连通块数。
//   (2) 归纳：设处理完 i+1 后不变式成立，现在复活 v=d[i]。G_i 与 G_{i+1}
//       只多出顶点 v 以及 v 与 G_{i+1} 中存活点之间的全部边。
//       孤立地加入 v 使连通块数 +1；随后对 v 的每个存活邻居 u 做 union：
//       若 u 与 v 已在同一块（重复边，或已经通过别的邻居连通），union 返回
//       失败，块数不变；否则两块合并，块数 -1。遍历完 v 的全部邻边后，
//       G_i 中所有新出现的边都已被考虑，故 comp 正好等于 G_i 的连通块数。∎
//   (3) 于是倒序填 ans[i] = comp（处理完第 i 次打击后的答案），最后顺序输出
//       ans[0..k]；ans[0] 即初始图，正好是输出的第一行。
//
//  三、复杂度
//
//  时间 O((n+m) α(n))（路径压缩 + 按大小合并，α 为反 Ackermann 函数），
//  空间 O(n+m)。最大点 n=4e5, m=2e5：head/par/sz/hit/ans 各 4e5 个 int，
//  to/nxt 各 4e5 个 int（2m），alive/destroyed 各 4e5 字节，合计约 10 MB，
//  远低于 125 MiB。
//
//  四、子任务覆盖表
//
//    | 档位 | 覆盖方式 |
//    | 100%（无子任务，单组数据） | 反向并查集是精确算法，不用随机/近似/启发式； |
//    |                            | 小 n 用“正向删点 + 每次重跑 BFS”的独立暴力对拍， |
//    |                            | 另跑 k=0、k=n、不连通、重边等边界（见 verify.md）。 |
//  题面未给部分分档，判分只有一组，因此不存在“只对某一档成立”的写法。
//  又因 m>=1 且 x!=y ⇒ n>=2（n=1 时没有合法边，与 m>=1 矛盾），代码仍按一般 n 写。
//
//  五、边界与陷阱（逐条自查）
//    * k=0：不读攻击行，只输出初始连通块数；ans 只用到 ans[0]。
//    * k=n：终局无存活点，ans[k]=0（反向基态 comp=0），随后逐个复活，不越界。
//    * 重边：题面未保证隧道两两不同，union 对同一条边重复调用返回 false，
//      不会多减 comp；自环被 x!=y 排除，代码也不怕。
//    * 图不连通：comp 初值按存活点计数，不假设初始只有 1 块。
//    * 顶点编号 0 与“空指针”无关：邻接表用 head=-1 + 边下标 0..2m-1，不用 0 当哨兵。
//    * 编号从 0 开始：直接作数组下标，无需平移。
//    * 没有移位、没有负数、没有浮点；comp ∈ [0,n]，int 足够，不存在溢出。
//    * 不做任何 clamp / 特判修正：所有答案都由上述不变式直接算出。
//    * 官方样例输出首行是空行，checker=integers 只比较整数序列，故按“每行一个
//      整数”输出（1+k 行，行末换行）即可。
// ===========================================================================
#include <cstdio>
#include <cstring>

static const int MAXN = 400005;          // n <= 2m <= 4e5
static const int MAXM = 200005;          // m <= 2e5

static int n, m, k;
static int head[MAXN], nxt[2 * MAXM], to[2 * MAXM], ecnt;
static int par[MAXN], sz[MAXN];
static unsigned char alive[MAXN], destroyed[MAXN];
static int hit[MAXN], ans[MAXN];

// ---- 快速读入（只含非负整数；fread 缓冲，避免 1e6 级 scanf 的开销） ----
static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

static inline void addEdge(int u, int v) {
    to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++;
}

static inline int findRoot(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }  // 路径减半
    return x;
}

// 返回 true 表示确实合并了两个不同连通块（comp 需要 -1）
static inline bool unite(int a, int b) {
    a = findRoot(a); b = findRoot(b);
    if (a == b) return false;
    if (sz[a] < sz[b]) { int t = a; a = b; b = t; }
    par[b] = a;
    sz[a] += sz[b];
    return true;
}

int main() {
    n = readInt();
    m = readInt();

    for (int i = 0; i < n; ++i) head[i] = -1;
    ecnt = 0;
    for (int i = 0; i < m; ++i) {
        int x = readInt(), y = readInt();
        addEdge(x, y);
        addEdge(y, x);
    }

    k = readInt();
    for (int i = 0; i < k; ++i) {
        hit[i] = readInt();
        destroyed[hit[i]] = 1;
    }

    // ---- 基态 G_k：只保留未被摧毁的星球，只合并两端都存活的边 ----
    for (int v = 0; v < n; ++v) {
        par[v] = v;
        sz[v] = 1;
        alive[v] = destroyed[v] ? 0 : 1;
    }
    int comp = 0;
    for (int v = 0; v < n; ++v)
        if (alive[v]) ++comp;
    for (int v = 0; v < n; ++v) {
        if (!alive[v]) continue;
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            if (alive[u] && unite(v, u)) --comp;
        }
    }
    ans[k] = comp;

    // ---- 倒序复活：每加回一个点，先 +1，再逐条合并 ----
    for (int i = k - 1; i >= 0; --i) {
        int v = hit[i];
        alive[v] = 1;
        ++comp;
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            if (alive[u] && unite(v, u)) --comp;
        }
        ans[i] = comp;
    }

    for (int i = 0; i <= k; ++i) printf("%d\n", ans[i]);
    return 0;
}
