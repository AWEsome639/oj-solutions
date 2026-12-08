// UOJ #470 【ZJOI2019】语言
// 标准输出题（非交互、非 SPJ，uoj.ac/problem/470 无 checker/grader 附件需求）
//
// 题意：m 条树上路径，问有多少无序点对 (u,v) (u<v) 使得存在一条路径同时包含 u、v。
//
// 做法：
//   记 U_u = ∪_{i: u∈P_i} P_i（所有经过 u 的询问路径的点集之并）。
//   点对 (u,v) 合法 ⟺ v ∈ U_u。于是 answer = ( Σ_u |U_u| - n ) / 2
//   （u 自身必在 U_u 中，减去后即「有序的互异点对」，再除 2 变无序）。
//
//   U_u 正是以「经过 u 的所有路径的端点」为关键点的极小连通子树（虚树）。
//   经典结论（SDOI2015 寻宝游戏）：关键点按 dfs 序排为 p_1<...<p_k 时
//       边数 = Σ_i dep[p_i] - Σ_{i>=2} dep[ lca(p_{i-1},p_i) ] - dep[ lca(p_1..p_k) ]
//   且 lca(p_1..p_k) = lca(p_1, p_k)。|U_u| - 1 就等于这个边数。
//
//   关键点集合（多重集）的维护：对路径 (s,t)，l=lca(s,t)，端点 s 与端点 t 都要
//   「加到路径 (s,t) 经过的每个点上」。树上差分（子树求和方向）：
//       +s, +t 在 s 处； +s, +t 在 t 处； -s, -t 在 l 处； -s, -t 在 par(l) 处。
//   对每个点做子树求和（线段树合并），得到的多重集恰是「经过该点的所有路径的端点」。
//   线段树上维护 (最小 dfs 序, 最大 dfs 序, 上述 Σdep - Σdep[lca] 值)，合并 O(1) 个 LCA。
//
//   复杂度 O((n+m) log n)，LCA 用欧拉序 + ST 表做到 O(1)。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

typedef long long ll;

static const int MAXN = 100005;      // 点数上界
static const int LG   = 18;          // ceil(log2(2*MAXN))
static const int POOL = 14500000;    // 线段树结点池（<= 8m * (log2 n + 1)）

/* ------------------------- 快速输入 ------------------------- */
static char ibuf[1 << 23];
static int  ipos = 0;

static inline int readInt(void) {
    while (ibuf[ipos] < '0' || ibuf[ipos] > '9') {
        if (ibuf[ipos] == '\0') return 0;
        ++ipos;
    }
    int x = 0;
    while (ibuf[ipos] >= '0' && ibuf[ipos] <= '9') {
        x = x * 10 + (ibuf[ipos] - '0');
        ++ipos;
    }
    return x;
}

/* ------------------------- 树结构 ------------------------- */
static int head[MAXN], eto[MAXN << 1], enxt[MAXN << 1], ecnt = 0;

static inline void addEdge(int u, int v) {
    eto[++ecnt] = v; enxt[ecnt] = head[u]; head[u] = ecnt;
}

static int par[MAXN], dep[MAXN], tin[MAXN], rev[MAXN];

/* ------------------- LCA：欧拉序 + ST 表（O(1)） ------------------- */
static int eulerArr[MAXN << 1];      // 欧拉序上的点
static int firstOcc[MAXN];           // 点第一次出现在欧拉序的位置
static int lgTab[MAXN << 1];
static int stTab[LG][MAXN << 1];
static int eulerLen = 0;

static inline int lcaVertex(int u, int v) {
    if (u == v) return u;
    int l = firstOcc[u], r = firstOcc[v];
    if (l > r) { int tmp = l; l = r; r = tmp; }
    int k = lgTab[r - l + 1];
    int a = stTab[k][l];
    int b = stTab[k][r - (1 << k) + 1];
    return dep[a] < dep[b] ? a : b;
}

/* --------------------- 树上差分：待加的「点-端点-增量」 --------------------- */
struct Place {
    int pos;    // 差分位置（子树求和的下标点）
    int tok;    // 端点（关键点）
    int d;      // 增量
};

static Place pl[8 * MAXN];           // 每条路径最多 8 条
static int   pcnt = 0;

static bool cmpPlace(const Place &a, const Place &b) {
    if (a.pos != b.pos) return a.pos < b.pos;
    return a.tok < b.tok;
}

/* 合并去重后的差分表 + 每个点的区间（cBegin 为前缀边界，按 pos 有序） */
static int cTok[8 * MAXN], cDel[8 * MAXN];
static int cBegin[MAXN + 2];

/* --------------------------- 线段树合并 --------------------------- */
static int sLc[POOL], sRc[POOL], sMn[POOL], sMx[POOL], sVal[POOL];
static int poolCnt = 0;
static int treeRoot[MAXN];

static inline int nodeNew(void) {
    ++poolCnt;
    sLc[poolCnt] = 0; sRc[poolCnt] = 0;
    sMn[poolCnt] = 0; sMx[poolCnt] = 0; sVal[poolCnt] = 0;
    return poolCnt;
}

/* 由左右儿子重算当前结点；L,R 为当前区间，故叶子儿子可直接判定 */
static void pullUp(int rt, int L, int R) {
    int mid = (L + R) >> 1;
    int a = sLc[rt], b = sRc[rt];

    int mna = 0, mxa = 0, va = 0;
    bool ea = true;
    if (a) {
        if (L == mid) {                       /* a 是叶子 */
            if (sVal[a] > 0) { ea = false; mna = mxa = L; va = dep[rev[L]]; }
        } else {
            if (sMn[a]) { ea = false; mna = sMn[a]; mxa = sMx[a]; va = sVal[a]; }
        }
    }
    int mnb = 0, mxb = 0, vb = 0;
    bool eb = true;
    if (b) {
        if (mid + 1 == R) {                   /* b 是叶子 */
            if (sVal[b] > 0) { eb = false; mnb = mxb = R; vb = dep[rev[R]]; }
        } else {
            if (sMn[b]) { eb = false; mnb = sMn[b]; mxb = sMx[b]; vb = sVal[b]; }
        }
    }

    if (ea && eb) { sMn[rt] = 0; sMx[rt] = 0; sVal[rt] = 0; }
    else if (ea)  { sMn[rt] = mnb; sMx[rt] = mxb; sVal[rt] = vb; }
    else if (eb)  { sMn[rt] = mna; sMx[rt] = mxa; sVal[rt] = va; }
    else {
        sMn[rt] = mna;
        sMx[rt] = mxb;
        sVal[rt] = va + vb - dep[lcaVertex(rev[mxa], rev[mnb])];
    }
}

/* 单点加（叶子存的是「该关键点出现次数」，内部结点存 Σdep - Σdep[lca]） */
static void segUpdate(int &rt, int L, int R, int pos, int delta) {
    if (!rt) rt = nodeNew();
    if (L == R) {
        sVal[rt] += delta;
        if (sVal[rt] > 0) { sMn[rt] = L; sMx[rt] = L; }
        else              { sMn[rt] = 0; sMx[rt] = 0; }
        return;
    }
    int mid = (L + R) >> 1;
    if (pos <= mid) segUpdate(sLc[rt], L, mid, pos, delta);
    else            segUpdate(sRc[rt], mid + 1, R, pos, delta);
    pullUp(rt, L, R);
}

/* 线段树合并（破坏性，不新开结点） */
static int segMerge(int a, int b, int L, int R) {
    if (!a || !b) return a | b;
    if (L == R) {
        sVal[a] += sVal[b];
        if (sVal[a] > 0) { sMn[a] = L; sMx[a] = L; }
        else             { sMn[a] = 0; sMx[a] = 0; }
        return a;
    }
    int mid = (L + R) >> 1;
    sLc[a] = segMerge(sLc[a], sLc[b], L, mid);
    sRc[a] = segMerge(sRc[a], sRc[b], mid + 1, R);
    pullUp(a, L, R);
    return a;
}

/* ------------------------------ main ------------------------------ */
int main(void) {
    size_t got = fread(ibuf, 1, sizeof(ibuf) - 1, stdin);
    ibuf[got] = '\0';

    int n = readInt();
    int m = readInt();
    if (n <= 1) { printf("0\n"); return 0; }

    for (int i = 1; i < n; ++i) {
        int x = readInt(), y = readInt();
        addEdge(x, y);
        addEdge(y, x);
    }

    /* ---- 迭代 dfs：父、深度、dfs 序(preorder)、欧拉序 ---- */
    {
        static int stackV[MAXN];
        static int itEdge[MAXN];
        int timer = 0, top = 0;

        par[1] = 0; dep[1] = 0;
        tin[1] = ++timer; rev[timer] = 1;
        itEdge[1] = head[1];
        firstOcc[1] = eulerLen; eulerArr[eulerLen++] = 1;
        stackV[top++] = 1;

        while (top > 0) {
            int u = stackV[top - 1];
            int e = itEdge[u];
            if (e) {
                itEdge[u] = enxt[e];
                int v = eto[e];
                if (v == par[u]) continue;
                par[v] = u;
                dep[v] = dep[u] + 1;
                tin[v] = ++timer; rev[timer] = v;
                firstOcc[v] = eulerLen; eulerArr[eulerLen++] = v;
                itEdge[v] = head[v];
                stackV[top++] = v;
            } else {
                --top;
                if (top > 0) eulerArr[eulerLen++] = stackV[top - 1];
            }
        }
    }

    /* ---- ST 表 ---- */
    {
        lgTab[1] = 0;
        for (int i = 2; i <= eulerLen; ++i) lgTab[i] = lgTab[i >> 1] + 1;
        for (int i = 0; i < eulerLen; ++i) stTab[0][i] = eulerArr[i];
        for (int k = 1; k < LG; ++k) {
            int step = 1 << (k - 1);
            int lim = eulerLen - (1 << k) + 1;
            for (int i = 0; i < lim; ++i) {
                int a = stTab[k - 1][i];
                int b = stTab[k - 1][i + step];
                stTab[k][i] = (dep[a] < dep[b]) ? a : b;
            }
        }
    }

    /* ---- 读入路径，生成差分条目 ---- */
    for (int i = 0; i < m; ++i) {
        int s = readInt(), t = readInt();
        int l = lcaVertex(s, t);
        /* 端点 s、t 各自加到路径 (s,t) 上：标准树上差分 */
        pl[pcnt].pos = s; pl[pcnt].tok = s; pl[pcnt].d =  1; ++pcnt;
        pl[pcnt].pos = s; pl[pcnt].tok = t; pl[pcnt].d =  1; ++pcnt;
        pl[pcnt].pos = t; pl[pcnt].tok = s; pl[pcnt].d =  1; ++pcnt;
        pl[pcnt].pos = t; pl[pcnt].tok = t; pl[pcnt].d =  1; ++pcnt;
        pl[pcnt].pos = l; pl[pcnt].tok = s; pl[pcnt].d = -1; ++pcnt;
        pl[pcnt].pos = l; pl[pcnt].tok = t; pl[pcnt].d = -1; ++pcnt;
        if (par[l]) {
            pl[pcnt].pos = par[l]; pl[pcnt].tok = s; pl[pcnt].d = -1; ++pcnt;
            pl[pcnt].pos = par[l]; pl[pcnt].tok = t; pl[pcnt].d = -1; ++pcnt;
        }
    }

    /* ---- 排序 + 合并同类项（同一位置同一端点的增量相加，0 则丢弃） ---- */
    std::sort(pl, pl + pcnt, cmpPlace);
    {
        int k = 0;
        for (int i = 0; i < pcnt; ) {
            int j = i, sum = 0;
            while (j < pcnt && pl[j].pos == pl[i].pos && pl[j].tok == pl[i].tok) {
                sum += pl[j].d; ++j;
            }
            if (sum != 0) {
                pl[k].pos = pl[i].pos;
                pl[k].tok = pl[i].tok;
                pl[k].d   = sum;
                ++k;
            }
            i = j;
        }
        pcnt = k;
    }

    /* ---- 按位置分桶：pl[0..pcnt) 已按 pos 有序，取前缀边界 ---- */
    for (int i = 0; i <= n + 1; ++i) cBegin[i] = 0;
    for (int i = 0; i < pcnt; ++i) cBegin[pl[i].pos + 1] += 1;
    for (int i = 1; i <= n + 1; ++i) cBegin[i] += cBegin[i - 1];
    for (int i = 0; i < pcnt; ++i) { cTok[i] = pl[i].tok; cDel[i] = pl[i].d; }

    /* ---- 逆 dfs 序（= 保证儿子先于父亲处理）自底向上线段树合并 ---- */
    ll total = 0;
    for (int i = n; i >= 1; --i) {
        int u = rev[i];
        int rt = 0;
        for (int e = head[u]; e; e = enxt[e]) {
            int v = eto[e];
            if (v == par[u]) continue;
            rt = segMerge(rt, treeRoot[v], 1, n);
        }
        for (int j = cBegin[u]; j < cBegin[u + 1]; ++j)
            segUpdate(rt, 1, n, tin[cTok[j]], cDel[j]);
        if (rt && sMn[rt])
            total += (ll)sVal[rt] - dep[lcaVertex(rev[sMn[rt]], rev[sMx[rt]])];
        treeRoot[u] = rt;
    }

    printf("%lld\n", total >> 1);
    return 0;
}
