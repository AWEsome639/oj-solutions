// UOJ #462 新年的小黄鸭
//
// 题意：给一棵以 1 为根的有根树，给每个点选至多一个“重儿子”。对每个 i，
// 把 root->i 路径上的边按 重=0 / 轻=1 拼成 01 串，f 为该串按极大同色段求和：
//   全 1 段长度 l 记 l；全 0 段长度 l 记 ceil(log2 l)+1。
// 求 sum_{i=2..n} f(root->i) 的最小值。
//
// 关键推导（见 uoj-462.md）：
//   1) 每个轻边（父亲 p -> 儿子 c）对被经过的每条路径贡献 1，共 sz[c] 次。
//   2) 一条重链上是连续的重边段，长度 l 的代价为 ceil(log2 l)+1；对它按
//      ceil(log2 l) = #{j>=1 : l > 2^{j-1}} 展开后整条链求和会“望远镜”化成
//      只与链上第 1、2、3、5、9、17、... 个点（即位置 1 与 2^j+1）有关：
//         链代价 = sz[v_1] + sum_{j>=0, 2^j+1<=m} sz[v_{2^j+1}]
//      于是整题等价于：
//        答案 = sum_{u != root} sz[u] * [ (parent u, u) 是轻边 或 u 在链上位置 in S ]
//      其中 S = {1} U {2^j+1}.
//   3) 把重链一路延到叶子永不更劣（若本来停在 v，把它延长到某个儿子 c：
//      c 处的代价要么不变(位置被收费)要么从 sz[c] 变 0），故 w.l.o.g. 每条重链
//      都终止于叶子。于是
//        f[x] = min over 叶子 L in subtree(x) 的「x->L 这条链的代价」
//      x->L 链代价 = sum_{u 在链上 u!=L} (sum_{c 儿子, c 不在链上} (f[c]+sz[c]))
//                   + sum_{u 在链上, dist(x,u) in {1} U {2^j+1}} sz[u]
//   4) 实现：给每个点 u 向它的 (2^j+1) 级祖先（以及距离 1 的祖先）打标记，
//      共 O(n log n) 个。叶子按 dfs 序编号后，一个子树的叶子是连续区间。
//      按逆 dfs 序（后序）处理 x：先把「不含重儿子那条链」的代价加进各儿子
//      叶子区间，再把 x 的标记（sz[u]）加到 u 的叶子区间，此时线段树上
//      叶子 L 的值就是 x->L 的链代价，查询 [in[x], out[x]] 的最小值即 f[x]，
//      查完把标记撤掉。总复杂度 O(n log^2 n)。
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;

static int n;
static int head[MAXN], nxt[MAXN << 1], too[MAXN << 1], ecnt;

static inline void adde(int u, int v) {
    ++ecnt;
    too[ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

// ---------- 输入 ----------
static char ibuf[1 << 16];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) {
        fprintf(stderr, "UOJ462: unexpected EOF\n");
        abort();
    }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (x > 2000000000LL) {
            fprintf(stderr, "UOJ462: input value out of range\n");
            abort();
        }
        c = gc();
    }
    return (int)x;
}

// ---------- 树结构 ----------
static int par[MAXN];      // 父亲
static int order_[MAXN];   // dfs 先序
static int sz[MAXN];
static int chCnt[MAXN];  // 儿子个数

// 儿子用 CSR：childStart[x]..childStart[x]+childCnt[x]-1 -> sons[]
static int *childStart, *sons;

static int leafIdx[MAXN];  // 叶子编号(1..leafCnt)，非叶子为 0
static int inL[MAXN], outL[MAXN];  // 子树内叶子编号的 [min,max]
static int leafCnt = 0;

static int up_[17][MAXN];  // 2^k 级祖先

// 每个点的标记（它在哪些祖先处收费）：CSR
static int *markStart, *markNodes, markTotal = 0;

// ---------- 线段树：区间加，区间 min ----------
static long long *segMn, *segLz;
static int segN;  // 叶子数

static void segInit(int n_) {
    segN = n_;
    int cap = 4 * (segN + 2) + 8;
    segMn = (long long *)calloc(cap, sizeof(long long));
    segLz = (long long *)calloc(cap, sizeof(long long));
    if (!segMn || !segLz) {
        fprintf(stderr, "UOJ462: OOM segtree\n");
        abort();
    }
}
static inline void segPush(int x) {
    if (segLz[x]) {
        long long d = segLz[x];
        segMn[x << 1] += d;
        segLz[x << 1] += d;
        segMn[x << 1 | 1] += d;
        segLz[x << 1 | 1] += d;
        segLz[x] = 0;
    }
}
static void segAdd(int x, int l, int r, int ql, int qr, long long v) {
    if (ql <= l && r <= qr) {
        segMn[x] += v;
        segLz[x] += v;
        return;
    }
    segPush(x);
    int mid = (l + r) >> 1;
    if (ql <= mid) segAdd(x << 1, l, mid, ql, qr, v);
    if (qr > mid) segAdd(x << 1 | 1, mid + 1, r, ql, qr, v);
    segMn[x] = (segMn[x << 1] < segMn[x << 1 | 1] ? segMn[x << 1] : segMn[x << 1 | 1]);
}
static long long segMin(int x, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return segMn[x];
    segPush(x);
    int mid = (l + r) >> 1;
    if (qr <= mid) return segMin(x << 1, l, mid, ql, qr);
    if (ql > mid) return segMin(x << 1 | 1, mid + 1, r, ql, qr);
    long long a = segMin(x << 1, l, mid, ql, qr);
    long long b = segMin(x << 1 | 1, mid + 1, r, ql, qr);
    return a < b ? a : b;
}

static long long f[MAXN];

int main() {
    n = readInt();
    if (n <= 0) {
        fprintf(stderr, "UOJ462: bad n\n");
        abort();
    }
    if (n == 1) {
        printf("0\n");
        return 0;
    }
    for (int i = 0; i < n - 1; i++) {
        int u = readInt(), v = readInt();
        adde(u, v);
        adde(v, u);
    }

    // ---- 迭代 dfs 求先序 + 父亲 ----
    {
        int top = 0;
        int stack[MAXN];
        unsigned char *vis = (unsigned char *)calloc(n + 1, 1);
        if (!vis) {
            fprintf(stderr, "UOJ462: OOM vis\n");
            abort();
        }
        par[1] = 0;
        stack[top++] = 1;
        vis[1] = 1;
        int oc = 0;
        while (top) {
            int x = stack[--top];
            order_[oc++] = x;
            for (int e = head[x]; e; e = nxt[e]) {
                int v = too[e];
                if (vis[v]) continue;
                vis[v] = 1;
                par[v] = x;
                stack[top++] = v;
            }
        }
        if (oc != n) {
            fprintf(stderr, "UOJ462: graph not connected\n");
            abort();
        }
        free(vis);
    }

    // 逆先序 = 后序（儿子一定在父亲之后出现），用它算 sz
    for (int i = n - 1; i >= 0; i--) sz[order_[i]] = 1;
    for (int i = n - 1; i >= 0; i--) {
        int x = order_[i];
        if (par[x]) sz[par[x]] += sz[x];
    }

    // ---- 儿子 CSR ----
    childStart = (int *)calloc(n + 2, sizeof(int));
    sons = (int *)malloc(sizeof(int) * (n + 1));
    if (!childStart || !sons) {
        fprintf(stderr, "UOJ462: OOM children\n");
        abort();
    }
    for (int i = 1; i <= n; i++) chCnt[i] = 0;
    for (int i = 2; i <= n; i++) chCnt[par[i]]++;
    {
        int acc = 0;
        for (int i = 1; i <= n; i++) {
            childStart[i] = acc;
            acc += chCnt[i];
        }
        int *cur = (int *)malloc(sizeof(int) * (n + 2));
        if (!cur) {
            fprintf(stderr, "UOJ462: OOM cur\n");
            abort();
        }
        for (int i = 1; i <= n; i++) cur[i] = childStart[i];
        for (int i = 2; i <= n; i++) sons[cur[par[i]]++] = i;
        free(cur);
    }

    // ---- 叶子编号：按先序扫描（子树连续） ----
    for (int i = 1; i <= n; i++) leafIdx[i] = 0;
    leafCnt = 0;
    for (int i = 0; i < n; i++) {
        int x = order_[i];
        if (chCnt[x] == 0 && x != 1) leafIdx[x] = ++leafCnt;
    }
    if (leafCnt == 0) {
        fprintf(stderr, "UOJ462: no leaf\n");
        abort();
    }
    // inL/outL：逆先序由儿子推
    for (int i = n - 1; i >= 0; i--) {
        int x = order_[i];
        if (leafIdx[x]) {
            inL[x] = outL[x] = leafIdx[x];
        } else {
            int mn = INT_MAX, mx = -1;
            for (int k = childStart[x]; k < childStart[x] + chCnt[x]; k++) {
                int c = sons[k];
                if (inL[c] < mn) mn = inL[c];
                if (outL[c] > mx) mx = outL[c];
            }
            inL[x] = mn;
            outL[x] = mx;
        }
    }
    if (inL[1] != 1 || outL[1] != leafCnt) {
        fprintf(stderr, "UOJ462: internal error on leaf intervals\n");
        abort();
    }

    // ---- 倍增祖先 ----
    for (int i = 1; i <= n; i++) up_[0][i] = par[i];
    for (int k = 1; k < 17; k++)
        for (int i = 1; i <= n; i++) up_[k][i] = up_[k - 1][up_[k - 1][i]];

    // 距离 d 的祖先（d>=1），不存在返回 0
    // ---- 标记 CSR ----
    // 距离集合 D = {1} U {2^i+1, i=0..16}
    static const int DIST[18] = {1, 2, 3, 5, 9, 17, 33, 65, 129, 257, 513,
                                 1025, 2049, 4097, 8193, 16385, 32769, 65537};
    markStart = (int *)calloc(n + 2, sizeof(int));
    int *markTmp = (int *)malloc(sizeof(int) * (n + 1));
    if (!markStart || !markTmp) {
        fprintf(stderr, "UOJ462: OOM marks\n");
        abort();
    }
    // 先数每个祖先被标记几次
    for (int u = 2; u <= n; u++) {
        for (int t = 0; t < 18; t++) {
            int d = DIST[t];
            int a = u;
            int dd = d - 1;  // 先走 d-1 步到 (d-1) 级祖先，再取父亲 => 距离 d
            for (int k = 0; k < 17 && dd; k++) {
                if (dd >> k & 1) a = up_[k][a];
            }
            if (a == 0) break;  // 更远的祖先更不存在
            int anc = par[a];
            if (anc == 0) continue;
            markStart[anc]++;
        }
    }
    {
        int acc = 0;
        for (int i = 1; i <= n; i++) {
            int c = markStart[i];
            markStart[i] = acc;
            acc += c;
        }
        markTotal = acc;
        // 重新走一遍填
        int *cur = (int *)malloc(sizeof(int) * (n + 2));
        markNodes = (int *)malloc(sizeof(int) * (markTotal + 1));
        if (!cur || !markNodes) {
            fprintf(stderr, "UOJ462: OOM marks2\n");
            abort();
        }
        for (int i = 1; i <= n; i++) cur[i] = markStart[i];
        for (int u = 2; u <= n; u++) {
            for (int t = 0; t < 18; t++) {
                int d = DIST[t];
                int a = u;
                int dd = d - 1;
                for (int k = 0; k < 17 && dd; k++) {
                    if (dd >> k & 1) a = up_[k][a];
                }
                if (a == 0) break;
                int anc = par[a];
                if (anc == 0) continue;
                markNodes[cur[anc]++] = u;
            }
        }
        // 校验个数
        for (int i = 1; i <= n; i++)
            if (cur[i] != markStart[i] + 0) { /* 已由 acc 保证 */ }
        free(cur);
    }
    free(markTmp);

    // ---- 后序 DP ----
    segInit(leafCnt);
    for (int i = n - 1; i >= 0; i--) {
        int x = order_[i];
        long long sum = 0;
        int cs = childStart[x], ce = cs + chCnt[x];
        for (int k = cs; k < ce; k++) {
            int c = sons[k];
            sum += f[c] + (long long)sz[c];
        }
        for (int k = cs; k < ce; k++) {
            int c = sons[k];
            long long v = sum - f[c] - (long long)sz[c];
            segAdd(1, 1, leafCnt, inL[c], outL[c], v);
        }
        int ms = markStart[x], me = (x + 1 <= n ? markStart[x + 1] : markTotal);
        for (int k = ms; k < me; k++) {
            int u = markNodes[k];
            segAdd(1, 1, leafCnt, inL[u], outL[u], (long long)sz[u]);
        }
        f[x] = segMin(1, 1, leafCnt, inL[x], outL[x]);
        for (int k = ms; k < me; k++) {
            int u = markNodes[k];
            segAdd(1, 1, leafCnt, inL[u], outL[u], -(long long)sz[u]);
        }
        if (f[x] < 0) {
            fprintf(stderr, "UOJ462: negative dp at %d\n", x);
            abort();
        }
    }

    printf("%lld\n", f[1]);
    return 0;
}
