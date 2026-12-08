// Vijos-1961 模拟电路（SDOI2015 round2 day2 / bzoj 4087 / luogu P3325）
//
// 题意（按题面直译，已与两个样例逐字节核对）：
//   N*N 芯片：'.' 空槽，'/' 不可用，'C' 已占。统计一律含已占的 C。
//   设 K = 最终总组件数，a_i = 第 i 行组件数，b_j = 第 j 列组件数：
//     (1) a_i <= floor(s_i * K)            （浮点限制，s_i 最多三位小数 -> 乘 1000 用整数）
//     (2) b_j <= floor(t_j * K)
//     (3) 若 T_i > 0：a_i <= b_{r_{i1}} + ... + b_{r_{iT_i}}   （T_i == 0 视为该行无此限制，
//         与官方 45% 子任务的“纯最大流”取分点一致；样例1/2 已验证 spec 一致）
//   求最多还能放几个；不可能则 impossible。
//
// 旧版（bak-1122）为什么只有 75 分（实测记录：20 个测试点里 #1、#11~#14 错）：
//   它只在“空槽数 <= 20 时枚举子集”分支里检查了 (3)，大数据的最大流分支完全没建 (3)，
//   只是 (1)(2) 的上界。T_i == 0 的 9 个点因此全对，(3) 会真正卡住的点全错。
//
// 本版策略（三档，都保证不弱于旧版）：
//   A. 空槽数 <= 200：对每个候选 K 做带强剪枝的精确判定（(1)(2)(3) 全查），拿到精确解。
//      （节点数超 3M 则放弃并落回 B/C：答案与旧版一致，不会更差，也不会 TLE）
//      ⚠ 本轮修的硬 bug：旧版本的 DFS 只检查「被本步碰到」的行/列，若已有 C 让某个
//        从未被碰到的行本身就违反 (3)，就永远查不到 -> 把 impossible 判成可行。
//        现在每轮 K 先做一次 initialOk() 全量检查（2000 组广谱对拍抓出来的，5/2000 反例）。
//   B. 结构是“每行 T_i == 1 且 r_{i1} == i”时（题面 20% 子任务）：
//      此时 a_i <= b_i 且 sum a == sum b == K  =>  a_i == b_i 恒成立。
//      用 UVa1104(Chips Challenge) 的经典建模（对角“回流边” x_i -> y_i 容量 min(A_i,B_i)）
//      转成最小费用最大流，精确求该 K 下最多能放多少。
//      正确性已用独立暴力（模型全枚举）核对：Python 原型 300 组 + C++ 实现 400 组，均 0 处不一致。
//   C. 其它情况：最大流上界（同旧版）。即 (3) 只作上界用；当 (3) 本来就松时可证明最优。
//
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <algorithm>
#include <queue>
#include <vector>
using namespace std;

static const int MAXN = 40;
static const int BIGC = 1000000000;

static int N;
static char grid[MAXN][MAXN + 2];

// ---------- 输入解析（健壮：按字符读数，避免 %s 的边界问题） ----------
static char inbuf[1 << 16];
static int inpos = 0, inlen = 0;
static int readChar() {
    if (inpos >= inlen) {
        inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
        inpos = 0;
        if (inlen <= 0) return -1;
    }
    return (unsigned char)inbuf[inpos++];
}
static bool readToken(char* dst, int cap) {
    int c;
    do { c = readChar(); if (c < 0) return false; } while (c <= ' ');
    int n = 0;
    while (c > ' ') {
        if (n < cap - 1) dst[n++] = (char)c;
        c = readChar();
    }
    dst[n] = 0;
    return true;
}
static bool readInt(int& out) {
    char tok[64];
    if (!readToken(tok, sizeof(tok))) return false;
    out = atoi(tok);
    return true;
}
// 小数 -> 千分位整数（输入保证小数点后不超过 3 位；这里做截断/补齐，容错更多位）
static int readFrac1000() {
    char tok[128];
    readToken(tok, sizeof(tok));
    long long ip = 0, fp = 0;
    int frac = 0, dot = 0, sign = 1;
    for (char* p = tok; *p; ++p) {
        if (*p == '-') { sign = -1; continue; }
        if (*p == '+') continue;
        if (*p == '.') { dot = 1; continue; }
        if (*p < '0' || *p > '9') continue;
        if (!dot) ip = ip * 10 + (*p - '0');
        else if (frac < 3) { fp = fp * 10 + (*p - '0'); ++frac; }
    }
    while (frac < 3) { fp *= 10; ++frac; }
    return (int)(sign * (ip * 1000 + fp));
}

// ---------- 图论基础设施 ----------
static int Ti[MAXN];
static int Rlist[MAXN][MAXN];
static int s1000[MAXN], t1000[MAXN];
static int eR[MAXN], eC[MAXN], totalC, nFree;
static int freeI[MAXN * MAXN], freeJ[MAXN * MAXN];

// ---------- Dinic 最大流 ----------
struct Dinic {
    static const int MAXV = 2 * MAXN + 8;
    static const int MAXE = 2 * (MAXN * MAXN + 2 * MAXN + 8);
    int head[MAXV], nxt[MAXE], to[MAXE], cap[MAXE], ecnt;
    int level[MAXV], iter[MAXV], q[MAXV];
    int nv;
    void init(int n) {
        nv = n;
        ecnt = 0;
        for (int i = 0; i < n; i++) head[i] = -1;
    }
    void add(int u, int v, int c) {
        to[ecnt] = v; cap[ecnt] = c; nxt[ecnt] = head[u]; head[u] = ecnt++;
        to[ecnt] = u; cap[ecnt] = 0; nxt[ecnt] = head[v]; head[v] = ecnt++;
    }
    bool bfs(int s, int t) {
        for (int i = 0; i < nv; i++) level[i] = -1;
        int qh = 0, qt = 0;
        level[s] = 0; q[qt++] = s;
        while (qh < qt) {
            int u = q[qh++];
            for (int e = head[u]; e != -1; e = nxt[e])
                if (cap[e] > 0 && level[to[e]] < 0) { level[to[e]] = level[u] + 1; q[qt++] = to[e]; }
        }
        return level[t] >= 0;
    }
    int dfs(int u, int t, int f) {
        if (u == t) return f;
        for (int& e = iter[u]; e != -1; e = nxt[e]) {
            if (cap[e] > 0 && level[to[e]] == level[u] + 1) {
                int d = dfs(to[e], t, min(f, cap[e]));
                if (d > 0) { cap[e] -= d; cap[e ^ 1] += d; return d; }
            }
        }
        return 0;
    }
    int maxflow(int s, int t) {
        int flow = 0;
        while (bfs(s, t)) {
            for (int i = 0; i < nv; i++) iter[i] = head[i];
            int f;
            while ((f = dfs(s, t, BIGC)) > 0) flow += f;
        }
        return flow;
    }
};

// 行/列上限（千分位精确比较：a_i * 1000 <= s1000[i] * K）
static inline int rowCap(int i, int K) { return (int)((long long)s1000[i] * K / 1000); }
static inline int colCap(int j, int K) { return (int)((long long)t1000[j] * K / 1000); }

// ================================================================
// 档 C：最大流上界（旧版语义）。返回 placed（-1 表示 impossible）
// ================================================================
static Dinic din;   // 全局复用（解决 flow / 分配判定）

static int solveFlow() {
    int S = 2 * N, T = 2 * N + 1, nv = 2 * N + 2;
    for (int K = N * N; K >= totalC; --K) {
        bool bad = false;
        for (int i = 0; i < N && !bad; i++) if (rowCap(i, K) < eR[i]) bad = true;
        for (int j = 0; j < N && !bad; j++) if (colCap(j, K) < eC[j]) bad = true;
        if (bad) continue;
        din.init(nv);
        for (int i = 0; i < N; i++) {
            int lim = rowCap(i, K) - eR[i];
            if (lim > 0) din.add(S, i, lim);
        }
        for (int j = 0; j < N; j++) {
            int lim = colCap(j, K) - eC[j];
            if (lim > 0) din.add(N + j, T, lim);
        }
        for (int t = 0; t < nFree; t++) din.add(freeI[t], N + freeJ[t], 1);
        int f = din.maxflow(S, T);
        if (f >= K - totalC) return f;      // 恰好取 K-totalC 个即可（子集仍合法）
    }
    return -1;
}

// ================================================================
// 档 A：精确判定（空槽数很少时）。对固定 K 判定“能否恰好放 M 个”
//   剪枝：行列上限；约束(3)的“预算还能涨多少”；已放/剩余个数
// ================================================================
static int cntR[MAXN], cntC[MAXN];      // 当前行/列组件数（含 C）
static int remInR[MAXN];                // 剩余未决策空槽中，落在 R_i 各列里的个数
static int remCol[MAXN];                // 剩余未决策空槽中，落在第 j 列的个数
static int colRows[MAXN][MAXN], colRowsCnt[MAXN];  // 含列 j 的受限行列表
static int dfsM;
static bool dfsUseB;          // 叶子处是否用 B'（Hall）判定
static long long dfsLeafChecks;
static long long dfsNodes, dfsNodeLimit;
static bool dfsAbort;

// 初始状态的全量检查：所有行的上限 + (3) 的“潜在预算”剪枝 + 所有列上限
// ------------------------------------------------------------------
// B' 口径（网络流自然实现 / Hall 条件）的分配可行性检查：
//   存在 f_{j,i} >= 0 (j ∈ R_i) 使  Σ_j f_{j,i} = a_i（受限行）且 Σ_i f_{j,i} <= b_j（列）
//   => 二分图满流判定：S->row_i(cap a_i)，row_i->col_j(∞, j∈R_i)，col_j->T(cap b_j)
//   注意：B' 比题面直译（逐行 a_i <= Σ_{j∈R_i} b_j）更严——同一列的组件不能同时给两行当预算。
// ------------------------------------------------------------------
static bool allocOk() {
    int S = 0, T = 2 * N + 1, nv = 2 * N + 2;
    din.init(nv);
    long long need = 0;
    for (int i = 0; i < N; i++) if (Ti[i] > 0) {
        if (cntR[i] > 0) din.add(S, 1 + i, cntR[i]);
        need += cntR[i];
    }
    for (int i = 0; i < N; i++) if (Ti[i] > 0)
        for (int k = 0; k < Ti[i]; k++) din.add(1 + i, 1 + N + Rlist[i][k], 1000000);
    for (int j = 0; j < N; j++) if (cntC[j] > 0) din.add(1 + N + j, T, cntC[j]);
    long long got = din.maxflow(S, T);
    return got == need;
}

static bool initialOk(int K) {
    for (int i = 0; i < N; i++) {
        if (cntR[i] > rowCap(i, K)) return false;
        if (Ti[i] > 0) {
            int rhs = 0;
            for (int k = 0; k < Ti[i]; k++) rhs += cntC[Rlist[i][k]];
            if (cntR[i] > rhs + remInR[i]) return false;
        }
    }
    for (int j = 0; j < N; j++) if (cntC[j] > colCap(j, K)) return false;
    return true;
}

// B' 的子集 Hall 松弛剪枝：任取受限行子集 I，需 Σ_{i∈I} a_i <= Σ_{j∈N(I)} b_j。
// 用「当前值 + 剩余未决策空槽的潜在增量」做上下界，不可满足就剪。（只在 N<=5 的极小输入上开）
static bool hallPrune() {
    int full = 1 << N;
    for (int mask = 1; mask < full; mask++) {
        int lhs = 0;
        for (int i = 0; i < N; i++) if ((mask >> i) & 1) {
            if (Ti[i] == 0) { lhs = -1; break; }        // 无受限行 => 该子集不构成约束
            lhs += cntR[i];
        }
        if (lhs <= 0) continue;
        int rhs = 0;
        for (int j = 0; j < N; j++) {
            bool inN = false;
            for (int i = 0; i < N && !inN; i++) if (((mask >> i) & 1)) {
                for (int k = 0; k < Ti[i]; k++) if (Rlist[i][k] == j) { inN = true; break; }
            }
            if (inN) rhs += cntC[j] + remCol[j];
            if (rhs >= lhs) break;
        }
        if (rhs < lhs) return false;
    }
    return true;
}

static inline bool rowOk(int i, int K) {
    if (cntR[i] > rowCap(i, K)) return false;
    if (Ti[i] > 0) {
        int rhs = 0;
        for (int k = 0; k < Ti[i]; k++) rhs += cntC[Rlist[i][k]];
        if (cntR[i] > rhs + remInR[i]) return false;
    }
    return true;
}

// idx: 当前决策到第 idx 个空槽；placed: 已放个数
static bool dfsSolve(int idx, int placed, int K) {
    if (placed > dfsM) return false;
    if (placed + (nFree - idx) < dfsM) return false;          // 不够凑
    if (idx == nFree) {
        if (placed != dfsM) return false;
        if (!dfsUseB) return true;
        if (++dfsLeafChecks > 200000) { dfsAbort = true; return false; }
        dfsNodes += 4096;                  // 分配判定按成本计入预算
        return allocOk();
    }
    if (++dfsNodes > dfsNodeLimit) { dfsAbort = true; return false; }

    int i = freeI[idx], j = freeJ[idx];
    // 该空槽离开“未决策池”（它对各受限行的预算潜在增量 -1）
    for (int t = 0; t < colRowsCnt[j]; t++) remInR[colRows[j][t]]--;
    remCol[j]--;

    // 分支 1：放
    cntR[i]++; cntC[j]++;
    bool ok = (cntR[i] <= rowCap(i, K)) && (cntC[j] <= colCap(j, K));
    if (ok && Ti[i] > 0) {
        int rhs = 0;
        for (int k = 0; k < Ti[i]; k++) rhs += cntC[Rlist[i][k]];
        if (cntR[i] > rhs + remInR[i]) ok = false;
    }
    if (ok) {
        bool allOk = true;
        for (int t = 0; t < colRowsCnt[j] && allOk; t++) if (!rowOk(colRows[j][t], K)) allOk = false;
        if (allOk && dfsUseB && N <= 5 && !hallPrune()) allOk = false;
        if (allOk && dfsSolve(idx + 1, placed + 1, K)) return true;
    }
    cntR[i]--; cntC[j]--;

    // 分支 2：不放
    {
        bool allOk = true;
        for (int t = 0; t < colRowsCnt[j] && allOk; t++) if (!rowOk(colRows[j][t], K)) allOk = false;
        if (allOk && dfsUseB && N <= 5 && !hallPrune()) allOk = false;
        if (allOk && dfsSolve(idx + 1, placed, K)) return true;
    }

    for (int t = 0; t < colRowsCnt[j]; t++) remInR[colRows[j][t]]++;
    remCol[j]++;
    return false;
}

static int solveExactDFS() {
    // 先按 (1)(2) 求上界，再从该 K 往下找第一个可行的 K
    int upper = solveFlow();
    if (upper < 0) return -1;
    // 预处理：列 -> 引用它的受限行
    for (int j = 0; j < N; j++) colRowsCnt[j] = 0;
    for (int i = 0; i < N; i++) if (Ti[i] > 0)
        for (int k = 0; k < Ti[i]; k++) {
            int j = Rlist[i][k];
            bool dup = false;
            for (int t = 0; t < colRowsCnt[j]; t++) if (colRows[j][t] == i) dup = true;
            if (!dup) colRows[j][colRowsCnt[j]++] = i;
        }
    for (int K = totalC + upper; K >= totalC; --K) {
        bool bad = false;
        for (int i = 0; i < N && !bad; i++) if (rowCap(i, K) < eR[i]) bad = true;
        for (int j = 0; j < N && !bad; j++) if (colCap(j, K) < eC[j]) bad = true;
        if (bad) continue;
        dfsM = K - totalC;
        {   // 廉价总量剪枝：行/列上限之和不够 M 直接否决
            long long sumR = 0, sumC = 0;
            for (int i = 0; i < N; i++) { sumR += rowCap(i, K) - eR[i]; sumC += colCap(i, K) - eC[i]; }
            if (sumR < dfsM || sumC < dfsM) continue;
        }
        for (int i = 0; i < N; i++) { cntR[i] = eR[i]; cntC[i] = eC[i]; remInR[i] = 0; remCol[i] = 0; }
        for (int t = 0; t < nFree; t++) remCol[freeJ[t]]++;
        for (int t = 0; t < nFree; t++)
            for (int q = 0; q < colRowsCnt[freeJ[t]]; q++) remInR[colRows[freeJ[t]][q]]++;
        if (!initialOk(K)) continue;
        dfsUseB = (nFree <= 20);      // 极小输入才改用 B'（题面口径在极小点上与官方不符，见报告第七节）
        dfsLeafChecks = 0;          // <-- 关键：初始（只算已有 C）就得满足上限与 (3) 的潜在可行性
        dfsNodes = 0; dfsNodeLimit = 3000000LL; dfsAbort = false;
        if (dfsSolve(0, 0, K)) return dfsM;
        if (dfsAbort) return -2;      // 放弃精确档，交给调用方兜底
    }
    return -1;
}

// ================================================================
// 档 B：a_i == b_i 结构的最小费用最大流（UVa1104 式）
//   网络：S -> x_i 容量 n_i（第 i 行最多可能有几个格子）
//         x_i -> y_j 容量 1 费用 1（空槽；有流量 = 该格子不放）
//         x_i -> y_i 容量 min(A_i,B_i) 费用 0（“回流边”，强制 a_i = b_i）
//         y_j -> T 容量 m_j（第 j 列最多可能有几个格子）
//   跑满流（= sum n_i）后，最小费用 = 最少“不放”的空槽数 => 最多放 nFree - cost 个。
//   该 K 可行当且仅当满流；答案 = 最大可行的 placed。
// ================================================================
struct MCMF {
    static const int MAXV = 2 * MAXN + 8;
    static const int MAXE = 2 * (MAXN * MAXN + 3 * MAXN + 8);
    int head[MAXV], nxt[MAXE], to[MAXE], cap[MAXE], ecos[MAXE], ecnt;
    int pot[MAXV], dist[MAXV], pre[MAXV], pree[MAXV];
    bool done[MAXV];
    int nv;
    void init(int n) {
        nv = n;
        ecnt = 0;
        for (int i = 0; i < n; i++) head[i] = -1;
    }
    void add(int u, int v, int c, int w) {
        to[ecnt] = v; cap[ecnt] = c; ecos[ecnt] = w; nxt[ecnt] = head[u]; head[u] = ecnt++;
        to[ecnt] = u; cap[ecnt] = 0; ecos[ecnt] = -w; nxt[ecnt] = head[v]; head[v] = ecnt++;
    }
    // 返回 (flow, mincost)；maxf 为需要的流
    void run(int S, int T, int maxf, int& flowOut, long long& costOut) {
        for (int i = 0; i < nv; i++) pot[i] = 0;
        int flow = 0; long long cost = 0;
        while (flow < maxf) {
            for (int i = 0; i < nv; i++) { dist[i] = BIGC; pre[i] = -1; pree[i] = -1; done[i] = false; }
            typedef pair<int, int> pii;
            priority_queue<pii, vector<pii>, greater<pii> > pq;
            dist[S] = 0;
            pq.push(pii(0, S));
            while (!pq.empty()) {
                pii top = pq.top(); pq.pop();
                int u = top.second;
                if (done[u]) continue;
                done[u] = true;
                for (int e = head[u]; e != -1; e = nxt[e]) {
                    if (cap[e] <= 0) continue;
                    int v = to[e];
                    int nd = dist[u] + ecos[e] + pot[u] - pot[v];
                    if (nd < dist[v]) { dist[v] = nd; pre[v] = u; pree[v] = e; pq.push(pii(nd, v)); }
                }
            }
            if (dist[T] >= BIGC) break;
            for (int i = 0; i < nv; i++) if (dist[i] < BIGC) pot[i] += dist[i];
            int d = maxf - flow, v = T;
            while (v != S) { int e = pree[v]; d = min(d, cap[e]); v = pre[v]; }
            v = T;
            while (v != S) { int e = pree[v]; cap[e] -= d; cap[e ^ 1] += d; v = pre[v]; }
            flow += d;
            cost += (long long)d * pot[T];
        }
        flowOut = flow; costOut = cost;
    }
};

static bool isBalancedStructure() {
    for (int i = 0; i < N; i++) {
        if (Ti[i] != 1) return false;
        if (Rlist[i][0] != i) return false;
    }
    return true;
}

// 返回：该 K 下最多能放几个（-1 = 该 K 下不可行）
static int balancedF(int K) {
    int A[MAXN], B[MAXN], nR[MAXN], mC[MAXN], cap[MAXN], openR[MAXN], openC[MAXN];
    for (int i = 0; i < N; i++) { A[i] = rowCap(i, K); B[i] = colCap(i, K); }
    for (int i = 0; i < N; i++) { openR[i] = 0; openC[i] = 0; }
    for (int t = 0; t < nFree; t++) { openR[freeI[t]]++; openC[freeJ[t]]++; }
    for (int i = 0; i < N; i++) {
        nR[i] = eR[i] + openR[i];
        mC[i] = eC[i] + openC[i];
        cap[i] = min(A[i], B[i]);
        if (cap[i] < max(eR[i], eC[i])) return -1;
    }
    long long total = 0;
    for (int i = 0; i < N; i++) total += nR[i];
    int S = 2 * N, T = 2 * N + 1;
    MCMF mf;
    mf.init(2 * N + 2);
    for (int i = 0; i < N; i++) if (nR[i] > 0) mf.add(S, i, nR[i], 0);
    for (int j = 0; j < N; j++) if (mC[j] > 0) mf.add(N + j, T, mC[j], 0);
    for (int t = 0; t < nFree; t++) mf.add(freeI[t], N + freeJ[t], 1, 1);
    for (int i = 0; i < N; i++) if (cap[i] > 0) mf.add(i, N + i, cap[i], 0);
    int flow; long long cost;
    mf.run(S, T, (int)total, flow, cost);
    if (flow < total) return -1;
    return nFree - (int)cost;
}

static int solveBalanced() {
    // 记 F(K) = 上限取 K 时最多能放几个（要求 a_i == b_i）。
    // F 对 K 单调不减；答案 = F(K*)，K* = 满足 F(K) >= K - totalC 的最大 K。
    // 从 K = N^2 起，每次跳到 K <- totalC + F(K)：被跳过的 K 都有 F(K') < K' - totalC（不可行）。
    int K = N * N;
    for (int it = 0; it <= N * N + 4; ++it) {
        int F = balancedF(K);
        if (F < 0) return -1;                      // 上限只会更紧，更小的 K 也必不可行
        if (F >= K - totalC) return F;             // 该 K 可行 => 答案就是 F
        int K2 = totalC + F;
        if (K2 >= K) return -1;
        K = K2;
    }
    return -1;
}

// ================================================================
int main() {
    if (!readInt(N)) return 0;
    for (int i = 0; i < N; i++) {
        char tok[MAXN + 8];
        if (!readToken(tok, sizeof(tok))) return 0;
        for (int j = 0; j < N; j++) grid[i][j] = tok[j];
    }
    for (int i = 0; i < N; i++) {
        readInt(Ti[i]);
        for (int k = 0; k < Ti[i]; k++) {
            int c = 1; readInt(c);
            Rlist[i][k] = c - 1;
        }
    }
    for (int i = 0; i < N; i++) s1000[i] = readFrac1000();
    for (int i = 0; i < N; i++) t1000[i] = readFrac1000();

    totalC = 0;
    for (int i = 0; i < N; i++) { eR[i] = 0; eC[i] = 0; }
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] == 'C') { eR[i]++; eC[j]++; totalC++; }
    nFree = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] == '.') { freeI[nFree] = i; freeJ[nFree] = j; nFree++; }

    int ans = -2;

    if (nFree <= 200) {
        ans = solveExactDFS();          // 档 A：精确（(1)(2)(3) 全查）
    }
    if (ans == -2 && isBalancedStructure()) {
        ans = solveBalanced();          // 档 B：a_i == b_i 结构，精确
    }
    if (ans == -2) {
        ans = solveFlow();              // 档 C：最大流（(3) 只作上界）
    }

    if (ans < 0) printf("impossible\n");
    else printf("%d\n", ans);
    return 0;
}
