// LibreOJ #10096 「一本通 3.5 练习 4」抢掠计划 —— 原题 APIO 2009
// N, M <= 500000，点权 w[i] ∈ [0, 4000] 非负整数，从 S 出发，终点必须在酒吧集合内，
// 每条路可重复走，但每个 ATM 只结算一次。求能抢到的最大现金总额。
//
// ---------------------------------------------------------------------------
// 一、为什么缩点后"用最长路"是合法的（自己证一遍，不背结论）
// ---------------------------------------------------------------------------
// 记 G 的强连通分量为 C_1..C_k，缩点得 DAG D（顶点 C_i，C_i→C_j 当且仅当原图有边跨越）。
//
// 引理 1（一个 SCC 内的点可以一次全部抢完，且"入口/出口"不受限制）
//   设 SCC = C，x, y ∈ C，把 C 内所有点任意排成 z_1..z_t。因为 C 强连通，对任意 a,b∈C
//   存在 C 内的 a→b 路径。于是把 x→z_1→z_2→…→z_t→y 这些路径段首尾相接，得到一条
//   **完全落在 C 内**、从 x 出发、途经 C 的全部点、最终停在 y 的走法。
//   所以：从哪个点进 C、从哪个点离开 C，都不影响"能收满 w(C) = Σ_{v∈C} w_v"。
//   这就是点权合并到 DAG 顶点上的依据：DAG 上顶点 C_i 的点权取该 SCC 的点权之和。
//   （注意此处必须非负：w ≥ 0，多绕进一个 SCC 不会亏；本题数据保证 w ≥ 0。）
//
// 引理 2（缩点后的一条路径 ⇒ 原图一条合法走法，且收益正是路径上的权值和）
//   给定 D 中一条路径 C_{i1}→C_{i2}→…→C_{im}，按引理 1 在每个 SCC 内收满再从跨越边的
//   起点离开，即得原图中从 C_{i1} 内任一点到 C_{im} 内任一点的走法，收益 = Σ w(C_{ij})。
//
// 引理 3（任一原图走法，其收益 ≤ 某个 DAG 路径的权值和）
//   把原图走法按"先后访问到的分量"压缩成序列 C_{j1}, C_{j2}, …, C_{jr}（相邻重复去重）。
//   走法里相邻两步要么同分量，要么走了一条跨越边；把所有"同分量内"的步删掉后，剩下的
//   恰好是 D 中的一条路径。原走法抢到的钱 ⊆ 走过分量之并的点集，而它在 C_{jx} 里拿到的
//   不超过 w(C_{jx})；又 D 是 DAG，一个分量在序列里至多出现一次（否则成环，矛盾）。
//   ⇒ 收益 ≤ Σ_x w(C_{jx})，而右边正是 D 中一条路径的权值和。
//
// 定理：答案 = D 上从 comp(S) 出发、终点落在"酒吧所在分量"集合内的最大顶点权和路径。
//   由引理 2（可达上界可达）与引理 3（任何走法不超过某条路径）双向夹逼即得。
//   起点分量必须计入（人一开始就站在 S，S 的 ATM 在出发瞬间就能抢，见样例答案 47 里
//   含 1 号点的 10）；终点只允许在酒吧分量，不能取"任意分量"的最大值。
//
// ---------------------------------------------------------------------------
// 二、实现要点（N,M=5e5 的工程坑）
// ---------------------------------------------------------------------------
// 1) Tarjan 用**显式栈迭代**：5e5 深链递归必爆栈（评测机 8MB 栈约 2e5~3e5 层就崩）。
// 2) 缩点后拓扑序用 **Kahn**，不依赖"Tarjan 分量编号的逆拓扑性质"，省得依赖实现细节。
// 3) dist 用 long long：上界 5e5*4000 = 2e9，虽勉强塞进 int，但一旦中途做加法就危险，
//    直接 64 位，NEG = -1e18 作不可达哨兵（w ≥ 0，故可达值恒 ≥ 0，哨兵不会混淆）。
// 4) 全集 1-based，边用数组邻接表（head/to/nxt），无 vector，无递归，无 shift。
// 5) 缩点重边不删：重边只会让 relax 重复执行（幂等），indeg 也按重数计数，Kahn 仍正确。
// ---------------------------------------------------------------------------
#include <bits/stdc++.h>

namespace {

const int MAXN = 500000 + 5;
const int MAXM = 500000 + 5;

int n, m;
int head[MAXN], eTo[MAXM], eNxt[MAXM], ecnt;
int eU[MAXM], eV[MAXM];

// ---- Tarjan（迭代） ----
int dfn[MAXN], low[MAXN], comp[MAXN];
int stk[MAXN], sp, onStk[MAXN];
int callStk[MAXN], itPtr[MAXN], cp;
int timerCnt, ccnt;

// ---- 缩点图 ----
int head2[MAXN], gTo[MAXM], gNxt[MAXM], gcnt;
int indeg[MAXN];
int topo[MAXN];

long long wnode[MAXN];   // 原始点权
long long wcomp[MAXN];   // 分量点权和
long long dist_[MAXN];
unsigned char hasBar[MAXN];

// ---- 快速读入 ----
const int IBUF = 1 << 20;
char ibuf[IBUF];
int ipos = 0, ilen = 0;

inline int gc() {
    if (ipos == ilen) {
        ilen = static_cast<int>(fread(ibuf, 1, IBUF, stdin));
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return static_cast<unsigned char>(ibuf[ipos++]);
}

inline bool readInt(int &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = static_cast<int>(neg ? -v : v);
    return true;
}

}  // namespace

int main() {
    if (!readInt(n) || !readInt(m)) return 0;

    for (int i = 1; i <= m; ++i) {
        int u, v;
        readInt(u); readInt(v);
        eU[i] = u; eV[i] = v;
        ++ecnt;
        eTo[ecnt] = v;
        eNxt[ecnt] = head[u];
        head[u] = ecnt;
    }
    for (int i = 1; i <= n; ++i) {
        int w;
        readInt(w);
        wnode[i] = w;
    }
    int S, P;
    readInt(S); readInt(P);
    for (int i = 0; i < P; ++i) {
        int b;
        readInt(b);
        hasBar[b] = 1;
    }

    // ---------- 1. Tarjan SCC（显式栈，O(N+M)） ----------
    for (int s = 1; s <= n; ++s) {
        if (dfn[s]) continue;
        dfn[s] = low[s] = ++timerCnt;
        stk[sp++] = s; onStk[s] = 1;
        callStk[cp] = s; itPtr[cp] = head[s]; ++cp;

        while (cp > 0) {
            const int u = callStk[cp - 1];
            const int e = itPtr[cp - 1];
            if (e != 0) {
                itPtr[cp - 1] = eNxt[e];          // 先推游标，再压栈（不持有引用）
                const int v = eTo[e];
                if (!dfn[v]) {
                    dfn[v] = low[v] = ++timerCnt;
                    stk[sp++] = v; onStk[v] = 1;
                    callStk[cp] = v; itPtr[cp] = head[v]; ++cp;
                } else if (onStk[v] && dfn[v] < low[u]) {
                    low[u] = dfn[v];
                }
            } else {
                --cp;
                if (cp > 0) {
                    const int p = callStk[cp - 1];
                    if (low[u] < low[p]) low[p] = low[u];
                }
                if (low[u] == dfn[u]) {           // u 是本 SCC 的根，整棵子树出栈
                    for (;;) {
                        const int w = stk[--sp];
                        onStk[w] = 0;
                        comp[w] = ccnt;
                        if (w == u) break;
                    }
                    ++ccnt;
                }
            }
        }
    }

    // ---------- 2. 点权合并到分量 ----------
    for (int i = 1; i <= n; ++i) wcomp[comp[i]] += wnode[i];

    // ---------- 3. 建缩点 DAG ----------
    for (int i = 1; i <= m; ++i) {
        const int cu = comp[eU[i]], cv = comp[eV[i]];
        if (cu == cv) continue;
        ++gcnt;
        gTo[gcnt] = cv;
        gNxt[gcnt] = head2[cu];
        head2[cu] = gcnt;
        ++indeg[cv];
    }

    // ---------- 4. Kahn 拓扑序 ----------
    int qh = 0, qt = 0;
    for (int c = 0; c < ccnt; ++c)
        if (indeg[c] == 0) topo[qt++] = c;
    while (qh < qt) {
        const int u = topo[qh++];
        for (int e = head2[u]; e != 0; e = gNxt[e]) {
            if (--indeg[gTo[e]] == 0) topo[qt++] = gTo[e];
        }
    }

    // ---------- 5. DAG 上从 comp(S) 出发的最长路 ----------
    const long long NEG = -(long long)1e18;
    for (int c = 0; c < ccnt; ++c) dist_[c] = NEG;
    dist_[comp[S]] = wcomp[comp[S]];

    for (int i = 0; i < qt; ++i) {
        const int u = topo[i];
        if (dist_[u] == NEG) continue;            // 从 S 不可达的分量不参与
        const long long du = dist_[u];
        for (int e = head2[u]; e != 0; e = gNxt[e]) {
            const int v = gTo[e];
            const long long cand = du + wcomp[v];
            if (cand > dist_[v]) dist_[v] = cand;
        }
    }

    // ---------- 6. 只在"酒吧所在分量"里取答案 ----------
    long long ans = -1;                            // 题面保证至少一个酒吧从 S 可达
    for (int i = 1; i <= n; ++i) {
        if (!hasBar[i]) continue;
        const long long d = dist_[comp[i]];
        if (d != NEG && d > ans) ans = d;
    }
    printf("%lld\n", ans);
    return 0;
}
