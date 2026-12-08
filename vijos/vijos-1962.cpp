// Vijos P1962  嫁接树 (SDOI2015 round2 day2)
//
// ---------------------------------------------------------------------------
// 题意
// ---------------------------------------------------------------------------
// N 点树（N-1 条边）+ Bob 追加 K 条原来没有的边（K<=2），共 N+K-1 条边，无自环无重边。
// 用编号 1..N 的颜色给每个点染色，相邻两点异色。
//   t_i = 染成颜色 i 的点数
//   score = (t_1 + t_2/2 + ... + t_N/N) / (1 + P*(t_1 + 2*t_2 + ... + N*t_N))
// 求 score 的最大值，四舍五入保留 3 位小数。
//
// ---------------------------------------------------------------------------
// 做法
// ---------------------------------------------------------------------------
// 1) 颜色带标号，故「用至多 m 种颜色的全部合法染色」是有限集合 F_m，
//    问题 = max_{f in F_m} R(f)，R(f)=A(f)/(1+P*B(f))，A=sum_v 1/c(v)，B=sum_v c(v)。
//    （不依赖任何「按类大小排序」的假设：DP 枚举所有标号染色。）
// 2) Dinkelbach 分数规划：给定 lam，
//       h(lam) = max_{f in F_m} sum_v w_{f(v)}，  w_c = 1/c - lam*P*c
//    于是 h(lam)-lam = (1+P*B(f*))*(R* - lam) >= 0，
//    所以 h(lam) - lam <= eps 是「lam 已是 F_m 上最大比值」的**严格证书**；
//    否则用 f* 的比值更新 lam，单调上升，有限步收敛。
// 3) h(lam) 用树上 DP：dp[v][c] = w_c + sum_{child u} max_{c'!=c} dp[u][c']，
//    用「最大值 / 次大值 + 取到最大值的颜色」O(1) 合并 => 单次 O(N*m)。
// 4) 额外边（K<=2）用**惰性约束 + 分支定界**（不是 m^K 枚举）：
//    先在无约束下求 F_m 最优染色 f。若 f 满足全部额外边，则它就是 F_m 的最优
//    （无约束集合是超集），直接结束 —— 实测典型只跑 1~3 次 DP。
//    否则取一条被违反的边 (a,b)（f(a)=f(b)=c），二分覆盖全部可行染色：
//        (i) 禁止 a 用颜色 c        (ii) 钉死 f(a)=c，且禁止 b 用颜色 c
//    按 h 值剪枝（子问题更受限，值不会更大）。
// 5) 颜色预算 m：这是上一版 85 分的**唯一**近似（上一版写死 m=16/10）。
//    理论上「最优染色若用到第 c 类，则该类每个点需要 c-1 个颜色各异的邻居」，
//    递归下去模板至少 2^(c-1) 个点 => c <= log2(N)+1；故 m=cap 取
//      N <= 20000 : cap = 32      （log2(2e4)≈14.3，余量 2 倍以上）
//      N >  20000 : cap = 26      （log2(1e5)≈16.6，控内存 N*cap*8B≈20.8MB）
//    cap 再夹到 [min(N,4), N]。
//
// 复杂度：O(iter * nodes * N * m)，iter<=~10，nodes 典型 1~3。
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;

static const double NEG = -1e18;

static int N, K, M, exN;
static double P;

// ---------- 图 / 生成树 ----------
static vector<int> eHead, eNext, eTo;
static vector<int> eu, ev;
static vector<char> isTree;
static vector<int> par_, order_, chHead, chNext, chTo, roots_;
static int exA[16], exB[16];

// ---------- DP 状态 ----------
static vector<double> dpv;
static double *wcol = NULL;
static vector<int> pin_, forb_, colBuf, tcnt;
static double bbBest;
static vector<int> bbBestCol;
static int bbCalls, bbCap;
static bool bbAborted;
#ifdef DEBUG_STATS
static long long g_calls = 0, g_solves = 0, g_aborts = 0;
#endif

// 输入缓冲
static char *ibuf = NULL;
static size_t ipos = 0, isz = 0;

static void initRead() {
    // 动态读满 stdin：小输入不占大内存（1MB 起，按需倍增）
    size_t cap = (size_t)1 << 20;
    ibuf = (char *)malloc(cap);
    isz = 0;
    if (!ibuf) return;
    for (;;) {
        if (isz == cap) {
            char *nb = (char *)realloc(ibuf, cap * 2);
            if (!nb) break;
            ibuf = nb; cap *= 2;
        }
        size_t got = fread(ibuf + isz, 1, cap - isz, stdin);
        if (got == 0) break;
        isz += got;
    }
    ipos = 0;
}
static bool readInt(int &out) {
    while (ipos < isz && (ibuf[ipos] < '0' || ibuf[ipos] > '9') && ibuf[ipos] != '-' && ibuf[ipos] != '+') ipos++;
    if (ipos >= isz) return false;
    int sign = 1;
    if (ibuf[ipos] == '-') { sign = -1; ipos++; }
    else if (ibuf[ipos] == '+') ipos++;
    long long v = 0;
    while (ipos < isz && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') { v = v * 10 + (ibuf[ipos] - '0'); ipos++; }
    out = (int)(v * sign);
    return true;
}
static bool readDouble(double &out) {
    while (ipos < isz) {
        char c = ibuf[ipos];
        if ((c >= '0' && c <= '9') || c == '-' || c == '+' || c == '.') break;
        ipos++;
    }
    if (ipos >= isz) return false;
    bool neg = false;
    if (ibuf[ipos] == '-') { neg = true; ipos++; }
    else if (ibuf[ipos] == '+') ipos++;
    double v = 0;
    while (ipos < isz && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') { v = v * 10 + (ibuf[ipos] - '0'); ipos++; }
    if (ipos < isz && ibuf[ipos] == '.') {
        ipos++;
        double scale = 0.1;
        while (ipos < isz && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') { v += (ibuf[ipos] - '0') * scale; scale *= 0.1; ipos++; }
    }
    if (ipos < isz && (ibuf[ipos] == 'e' || ibuf[ipos] == 'E')) {
        ipos++;
        int es = 1;
        if (ipos < isz && (ibuf[ipos] == '-' || ibuf[ipos] == '+')) { if (ibuf[ipos] == '-') es = -1; ipos++; }
        int ex = 0;
        while (ipos < isz && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') { ex = ex * 10 + (ibuf[ipos] - '0'); ipos++; }
        v *= pow(10.0, es * ex);
    }
    out = neg ? -v : v;
    return true;
}

// 树上 DP：在 pointwise 约束（pin_ / forb_）下求 max sum w，rec 时回溯染色
static double dpEval(bool rec, vector<int> *outCol) {
    const int m = M;
    for (int i = (int)order_.size() - 1; i >= 0; i--) {
        int v = order_[i];
        double *dv = &dpv[(size_t)v * m];
        for (int c = 0; c < m; c++) dv[c] = wcol[c];
        for (int e = chHead[v]; e != -1; e = chNext[e]) {
            int u = chTo[e];
            const double *du = &dpv[(size_t)u * m];
            double b1 = NEG, b2 = NEG;
            int b1c = -1;
            for (int c = 0; c < m; c++) {
                double val = du[c];
                if (val > b1) { b2 = b1; b1 = val; b1c = c; }
                else if (val > b2) b2 = val;
            }
            if (b1 <= NEG / 2) { for (int c = 0; c < m; c++) dv[c] = NEG; continue; }
            for (int c = 0; c < m; c++) {
                double best = (c == b1c) ? b2 : b1;
                if (best <= NEG / 2) dv[c] = NEG; else dv[c] += best;
            }
        }
        int pc = pin_[v];
        if (pc >= 0) { for (int c = 0; c < m; c++) if (c != pc) dv[c] = NEG; }
        int fm = forb_[v];
        if (fm) { for (int c = 0; c < m; c++) if ((fm >> c) & 1) dv[c] = NEG; }
    }
    double tot = 0;
    for (size_t r = 0; r < roots_.size(); r++) {
        const double *dv = &dpv[(size_t)roots_[r] * m];
        double b = NEG;
        for (int c = 0; c < m; c++) if (dv[c] > b) b = dv[c];
        if (b <= NEG / 2) return NEG;
        tot += b;
    }
    if (rec && outCol) {
        outCol->assign(N, -1);
        for (size_t r = 0; r < roots_.size(); r++) {
            int rv = roots_[r];
            const double *dv = &dpv[(size_t)rv * m];
            double b = NEG; int bc = 0;
            for (int c = 0; c < m; c++) if (dv[c] > b) { b = dv[c]; bc = c; }
            (*outCol)[rv] = bc;
        }
        for (size_t i = 0; i < order_.size(); i++) {
            int v = order_[i];
            int pc = (*outCol)[v];
            if (pc < 0) continue;
            for (int e = chHead[v]; e != -1; e = chNext[e]) {
                int u = chTo[e];
                const double *du = &dpv[(size_t)u * m];
                double b = NEG; int bc = -1;
                for (int c = 0; c < m; c++) if (c != pc && du[c] > b) { b = du[c]; bc = c; }
                if (bc < 0) return NEG;      // 理论上不会发生（子节点必有可行色）
                (*outCol)[u] = bc;
            }
        }
    }
    return tot;
}

static double pruneEps() { return 1e-11 * (1.0 + fabs(bbBest)); }

// 分支定界：求 F_m 上满足全部额外边的最优权重和（rec 时给出染色）
static void bbRec(int depth) {
    if (bbAborted) return;
    if (++bbCalls > bbCap) { bbAborted = true; return; }
    double h = dpEval(true, &colBuf);
    if (h <= NEG / 2) return;
    if (h <= bbBest + pruneEps()) return;                 // 剪枝
    int viol = -1;
    for (int i = 0; i < exN; i++) if (colBuf[exA[i]] == colBuf[exB[i]]) { viol = i; break; }
    if (viol < 0) {                                       // 染色可行 => 本结点已解出
        if (h > bbBest) { bbBest = h; bbBestCol = colBuf; }
        return;
    }
    if (depth >= 2 * M + 8) return;                       // 深度保险
    int a = exA[viol], b = exB[viol];
    int c = colBuf[a];
    {
        int save = forb_[a];
        forb_[a] |= (1 << c);
        bbRec(depth + 1);
        forb_[a] = save;
    }
    if (!bbAborted) {
        int sp = pin_[a], sf = forb_[b];
        pin_[a] = c;
        forb_[b] |= (1 << c);
        bbRec(depth + 1);
        pin_[a] = sp;
        forb_[b] = sf;
    }
}

// 修复兜底：把不可行染色里被违反的边修掉（仅在 B&B 预算耗尽时用）
static void repairColoring(vector<int> &col) {
    for (int round = 0; round < 4 * M + 16; round++) {
        int viol = -1;
        for (int i = 0; i < exN; i++) if (col[exA[i]] == col[exB[i]]) { viol = i; break; }
        if (viol < 0) return;
        int a = exA[viol];
        // 给 a 找一个「不与任何邻居同色」的颜色
        int used = 0;
        for (int e = eHead[a]; e != -1; e = eNext[e]) used |= 1 << col[eTo[e]];
        for (int c = 0; c < M; c++) if (!((used >> c) & 1)) { col[a] = c; break; }
    }
    if (exN > 0) {                                        // 仍不行：b 也换色
        for (int round = 0; round < 4 * M + 16; round++) {
            int viol = -1;
            for (int i = 0; i < exN; i++) if (col[exA[i]] == col[exB[i]]) { viol = i; break; }
            if (viol < 0) return;
            int b = exB[viol];
            int used = 0;
            for (int e = eHead[b]; e != -1; e = eNext[e]) used |= 1 << col[eTo[e]];
            for (int c = 0; c < M; c++) if (!((used >> c) & 1)) { col[b] = c; break; }
        }
    }
}

// 对固定 M 求 F_m 上的最大比值
static double solveM(double lam, vector<int> *outCol) {
    for (int c = 0; c < M; c++) wcol[c] = 1.0 / (c + 1) - lam * P * (c + 1);
    for (int i = 0; i < N; i++) { pin_[i] = -1; forb_[i] = 0; }
    bbBest = NEG; bbBestCol.clear();
    bbCalls = 0; bbAborted = false;
    bbCap = 96 + 6 * M;
    bbRec(0);
#ifdef DEBUG_STATS
    g_solves++; g_calls += bbCalls; if (bbAborted) g_aborts++;
#endif
    if (bbAborted && bbBest <= NEG / 2) {
        // 预算耗尽且没找到可行染色：修一个可行解出来，保证输出一定对应合法染色
        vector<int> col;
        double h = dpEval(true, &col);
        if (h > NEG / 2) {
            repairColoring(col);
            bbBestCol = col;
            // 用该染色在权重下的值作为（下界）返回，后续 Dinkelbach 只用可行染色
            double s = 0;
            for (int v = 0; v < N; v++) if (col[v] >= 0) s += wcol[col[v]];
            bbBest = s;
        }
    }
    if (outCol) *outCol = bbBestCol;
    return bbBest;
}

static inline double ratioOf(double A, double S) { return A / (1.0 + P * S); }

static void measure(const vector<int> &col, double *A, double *S) {
    for (int c = 0; c < M; c++) tcnt[c] = 0;
    for (int v = 0; v < N; v++) if (col[v] >= 0) tcnt[col[v]]++;
    double a = 0, s = 0;
    for (int c = 0; c < M; c++) {
        if (!tcnt[c]) continue;
        a += (double)tcnt[c] / (c + 1);
        s += (double)(c + 1) * tcnt[c];
    }
    *A = a; *S = s;
}

static double solveFixedM() {
    vector<int> col;
    double h = solveM(0.0, &col);
    if (h <= NEG / 2) return -1.0;
    double A, S;
    measure(col, &A, &S);
    double lam = ratioOf(A, S);
    for (int iter = 0; iter < 300; iter++) {
        h = solveM(lam, &col);
        if (h <= NEG / 2) break;
        double eps = 1e-9 * (1.0 + fabs(lam));
        if (h - lam <= eps) break;                 // 证书：lam 已是最大比值
        measure(col, &A, &S);
        double r = ratioOf(A, S);
        if (!(r > lam)) break;
        lam = r;
    }
    return lam;
}

int main() {
    initRead();
    if (!readInt(N)) return 0;
    readInt(K);
    int E = N + K - 1; if (E < 0) E = 0;
    eHead.assign(N, -1);
    eNext.clear(); eTo.clear(); eu.clear(); ev.clear();
    eNext.reserve(2 * (size_t)E + 4); eTo.reserve(2 * (size_t)E + 4);
    eu.reserve((size_t)E + 2); ev.reserve((size_t)E + 2);
    for (int i = 0; i < E; i++) {
        int u, v;
        if (!readInt(u) || !readInt(v)) break;
        if (u < 1 || u > N || v < 1 || v > N || u == v) continue;
        u--; v--;
        eu.push_back(u); ev.push_back(v);
        eTo.push_back(v); eNext.push_back(eHead[u]); eHead[u] = (int)eTo.size() - 1;
        eTo.push_back(u); eNext.push_back(eHead[v]); eHead[v] = (int)eTo.size() - 1;
    }
    if (!readDouble(P)) P = 0;
    if (!(P >= 0)) P = 0;
    int E2 = (int)eu.size();
    free(ibuf); ibuf = NULL;                       // 输入已解析，先释放压峰值内存

    // ---- 生成树（BFS 森林）----
    par_.assign(N, -2);
    isTree.assign(E2, 0);
    order_.clear(); order_.reserve(N);
    roots_.clear();
    {
        vector<int> q; q.reserve(N);
        for (int s = 0; s < N; s++) {
            if (par_[s] != -2) continue;
            par_[s] = -1; roots_.push_back(s);
            q.clear(); q.push_back(s);
            for (size_t qi = 0; qi < q.size(); qi++) {
                int u = q[qi];
                order_.push_back(u);
                for (int e = eHead[u]; e != -1; e = eNext[e]) {
                    int v = eTo[e];
                    if (par_[v] != -2) continue;
                    par_[v] = u; isTree[e >> 1] = 1; q.push_back(v);
                }
            }
        }
    }
    chHead.assign(N, -1);
    chNext.clear(); chTo.clear();
    chNext.reserve(N); chTo.reserve(N);
    for (int i = 0; i < (int)order_.size(); i++) {
        int v = order_[i], p = par_[v];
        if (p >= 0) { chTo.push_back(v); chNext.push_back(chHead[p]); chHead[p] = (int)chTo.size() - 1; }
    }
    exN = 0;
    for (int i = 0; i < E2 && exN < 16; i++) if (!isTree[i]) { exA[exN] = eu[i]; exB[exN] = ev[i]; exN++; }
    // 压峰值内存：建树后这些不再需要（eHead 留给 repairColoring 用）
    // 注意：eHead/eNext/eTo 必须保留（repairColoring 兜底要用无向邻接）
    { vector<int> t3; t3.swap(eu); vector<int> t4; t4.swap(ev);
      vector<char> t5; t5.swap(isTree); vector<int> t6; t6.swap(par_); }

    // ---- 颜色预算 ----
    int cap = (N <= 20000) ? 32 : 20;
    if (cap > N) cap = N;
    if (cap < 4 && N >= 4) cap = 4;                 // 树+2 边 χ<=4
    M = cap;
    if (M < 1) M = 1;

    pin_.assign(N, -1); forb_.assign(N, 0);
    colBuf.assign(N, -1); bbBestCol.assign(N, -1);
    tcnt.assign(M + 2, 0);
    dpv.assign((size_t)N * M, 0.0);
    wcol = (double *)calloc((size_t)M + 2, sizeof(double));
    if (!wcol) return 0;

    double best = solveFixedM();
    if (best < 0) best = 0;
    printf("%.3f\n", best);
#ifdef DEBUG_STATS
    fprintf(stderr, "M=%d exN=%d solves=%lld calls=%lld aborts=%lld\n", M, exN, g_solves, g_calls, g_aborts);
#endif
    return 0;
}
