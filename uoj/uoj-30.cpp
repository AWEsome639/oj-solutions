// UOJ #30  Tourists
// 标准 IO（附件只有样例 .in/.out，无 xxx.h + grader.cpp）
//
// 题意：无向连通图，点权 w[]. A a b 询问“所有 a->b 的简单路径上最小点权的最小值”；
//       C a w 单点改权。
// 关键性质：图是一堆点双连通分量（block）串成的 block-cut tree。
//   1) 任一点 v 能出现在 a->b 的某条简单路径上 <=> v 所在的 block 在 block-cut tree 上
//      位于 a、b 的路径上（2-连通块内可绕行任意点：Menger 定理）。
//   2) 由此答案 = block-cut tree 上 a-b 路径的 min。
// 实现：Tarjan 求点双（边栈）建 block-cut 树（圆点 1..n，方点 n+1..T），
//      方权 = 其“儿子圆点”点权的最小值（排除父圆点，避免重复计算），
//      HLD + 迭代线段树。每个方点维护 multiset 支持 C 操作 O(log)。
//      查询时若 LCA 为方点，补上 LCA 的父圆点点权（块内可绕行该点）。
// 复杂度 O((n+m) + q log^2 T)，T <= n+m <= 2e5。

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <set>

using namespace std;

static const int MAXN = 100005;
static const int MAXM = 100005;
static const int MAXT = 200010;              // n + 块数 <= n + m
static const int MAXTA = 4 * MAXM + 10;      // 树边 <= 2*(m+B) <= 4m
static const int INF = 0x3f3f3f3f;

int n, m, q;
int wt[MAXN];

/* ---------- 原图（前向星） ---------- */
int ghead[MAXN], gnxt[2 * MAXM], gto[2 * MAXM], gcnt;
static inline void addG(int u, int v) { gto[gcnt] = v; gnxt[gcnt] = ghead[u]; ghead[u] = gcnt++; }

/* ---------- Tarjan 求点双 ---------- */
int dfn[MAXN], low[MAXN], tim_;
int pe[MAXN];                 // 父边（无向边编号 = 弧编号/2）
int it_[MAXN];                // 当前弧迭代器
int esu[2 * MAXM], esv[2 * MAXM], esp;   // 边栈
int mark[MAXN], mstamp;                  // 块内顶点去重

/* ---------- block-cut tree（前向星） ---------- */
int T;                                   // 总点数；圆点 1..n，方点 n+1..T
int thead_[MAXT], tnxt_[MAXTA], tto_[MAXTA], tcnt;
static inline void addT(int u, int v) {      // 双向
    tto_[tcnt] = v; tnxt_[tcnt] = thead_[u]; thead_[u] = tcnt++;
    tto_[tcnt] = u; tnxt_[tcnt] = thead_[v]; thead_[v] = tcnt++;
}

/* ---------- HLD / 线段树 ---------- */
int par_[MAXT], dep_[MAXT], szn[MAXT], heavy_[MAXT], top_[MAXT], pos_[MAXT], ord_[MAXT];
int bfsq[MAXT], order_[MAXT];

int seg[2 * 262145];
int sz2;

int val_[MAXT];
static multiset<int> msq[MAXT];

/* ---------- 快读 ---------- */
static char ibuf[1 << 22];
int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c < '0' || c > '9') { if (c == -1) return -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
static inline int readOp() {
    int c = gc();
    while (c != 'A' && c != 'C') { if (c == -1) return -1; c = gc(); }
    return c;
}

/* ---------- 迭代线段树 ---------- */
static inline void segSet(int p, int v) {
    int x = p + sz2;
    seg[x] = v;
    for (x >>= 1; x; x >>= 1) {
        int a = seg[x << 1], b = seg[x << 1 | 1];
        seg[x] = a < b ? a : b;
    }
}
static inline int segMin(int l, int r) {          // 闭区间
    int res = INF;
    l += sz2; r += sz2;
    while (l <= r) {
        if (l & 1) { if (seg[l] < res) res = seg[l]; l++; }
        if (!(r & 1)) { if (seg[r] < res) res = seg[r]; r--; }
        l >>= 1; r >>= 1;
    }
    return res;
}

/* ---------- 建 block-cut tree ---------- */
static void buildBC() {
    T = n;
    mstamp = 0;
    memset(mark, 0, sizeof(int) * (n + 1));
    for (int s = 1; s <= n; s++) {
        if (dfn[s]) continue;
        int sp2 = 0;
        int *vstk = bfsq;                        // 复用缓冲，此处仅 DFS 栈
        vstk[sp2++] = s;
        dfn[s] = low[s] = ++tim_;
        it_[s] = ghead[s];
        pe[s] = -1;
        while (sp2 > 0) {
            int v = vstk[sp2 - 1];
            int e = it_[v];
            if (e != -1) {
                it_[v] = gnxt[e];
                if ((e >> 1) == pe[v]) continue;
                int to = gto[e];
                if (!dfn[to]) {
                    esu[esp] = v; esv[esp] = to; esp++;
                    pe[to] = (e >> 1);
                    dfn[to] = low[to] = ++tim_;
                    it_[to] = ghead[to];
                    vstk[sp2++] = to;
                } else if (dfn[to] < dfn[v]) {
                    esu[esp] = v; esv[esp] = to; esp++;
                    if (dfn[to] < low[v]) low[v] = dfn[to];
                }
            } else {
                sp2--;
                if (sp2 > 0) {
                    int p = vstk[sp2 - 1];
                    if (low[v] < low[p]) low[p] = low[v];
                    if (low[v] >= dfn[p]) {
                        ++mstamp;
                        int sq = ++T;            // 新方点
                        while (esp > 0) {
                            int b = esv[--esp];
                            int a = esu[esp];
                            if (mark[a] != mstamp) { mark[a] = mstamp; addT(sq, a); }
                            if (mark[b] != mstamp) { mark[b] = mstamp; addT(sq, b); }
                            if (a == p && b == v) break;
                        }
                    }
                }
            }
        }
    }
}

int main() {
    n = readInt(); m = readInt(); q = readInt();
    if (n <= 0) return 0;
    for (int i = 1; i <= n; i++) wt[i] = readInt();
    gcnt = 0;
    for (int i = 0; i <= n; i++) ghead[i] = -1;
    for (int j = 0; j < m; j++) {
        int a = readInt(), b = readInt();
        addG(a, b); addG(b, a);                  // 成对加入 => 无向边编号 = 弧编号>>1
    }
    tcnt = 0;
    for (int i = 0; i <= MAXT - 1; i++) thead_[i] = -1;

    buildBC();

    /* BFS 定根（root = 1） */
    int qh = 0, qt = 0, on = 0;
    bfsq[qt++] = 1;
    par_[1] = 0; dep_[1] = 0;
    while (qh < qt) {
        int v = bfsq[qh++];
        order_[on++] = v;
        for (int e = thead_[v]; e != -1; e = tnxt_[e]) {
            int to = tto_[e];
            if (to == par_[v]) continue;
            par_[to] = v;
            dep_[to] = dep_[v] + 1;
            bfsq[qt++] = to;
        }
    }
    /* 逆序求 size / heavy */
    for (int i = on - 1; i >= 0; i--) {
        int v = order_[i];
        szn[v] = 1;
        heavy_[v] = 0;
        int best = 0;
        for (int e = thead_[v]; e != -1; e = tnxt_[e]) {
            int to = tto_[e];
            if (to == par_[v]) continue;
            szn[v] += szn[to];
            if (szn[to] > best) { best = szn[to]; heavy_[v] = to; }
        }
    }
    /* HLD（BFS 序保证父先于子） */
    int curpos = 0;
    for (int i = 0; i < on; i++) {
        int v = order_[i];
        if (v == 1 || heavy_[par_[v]] != v) {
            for (int u = v; u; u = heavy_[u]) {
                top_[u] = v;
                pos_[u] = curpos;
                ord_[curpos] = u;
                curpos++;
            }
        }
    }

    /* 方点初值：儿子圆点点权最小值 */
    for (int s = n + 1; s <= T; s++) {
        msq[s].clear();
        for (int e = thead_[s]; e != -1; e = tnxt_[e]) {
            int to = tto_[e];
            if (to == par_[s]) continue;
            msq[s].insert(wt[to]);               // 方点的邻居全是圆点
        }
        val_[s] = msq[s].empty() ? INF : *msq[s].begin();
    }

    /* 线段树建树 */
    sz2 = 1;
    while (sz2 < T) sz2 <<= 1;
    for (int i = 0; i < 2 * sz2; i++) seg[i] = INF;
    for (int v = 1; v <= T; v++) seg[sz2 + pos_[v]] = (v <= n ? wt[v] : val_[v]);
    for (int i = sz2 - 1; i >= 1; i--) {
        int a = seg[i << 1], b = seg[i << 1 | 1];
        seg[i] = a < b ? a : b;
    }

    for (int qi = 0; qi < q; qi++) {
        int op = readOp();
        int a = readInt(), b = readInt();
        if (op == 'C') {
            if (a < 1 || a > n) continue;
            int nw = b;
            int old = wt[a];
            if (old == nw) continue;
            wt[a] = nw;
            segSet(pos_[a], nw);
            int s = par_[a];
            if (s > n) {                          // a 的父是方点 => 改 a 在 msq[s] 里的那份
                multiset<int>::iterator ite = msq[s].find(old);
                if (ite != msq[s].end()) msq[s].erase(ite);
                msq[s].insert(nw);
                val_[s] = *msq[s].begin();
                segSet(pos_[s], val_[s]);
            }
        } else {
            int x = a, y = b;
            int res = INF;
            while (top_[x] != top_[y]) {
                if (dep_[top_[x]] < dep_[top_[y]]) { int t = x; x = y; y = t; }
                int tmp = segMin(pos_[top_[x]], pos_[x]);
                if (tmp < res) res = tmp;
                x = par_[top_[x]];
            }
            if (dep_[x] > dep_[y]) { int t = x; x = y; y = t; }
            int tmp = segMin(pos_[x], pos_[y]);
            if (tmp < res) res = tmp;
            if (x > n) {                          // LCA 是方点：块内可绕行其父圆点
                int pw = wt[par_[x]];
                if (pw < res) res = pw;
            }
            printf("%d\n", res);
        }
    }
    return 0;
}
