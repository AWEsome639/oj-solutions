// UOJ #605 【UER #9】知识网络 —— 按标签类聚合（多源 BFS + bitset 单调可达）
// ---------------------------------------------------------------------------
// 模型：思考序列的相邻两步，要么原图有边，要么两点标签相同。
//   => 在原图上把每个标签类补成团（同类任意两点距离 1），求所有点对的 BFS 距离
//      分布；f = dist + 1；不连通时 f = 2k+1。
//
// 本版核心（O(k(n+m) + n(n+m)/64) 字运算）：
//   对每个标签类 b 做一次多源 BFS（源 = b 的全部成员），得到
//       M_b(v) = min_{x in b} dist(x, v)。
//   对任意 p（b = lab[p]）与任意 q：
//       dist(p,q) >= M_b(q)；
//       p 是 q 的最近 b 类点   => dist(p,q) = M_b(q)      （p 自己就是最近源）
//       p 不是最近 b 类点       => dist(p,q) = M_b(q) + 1  （p 先跳最近点，代价 1）
//   => 只需对每个 (b,q) 求 T_b(q) = #{p in b : dist(p,q) = M_b(q)}：
//       M_b(q) 层收 T_b(q) 个有序对，M_b(q)+1 层收 |b|-T_b(q) 个。
//
//   T_b(q)：多源 BFS 分层图只保留"距离恰好 +1"的边，则 T_b(q) = 能在该 DAG 上
//   到达 q 的源点数。按 BFS 出队序做可达性 DP，源点集合用 bitset；源点按 64 个
//   一块流式处理，每块每点只占 1 个 uint64，共 n/64 块 x (n+m) 次字运算。
//
//   类内团不必逐条枚举：设 L_a = min_{x in a} M(x)，则 a 类成员只落在 L_a / L_a+1
//   两层，且"L_a 层全体 -> L_a+1 层全体"都是可用的单调边。于是维护
//   U[a] = OR_{x in a, M(x)=L_a} mask(x)，L_a+1 层成员直接 OR 一次 U[a]。
//
//   相同标签 = 团：首次触及某个类（层 L）时，该类其余成员全部落在 L+1 层，
//   每个类在一次 BFS 中只展开一次 => 单次 BFS 是 O(n+m)，不是 O(n+m+Σ|类|^2)。
// ---------------------------------------------------------------------------
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {

const int MAXN = 50005;
const int MAXK = 155;
const int MAXM = 50005;

int n, m, k;

int lab[MAXN];          // 每个点的标签（1..k）
int eu[MAXM], ev[MAXM]; // 输入边（可有重边）

int adjStart[MAXN + 1]; // 原图邻接表（CSR）
int adjList[2 * MAXM];

int clsStart[MAXK + 1]; // 标签类成员表（CSR）
int clsList[MAXN];

int distTo[MAXN];          // M_b(v)，-1 = 从类 b 不可达
int ord[MAXN];             // 多源 BFS 出队序（dist 单调不减）
int clsMin[MAXK];          // L_a = min_{x in a} M(x)，-1 = 该类无点
unsigned char clsDone[MAXK];

int predStart[MAXN + 1];   // 最短路径 DAG 前驱（只含原图边方向）
int predCur[MAXN + 1];
int predList[MAXM];

uint64_t maskb[MAXN];       // 本块内"能单调到达 v 的源点集合"
uint64_t clsUnion[MAXK];    // U[a]
uint64_t hist[2 * MAXK + 5]; // hist[f] = 有序点对数（f = 1..2k+1）

} // namespace

int main(void) {
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    if (n < 1 || m < 0 || k < 1 || n > MAXN - 5 || m > MAXM - 5 || k > MAXK - 5)
        return 0;
    for (int i = 1; i <= n; ++i) {
        if (scanf("%d", &lab[i]) != 1) return 0;
        if (lab[i] < 1 || lab[i] > k) return 0;
    }
    for (int i = 0; i < m; ++i) {
        if (scanf("%d %d", &eu[i], &ev[i]) != 2) return 0;
        if (eu[i] < 1 || eu[i] > n || ev[i] < 1 || ev[i] > n) return 0;
    }

    // 原图邻接表
    memset(adjStart, 0, sizeof(int) * (size_t)(n + 2));
    for (int i = 0; i < m; ++i) {
        ++adjStart[eu[i] + 1];
        ++adjStart[ev[i] + 1];
    }
    for (int i = 1; i <= n + 1; ++i) adjStart[i] += adjStart[i - 1];
    {
        static int cur[MAXN];
        for (int i = 0; i <= n; ++i) cur[i] = adjStart[i];
        for (int i = 0; i < m; ++i) {
            adjList[cur[eu[i]]++] = ev[i];
            adjList[cur[ev[i]]++] = eu[i];
        }
    }

    // 按标签分组
    memset(clsStart, 0, sizeof(int) * (size_t)(k + 2));
    for (int i = 1; i <= n; ++i) ++clsStart[lab[i] + 1];
    for (int a = 1; a <= k + 1; ++a) clsStart[a] += clsStart[a - 1];
    {
        static int cur[MAXK];
        for (int a = 0; a <= k; ++a) cur[a] = clsStart[a];
        for (int i = 1; i <= n; ++i) clsList[cur[lab[i]]++] = i;
    }

    const int maxF = 2 * k + 1;

    for (int b = 1; b <= k; ++b) {
        const int cb = clsStart[b + 1] - clsStart[b];
        if (cb == 0) continue; // 空标签类：没有源点，不产生 p

        // ---- 1) 多源 BFS：源 = 类 b 的全部成员 -----------------------------
        for (int i = 0; i <= n; ++i) distTo[i] = -1; // 顶点编号 1..n
        int tail = 0, head = 0;
        for (int j = clsStart[b]; j < clsStart[b + 1]; ++j) {
            const int v = clsList[j];
            distTo[v] = 0;
            ord[tail++] = v;
        }
        for (int a = 1; a <= k; ++a) {
            clsMin[a] = -1;
            clsDone[a] = 0;
        }
        while (head < tail) {
            const int u = ord[head++];
            const int du = distTo[u];
            const int c = lab[u];
            if (clsMin[c] < 0) clsMin[c] = du; // 该类最小层（BFS 序 => 首次即最小）
            // (1) 先扫原图边
            for (int j = adjStart[u]; j < adjStart[u + 1]; ++j) {
                const int v = adjList[j];
                if (distTo[v] < 0) {
                    distTo[v] = du + 1;
                    ord[tail++] = v;
                }
            }
            // (2) 再展开所属标签类（每类每轮只展开一次，团其余成员落在 du+1 层）
            if (!clsDone[c]) {
                clsDone[c] = 1;
                for (int j = clsStart[c]; j < clsStart[c + 1]; ++j) {
                    const int v = clsList[j];
                    if (distTo[v] < 0) {
                        distTo[v] = du + 1;
                        ord[tail++] = v;
                    }
                }
            }
        }

        // ---- 2) 最短路径 DAG 的前驱（距离恰 +1 的原图边）--------------------
        memset(predStart, 0, sizeof(int) * (size_t)(n + 2));
        for (int i = 0; i < m; ++i) {
            const int x = eu[i], y = ev[i];
            if (distTo[x] == distTo[y] + 1) ++predStart[x + 1];
            else if (distTo[y] == distTo[x] + 1) ++predStart[y + 1];
        }
        for (int i = 1; i <= n + 1; ++i) predStart[i] += predStart[i - 1];
        for (int i = 0; i <= n; ++i) predCur[i] = predStart[i];
        for (int i = 0; i < m; ++i) {
            const int x = eu[i], y = ev[i];
            if (distTo[x] == distTo[y] + 1) predList[predCur[x]++] = y;
            else if (distTo[y] == distTo[x] + 1) predList[predCur[y]++] = x;
        }

        // ---- 3) 按 64 个源点一块，流式做单调可达 bitset DP -------------------
        const int unvis = n - tail;
        for (int s0 = 0; s0 < cb; s0 += 64) {
            const int blk = (cb - s0 < 64) ? (cb - s0) : 64;
            memset(maskb, 0, sizeof(uint64_t) * (size_t)(n + 1)); // 顶点编号 1..n
            memset(clsUnion, 0, sizeof(uint64_t) * (size_t)(k + 1));
            for (int j = 0; j < blk; ++j)
                maskb[clsList[clsStart[b] + s0 + j]] = (uint64_t)1 << j;

            for (int t = 0; t < tail; ++t) {
                const int v = ord[t];
                const int d = distTo[v];
                const int c = lab[v];
                if (d == 0) { // 源点：只能由自己到达（同类跳转不增加层，不是单调边）
                    const uint64_t mm = maskb[v];
                    const int pc = __builtin_popcountll(mm);
                    hist[1] += (uint64_t)pc;                  // 自对（f=1），最后统一减掉
                    hist[2] += (uint64_t)(blk - pc);          // 同类其余源点：dist=1 => f=2
                    clsUnion[c] |= mm;                        // 源点也是本类 L=0 层成员
                    continue;
                }
                // 同标签团提供的单调边：L_a 层全体 -> L_a+1 层全体
                uint64_t mm = (d == clsMin[c] + 1) ? clsUnion[c] : (uint64_t)0;
                for (int j = predStart[v]; j < predStart[v + 1]; ++j)
                    mm |= maskb[predList[j]];
                maskb[v] = mm;
                if (d == clsMin[c]) clsUnion[c] |= mm; // v 属于本类最小层
                if (d + 2 > maxF + 1) abort(); // 可达距离 <= 2k-1（见 .md 证明）
                const int pc = __builtin_popcountll(mm);
                hist[d + 1] += (uint64_t)pc;          // 最近源点：dist=M   => f=M+1
                hist[d + 2] += (uint64_t)(blk - pc);  // 其余源点：dist=M+1 => f=M+2
            }
            hist[maxF] += (uint64_t)blk * (uint64_t)unvis; // 不可达点对
        }
    }

    // 自对：每个 q 在自己所属类那一轮里被数了 1 次（T=1, dist=0 => 落在 f=1 桶）
    if (hist[1] != (uint64_t)n) abort();
    hist[1] = 0;
    if (hist[maxF + 1] != 0) abort(); // f > 2k+1 不可能（可达 dist <= 2k-1）
    uint64_t tot = 0;
    for (int d = 1; d <= maxF; ++d) tot += hist[d];
    if (tot != (uint64_t)n * (uint64_t)(n - 1)) abort(); // 有序对总数守恒

    for (int d = 1; d <= maxF; ++d) {
        if (hist[d] & 1ULL) abort(); // 距离对称 => 有序对数必为偶数
        if (d > 1) putchar(' ');
        printf("%llu", (unsigned long long)(hist[d] / 2));
    }
    putchar('\n');
    return 0;
}
