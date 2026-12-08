// UOJ #630 【统一省选2021 A卷】支配
// 提交形态：附件只有 ex_dominator1..3.in / .ans（无 xxx.h + grader.cpp）
//           => 标准 IO，必须自带 main（不是函数式/交互式）。
//
// 题意：有向图 G（1 出发可达所有点，无重边无自环）。q 次互相独立询问，每次"加入"一条边 s->t，
//       问有多少个顶点的受支配集 D_v 发生变化。加边只会让 D_v 变小。
//
// 做法：
//   1) 以 1 为根求支配树 D（Lengauer-Tarjan）。D_v = D 上 v 的祖先链（含 v 自身）。
//   2) 固定询问 (s,t)，令 p(v)=v 在 D 上的父亲，z_v=LCA_D(s,v)。则
//        D_v 变化  <=>  v 从 t 可达，且存在某个 u 满足
//            u 是 v 的真祖先 且 dep(u) > dep(z_v)  （u 不是 s 的祖先 => u 不在 D_s 中），
//            u != t，
//            并且存在一条 t->v 的路径不经过 u。
//      "存在 t->v 路径不过 u" <=> u 不是 v 在以 t 为根的支配树 D^(t) 中的祖先。
//   3) 每询问以 t 为根再跑一次 LT 得到 D^(t)（只处理 t 可达部分），用 dfn 区间 O(1) 判祖先。
//
// 复杂度：单次询问 O(|R(t)| + E(R(t)) + n + Σ链长)，最坏 O(n + m + n·d)，d 为 D 的深度。
//   总计 O((n+m) + q·(n+m)) 量级；n<=3000, m<=2n, q<=2e4。

#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <vector>
using namespace std;

static const int MAXN = 3005;
static const int MAXM = 16005;
static const int MAXQ = 20005;

static int n, m, qn;
static vector<int> g1[MAXN], rg1[MAXN];     // 原图正/反向边
static int qs_[MAXQ], qt_[MAXQ];

// ------------------------- Lengauer-Tarjan -------------------------
static int dfn[MAXN], pos_[MAXN], tpar[MAXN], sdom[MAXN], idom_[MAXN], bst[MAXN], fa_[MAXN];
static int tsz[MAXN];                        // D^(root) 的子树大小
static int bucketHead[MAXN], bucketNext[MAXN];
static int stkU[MAXN], stkE[MAXN];
static int visMark[MAXN], visCnt;
static int timerN;

static int find_(int u) {
    if (u == fa_[u]) return u;
    int v = find_(fa_[u]);
    if (dfn[sdom[bst[fa_[u]]]] < dfn[sdom[bst[u]]]) bst[u] = bst[fa_[u]];
    return fa_[u] = v;
}

// 以 root 为根跑 LT：idom_[v]（root 记 0）、dfn（不可达为 0）、tsz（D^root 子树大小）
static void lengauerTarjan(int root) {
    // 只重置上一轮真正访问过的点，避免每询问 O(n) 清零
    for (int i = 0; i < visCnt; i++) {
        int v = visMark[i];
        dfn[v] = 0; sdom[v] = v; bst[v] = v; fa_[v] = v;
        tpar[v] = 0; idom_[v] = 0; tsz[v] = 1; bucketHead[v] = -1;
    }
    visCnt = 0;
    timerN = 0;

    // 迭代 DFS 求 dfn 序
    int top = 0;
    stkU[0] = root; stkE[0] = 0;
    dfn[root] = ++timerN; pos_[timerN] = root; tpar[root] = 0; tsz[root] = 1;
    visMark[visCnt++] = root;
    while (top >= 0) {
        int u = stkU[top];
        if (stkE[top] < (int)g1[u].size()) {
            int v = g1[u][stkE[top]++];
            if (!dfn[v]) {
                dfn[v] = ++timerN; pos_[timerN] = v; tpar[v] = u; tsz[v] = 1;
                visMark[visCnt++] = v;
                top++; stkU[top] = v; stkE[top] = 0;
            }
        } else top--;
    }

    // 半支配点 + idom
    for (int i = timerN; i >= 2; i--) {
        int v = pos_[i];
        for (int k = 0; k < (int)rg1[v].size(); k++) {
            int u = rg1[v][k];
            if (!dfn[u]) continue;
            find_(u);
            if (dfn[sdom[bst[u]]] < dfn[sdom[v]]) sdom[v] = sdom[bst[u]];
        }
        bucketNext[v] = bucketHead[sdom[v]]; bucketHead[sdom[v]] = v;
        fa_[v] = tpar[v];
        int pv = tpar[v];
        for (int w = bucketHead[pv]; w != -1; w = bucketNext[w]) {
            find_(w);
            idom_[w] = (sdom[bst[w]] == sdom[w]) ? pv : bst[w];
        }
        bucketHead[pv] = -1;
    }
    for (int i = 2; i <= timerN; i++) {
        int v = pos_[i];
        if (idom_[v] != sdom[v]) idom_[v] = idom_[idom_[v]];
    }
    idom_[root] = 0;
    // D^root 子树大小（dfn 为 preorder）
    for (int i = timerN; i >= 2; i--) {
        int v = pos_[i];
        tsz[tpar[v]] += tsz[v];
    }
}

// --------------------- 以 1 为根的支配树 D 上的结构 ---------------------
static int parD[MAXN], depD[MAXN];
static vector<int> chD[MAXN];
static int chStart[MAXN+1], chList[MAXN];
static int markS[MAXN], markSList[MAXN];
static int bestMark[MAXN];
static int dStkU[MAXN], dStkC[MAXN];
static int dOrder[MAXN], dCnt;      // D 的 preorder（父亲先于儿子）
static int hUnreach[MAXN];          // 每询问：v 的最深"t 不可达"真祖先（无则 0）

int main() {
    if (scanf("%d %d %d", &n, &m, &qn) != 3) return 0;
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        g1[a].push_back(b);
        rg1[b].push_back(a);
    }
    for (int i = 0; i < qn; i++) scanf("%d %d", &qs_[i], &qt_[i]);

    // 1) 原图以 1 为根的支配树
    for (int i = 1; i <= n; i++) { bucketHead[i] = -1; sdom[i] = i; bst[i] = i; fa_[i] = i; tsz[i] = 1; }
    lengauerTarjan(1);
    parD[1] = 0; depD[1] = 0;
    for (int i = 2; i <= n; i++) { parD[i] = idom_[i]; depD[i] = depD[parD[i]] + 1; chD[parD[i]].push_back(i); }
    // D 的 preorder（父亲一定先出现）
    {   // CSR: 便于快速遍历 D 的儿子
        int acc = 0;
        chStart[1] = 0;
        for (int i = 1; i <= n; i++) { acc += (int)chD[i].size(); chStart[i + 1] = acc; }
        int ptr = 0;
        for (int i = 1; i <= n; i++) for (int k = 0; k < (int)chD[i].size(); k++) chList[ptr++] = chD[i][k];
    }
    dCnt = 0; dOrder[dCnt++] = 1;
    for (int i = 0; i < dCnt; i++) {
        int v = dOrder[i];
        for (int k = chStart[v]; k < chStart[v + 1]; k++) dOrder[dCnt++] = chList[k];
    }

    char *outBuf = (char *)malloc((size_t)qn * 12 + 32);
    int outLen = 0;

    for (int qi = 0; qi < qn; qi++) {
        int s = qs_[qi], t = qt_[qi];

        // 2a) 以 t 为根跑 LT => D^(t)，同时得到 t 的可达集合与子树区间
        lengauerTarjan(t);

        // 2b) 标记 s 在 D 上的祖先链，DFS 一遍 D 求每个点的最深被标记祖先 = LCA_D(s,v)
        int mcnt = 0;
        for (int x = s; x; x = parD[x]) { markS[x] = 1; markSList[mcnt++] = x; }
        int top = 0;
        dStkU[0] = 1; dStkC[0] = 1; top = 1;
        while (top > 0) {
            top--;
            int v = dStkU[top], cur = dStkC[top];
            int nv = markS[v] ? v : cur;
            bestMark[v] = nv;
            if (v == 1) hUnreach[v] = 0;
            else { int pv = parD[v]; hUnreach[v] = dfn[pv] ? hUnreach[pv] : pv; }
            for (int k = chStart[v]; k < chStart[v + 1]; k++) {
                dStkU[top] = chList[k]; dStkC[top] = nv; top++;
            }
        }
        for (int i = 0; i < mcnt; i++) markS[markSList[i]] = 0;

        // 2d) 统计发生变化的点
        long long ans = 0;
        for (int v = 2; v <= n; v++) {
            if (!dfn[v]) continue;                 // t 到不了 v => D_v 不变
            int dz = depD[bestMark[v]];
            int hu = hUnreach[v];
            if (hu && depD[hu] > dz) { ans++; continue; }   // 有不可达祖先 => 必变
            int u = parD[v];
            while (u && depD[u] > dz) {
                if (u != t) {
                    // u 不可达 t，或 u 不是 v 在 D^(t) 中的祖先 => 有 t->v 路径绕过 u
                    int du = dfn[u], dv = dfn[v];
                    if (du == 0 || !(du <= dv && dv < du + tsz[u])) { ans++; break; }
                }
                u = parD[u];
            }
        }
        // 快速输出
        char tmp[16]; int tl = 0;
        if (ans == 0) tmp[tl++] = '0';
        else { while (ans > 0) { tmp[tl++] = char('0' + ans % 10); ans /= 10; } }
        while (tl > 0) outBuf[outLen++] = tmp[--tl];
        outBuf[outLen++] = '\n';
    }
    fwrite(outBuf, 1, (size_t)outLen, stdout);
    return 0;
}
