// UOJ #630 【统一省选2021 A卷】支配
// 提交形态：附件只有 ex_dominator1..3.in / .ans（无 xxx.h + grader.cpp）=> 标准 IO，自带 main。
//
// 题意：有向图 G（1 可达所有点，无重边无自环）。q 次互相独立询问，每次"加入"一条边 s->t，
//       问有多少个顶点的受支配集 D_v 发生变化。
//
// ---------------- 视角（相对上一版的核心改动） ----------------
// 上一版：每次询问以 t 为根重跑一次 LT，再对每个 v 沿支配树扫描"u∈D_v\D_s 且 u 不在 D^(t) 中"，
//         复杂度 O(q·(n+m) + q·n·d)，最坏是 q·n·d 主导。
// 本版：把"每问重跑"和"沿链扫描"都消掉。
//
// (A) 判据化简（集合形状定理）
//     加边后 v 的新支配集 N_v = D_v ∩ (D_s ∪ X_v)，X_v = t 到 v 的（相对）支配点集。
//     于是 变更 <=> 存在 u∈D_v，depth(u) > depth(LCA_D(s,v))，且 u ∉ D_s、u ∉ X_v。
//     引理：{u ∈ D_v : u ∈ X_v} 是 D_v 上按深度的一段**后缀**。
//       证明：设 u∈X_v 且 u' 是 u 到 v 之间的 D 祖先。任一 t->v 路径 P 过 u，取 P 的 u->v 段，
//       若它绕过 u'，则对任意 1->u 路径 R，R+段 是 1->v 路径且绕过 u'，与 u'∈D_v 矛盾
//       ⇒ 每条 1->u 路径过 u' ⇒ u' 支配 u，而 u 支配 u'、u≠u' 与支配关系反对称矛盾。
//     所以 D_v \ X_v 是一段**前缀**，其最深点就是"最深的非 t-祖先 D 祖先"，记 M_v。
//     再用一次 LCA 反推：depth(LCA_D(s,v)) < M_v  <=>  a_v :=（v 的深度 M_v 的 D 祖先）∉ D_s。
//     => 一次询问 = 统计 v 使 a_v 不在 1->s 的 D 路径上 = 候选数 − Σ_{u∈path(1,s)} cnt[u]，
//        其中 cnt[u] 只与 t 有关（与 s 无关），在 D 上做一次前缀和即可 **O(1) 回答**。
//
// (B) 离线按 t 分组：q 条询问里 t 的取值最多 n 个 ⇒ LT 只跑 min(q,n) 次（上一版跑 q 次）。
//     同一 t 的询问共用同一棵 D^(t)：跑一次收缩到 R(t) 的 LT，再在 D^(t) 上 DFS 维护 t 路径，
//     每个 v 用"跳表（D 上 2^k 祖先）+ 是否在当前 t 路径上"二分出 M_v —— O(log n)/点，
//     最后 O(n) 前缀和。单 t 复杂度 O(n log n + m)，总复杂度 O(min(q,n)·(m + n log n) + q)。
//
// 复杂度：n<=3000, m<=2n, q<=2e4 ⇒ 3000·(6000+3000·12) + 2e4 ≈ 1.3e8 上界（实测见 uoj-630b.md）。

#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <algorithm>
using namespace std;

static const int MAXN = 3005;
static const int MAXQ = 20005;
static const int LOGN = 12;             // 2^12 = 4096 > 3000

static int n, m, qn;
static const int MAXM = 16005;
static int eu[MAXM], ev[MAXM];
static int outStart[MAXN + 1], outList[MAXM];   // 出边 CSR
static int inStart[MAXN + 1], inList[MAXM];     // 入边 CSR（LT 要用前驱）
static int qs[MAXQ], qt[MAXQ], qord[MAXQ], ansv[MAXQ];

// ------------------------- Lengauer-Tarjan（每次只清上一轮访问过的点） -------------------------
static int dfn[MAXN], posv[MAXN], tpar[MAXN], sdom[MAXN], idom_[MAXN], bst[MAXN], fa_[MAXN];
static int bucketHead[MAXN], bucketNext[MAXN];
static int stU[MAXN], stE[MAXN];
static int visited[MAXN], visCnt, timerN;

static int fnd(int u) {
    if (u == fa_[u]) return u;
    int v = fnd(fa_[u]);
    if (dfn[sdom[bst[fa_[u]]]] < dfn[sdom[bst[u]]]) bst[u] = bst[fa_[u]];
    return fa_[u] = v;
}

// 以 root 为根跑 LT：dfn（0=不可达）、idom_（root 记 0）、visited/visCnt
static void lt(int root) {
    for (int i = 0; i < visCnt; i++) {
        int v = visited[i];
        dfn[v] = 0; sdom[v] = v; bst[v] = v; fa_[v] = v;
        tpar[v] = 0; idom_[v] = 0; bucketHead[v] = -1;
    }
    visCnt = 0; timerN = 0;

    int top = 0;
    stU[0] = root; stE[0] = outStart[root];
    dfn[root] = ++timerN; posv[timerN] = root; tpar[root] = 0;
    visited[visCnt++] = root;
    while (top >= 0) {
        int u = stU[top];
        if (stE[top] < outStart[u + 1]) {
            int v = outList[stE[top]++];
            if (!dfn[v]) {
                dfn[v] = ++timerN; posv[timerN] = v; tpar[v] = u;
                visited[visCnt++] = v;
                top++; stU[top] = v; stE[top] = outStart[v];
            }
        } else top--;
    }

    for (int i = timerN; i >= 2; i--) {
        int v = posv[i];
        for (int k = inStart[v]; k < inStart[v + 1]; k++) {
            int u = inList[k];
            if (!dfn[u]) continue;
            fnd(u);
            if (dfn[sdom[bst[u]]] < dfn[sdom[v]]) sdom[v] = sdom[bst[u]];
        }
        bucketNext[v] = bucketHead[sdom[v]]; bucketHead[sdom[v]] = v;
        fa_[v] = tpar[v];
        int pv = tpar[v];
        for (int w = bucketHead[pv]; w != -1; w = bucketNext[w]) {
            fnd(w);
            idom_[w] = (sdom[bst[w]] == sdom[w]) ? pv : bst[w];
        }
        bucketHead[pv] = -1;
    }
    for (int i = 2; i <= timerN; i++) {
        int v = posv[i];
        if (idom_[v] != sdom[v]) idom_[v] = idom_[idom_[v]];
    }
    idom_[root] = 0;
}

// --------------------- 以 1 为根的支配树 D ---------------------
static int parD[MAXN], depD[MAXN];
static int up[LOGN][MAXN];              // D 上 2^k 祖先
static int chHead[MAXN], chNext[MAXN];
static int dOrder[MAXN], dCnt;          // D 的 preorder（父亲先于儿子）

// --------------------- 单次（按 t 分组后）用到的量 ---------------------
static int ltHead[MAXN], ltNext[MAXN];  // D^(t) 的儿子链
static char inStk[MAXN];                // 当前 D^(t) DFS 路径（= t 的支配点集 X_v）上的点
static int cntNode[MAXN], pre_[MAXN];

int main() {
    if (scanf("%d %d %d", &n, &m, &qn) != 3) return 0;
    for (int i = 0; i < m; i++) scanf("%d %d", &eu[i], &ev[i]);
    for (int i = 1; i <= n + 1; i++) { outStart[i] = 0; inStart[i] = 0; }
    for (int i = 0; i < m; i++) { outStart[eu[i] + 1]++; inStart[ev[i] + 1]++; }
    for (int i = 1; i <= n + 1; i++) { outStart[i] += outStart[i - 1]; inStart[i] += inStart[i - 1]; }
    {
        static int po[MAXN], pi_[MAXN];
        for (int i = 0; i <= n; i++) { po[i] = outStart[i]; pi_[i] = inStart[i]; }
        for (int i = 0; i < m; i++) { outList[po[eu[i]]++] = ev[i]; inList[pi_[ev[i]]++] = eu[i]; }
    }
    static char *hasEdge = (char *)calloc((size_t)(n + 1) * (n + 1), 1);
    for (int i = 0; i < qn; i++) scanf("%d %d", &qs[i], &qt[i]);
    for (int i = 0; i < m; i++) hasEdge[(size_t)eu[i] * (n + 1) + ev[i]] = 1;

    // 1) 原图以 1 为根的支配树 D
    for (int i = 1; i <= n; i++) { bucketHead[i] = -1; sdom[i] = i; bst[i] = i; fa_[i] = i; }
    lt(1);
    for (int i = 1; i <= n; i++) { chHead[i] = -1; parD[i] = 0; }
    for (int v = 2; v <= n; v++) { parD[v] = idom_[v]; chNext[v] = chHead[parD[v]]; chHead[parD[v]] = v; }
    depD[1] = 0; dCnt = 0; dOrder[dCnt++] = 1;
    for (int i = 0; i < dCnt; i++) {
        int v = dOrder[i];
        for (int c = chHead[v]; c != -1; c = chNext[c]) { depD[c] = depD[v] + 1; dOrder[dCnt++] = c; }
    }
    up[0][0] = 0;
    for (int v = 1; v <= n; v++) up[0][v] = parD[v];
    for (int b = 1; b < LOGN; b++) { up[b][0] = 0; for (int v = 1; v <= n; v++) up[b][v] = up[b - 1][up[b - 1][v]]; }
    pre_[0] = 0;

    // 2) 询问按 t 分组（t 的取值最多 n 个 => LT 最多跑 n 次）
    for (int i = 0; i < qn; i++) qord[i] = i;
    sort(qord, qord + qn, [](int a, int b) { return qt[a] < qt[b]; });

    char *outBuf = (char *)malloc((size_t)qn * 12 + 32);
    int outLen = 0;

    int gl = 0;
    while (gl < qn) {
        int t = qt[qord[gl]];
        int gr = gl;
        while (gr < qn && qt[qord[gr]] == t) gr++;

        // 2a) 只跑一次以 t 为根的 LT ⇒ D^(t)
        lt(t);

        // 2b) 清 cntNode（a_v 可能落在 R(t) 外，故按全量清，O(n)/组）
        for (int i = 1; i <= n; i++) cntNode[i] = 0;

        // 2b) D^(t) 儿子链
        for (int i = 0; i < visCnt; i++) ltHead[visited[i]] = -1;
        for (int i = 0; i < visCnt; i++) {
            int v = visited[i];
            if (idom_[v]) { ltNext[v] = ltHead[idom_[v]]; ltHead[idom_[v]] = v; }
        }

        // 2c) 在 D^(t) 上 DFS，维护"当前 t 路径"（= X_v），求 M_v ⇒ a_v
        long long total = 0;
        int stkTop = 0;
        stU[0] = t; stE[0] = ltHead[t]; inStk[t] = 1;
        {
            int v = t, pv = parD[v];
            if (!inStk[pv]) { if (pv) { cntNode[pv]++; total++; } }
            else {
                int cur = v;
                for (int b = LOGN - 1; b >= 0; b--) { int nx = up[b][cur]; if (nx && inStk[nx]) cur = nx; }
                if (depD[cur] > 0) { int a = parD[cur]; if (a) { cntNode[a]++; total++; } }
            }
        }
        while (stkTop >= 0) {
            int v = stU[stkTop];
            if (stE[stkTop] != -1) {
                int c = stE[stkTop]; stE[stkTop] = ltNext[c];
                inStk[c] = 1;
                int pv = parD[c], a = 0;
                if (!inStk[pv]) { a = pv; }
                else {
                    int cur = c;
                    for (int b = LOGN - 1; b >= 0; b--) { int nx = up[b][cur]; if (nx && inStk[nx]) cur = nx; }
                    if (depD[cur] > 0) a = parD[cur];
                }
                if (a) { cntNode[a]++; total++; }
                stkTop++; stU[stkTop] = c; stE[stkTop] = ltHead[c];
            } else {
                inStk[v] = 0; stkTop--;
            }
        }

        // 2d) D 上前缀和：pre_[v] = 1->v 路径上 cntNode 之和（O(n)）
        for (int i = 0; i < n; i++) {
            int v = dOrder[i];
            pre_[v] = cntNode[v] + (parD[v] ? pre_[parD[v]] : 0);
        }

        // 2e) O(1) 回答该 t 的所有询问
        for (int k = gl; k < gr; k++) {
            int idx = qord[k];
            long long ans = total - pre_[qs[idx]];
            if (qs[idx] == t || hasEdge[(size_t)qs[idx] * (n + 1) + t]) ans = 0;
            ansv[idx] = (int)ans;
        }

        gl = gr;
    }

    for (int i = 0; i < qn; i++) {
        int x = ansv[i], tl = 0;
        char tmp[16];
        if (x == 0) tmp[tl++] = '0';
        else { while (x > 0) { tmp[tl++] = char('0' + x % 10); x /= 10; } }
        while (tl > 0) outBuf[outLen++] = tmp[--tl];
        outBuf[outLen++] = '\n';
    }
    fwrite(outBuf, 1, (size_t)outLen, stdout);
    return 0;
}
