// LOJ 2050 「HNOI2016」树
// 大树 = 模板树的若干次"子树复制挂载"。把每次复制看成一个块（block）：
//   块 i 是模板树中以 x_i 为根的子树的一份拷贝，占用大树连续编号区间 [l_i, r_i]，
//   块内编号按模板树结点编号递增对应（即块内第 k 个结点 = subtree(x_i) 中第 k 小的编号）。
// 块之间组成一棵"块树"（块 i 挂在包含挂载点 to_i 的块下面）。
// 查询 (u,v)：定位所在块 -> 用块树 LCA 判断最近公共祖先落在哪个块里，
//   再用模板树上的 LCA/距离换算。距离用 d(u)+d(v)-2*d(lca)。
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
static const int LOG = 18;


/* ---------------- 快速读入 ---------------- */
static char *ibuf; static size_t ipos_ = 0, ilen_ = 0;
static inline int gc() {
    if (ipos_ == ilen_) { ilen_ = fread(ibuf, 1, 1 << 20, stdin); ipos_ = 0; if (!ilen_) return -1; }
    return ibuf[ipos_++];
}
static inline long long readInt() {
    int c = gc(); while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int sgn = 1; if (c == '-') { sgn = -1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sgn;
}

int N, M, Q;
vector<int> g[MAXN];
int par_[MAXN], dep_[MAXN], tin_[MAXN], tout_[MAXN], ordpre[MAXN];
int up_[LOG][MAXN];
int timer_ = 0;

/* ---------------- 可持久化线段树：preorder 区间 [l,r] 中的第 k 小结点编号 ---------------- */
static int pstL[MAXN * 19], pstR[MAXN * 19], pstC[MAXN * 19], pstTot = 0;
static int pstRoot[MAXN];

int pstInsert(int prev, int l, int r, int pos) {
    int cur = ++pstTot;
    pstC[cur] = pstC[prev] + 1;
    pstL[cur] = pstL[prev];
    pstR[cur] = pstR[prev];
    if (l == r) return cur;
    int mid = (l + r) >> 1;
    if (pos <= mid) pstL[cur] = pstInsert(pstL[prev], l, mid, pos);
    else            pstR[cur] = pstInsert(pstR[prev], mid + 1, r, pos);
    return cur;
}
// 在 preorder 位置 (pl..pr] 即 root[pr]-root[pl] 中找第 k 小
int pstKth(int ra, int rb, int l, int r, int k) {
    while (l != r) {
        int mid = (l + r) >> 1;
        int cl = pstC[pstL[rb]] - pstC[pstL[ra]];
        if (k <= cl) { ra = pstL[ra]; rb = pstL[rb]; r = mid; }
        else { k -= cl; ra = pstR[ra]; rb = pstR[rb]; l = mid + 1; }
    }
    return l;
}

int lcaT(int u, int v) {
    if (dep_[u] < dep_[v]) swap(u, v);
    int d = dep_[u] - dep_[v];
    for (int k = 0; k < LOG; k++) if (d >> k & 1) u = up_[k][u];
    if (u == v) return u;
    for (int k = LOG - 1; k >= 0; k--)
        if (up_[k][u] != up_[k][v]) { u = up_[k][u]; v = up_[k][v]; }
    return up_[0][u];
}
long long distT(int u, int v) {
    int w = lcaT(u, v);
    return (long long)dep_[u] + dep_[v] - 2LL * dep_[w];
}

/* ---------------- 块 ---------------- */
struct Block {
    int x;          // 模板树根
    long long l, r; // 大树编号区间
    int par;        // 父块
    int attachTmpl; // 挂载点对应的模板树结点（属于父块）
    long long droot; // 块根到大树根的距禈
    int bdep;       // 块树深度（块树边数）
};
vector<Block> blk;
int bup[LOG][MAXN];  // 块树倍增

int blockOf(long long u) { // 二分
    int lo = 0, hi = (int)blk.size() - 1;
    while (lo < hi) {
        int mid = (lo + hi + 1) >> 1;
        if (blk[mid].l <= u) lo = mid; else hi = mid - 1;
    }
    return lo;
}
int tmplOf(int b, long long u) { // 块 b 中大树编号 u 对应的模板树结点
    int k = (int)(u - blk[b].l) + 1;
    return pstKth(pstRoot[tin_[blk[b].x] - 1], pstRoot[tout_[blk[b].x]], 1, N, k);
}

int main() {
    ibuf = (char*)malloc(1 << 20);
    N = (int)readInt(); M = (int)readInt(); Q = (int)readInt();
    if (N == 0) return 0;
    for (int i = 0; i < N - 1; i++) {
        int a = (int)readInt(), b = (int)readInt();
        g[a].push_back(b); g[b].push_back(a);
    }
    // 迭代 DFS 求 preorder / depth / parent
    {
        static int stkU[MAXN], stkI[MAXN], sp = 0;
        par_[1] = 1; dep_[1] = 0;
        stkU[0] = 1; stkI[0] = 0; sp = 1;
        while (sp > 0) {
            int u = stkU[sp - 1];
            if (stkI[sp - 1] == 0) { tin_[u] = ++timer_; ordpre[timer_] = u; }
            bool pushed = false;
            while (stkI[sp - 1] < (int)g[u].size()) {
                int v = g[u][stkI[sp - 1]++];
                if (v == par_[u]) continue;
                par_[v] = u; dep_[v] = dep_[u] + 1;
                stkU[sp] = v; stkI[sp] = 0; sp++; pushed = true; break;
            }
            if (!pushed) { tout_[u] = timer_; sp--; }
        }
    }
    for (int i = 1; i <= N; i++) up_[0][i] = par_[i];
    for (int k = 1; k < LOG; k++)
        for (int i = 1; i <= N; i++) up_[k][i] = up_[k - 1][up_[k - 1][i]];

    for (int i = 1; i <= N; i++) pstRoot[i] = pstInsert(pstRoot[i - 1], 1, N, ordpre[i]);

    // 块 0 = 整棵模板树
    blk.reserve(M + 1);
    blk.push_back(Block{1, 1, N, -1, 1, 0, 0});
    long long cur = N;
    for (int i = 1; i <= M; i++) {
        int x = (int)readInt(); long long to = readInt();
        int pb = blockOf(to);
        int at = tmplOf(pb, to);
        long long sz = (long long)(tout_[x] - tin_[x] + 1);
        Block nb;
        nb.x = x; nb.l = cur + 1; nb.r = cur + sz; nb.par = pb;
        nb.attachTmpl = at; nb.bdep = blk[pb].bdep + 1;
        nb.droot = blk[pb].droot + distT(at, blk[pb].x) + 1;
        blk.push_back(nb);
        cur += sz;
    }
    for (int i = 0; i <= M; i++) bup[0][i] = (blk[i].par < 0 ? i : blk[i].par);
    for (int k = 1; k < LOG; k++)
        for (int i = 0; i <= M; i++) bup[k][i] = bup[k - 1][bup[k - 1][i]];

    auto lcaBlk = [&](int a, int b) {
        if (blk[a].bdep < blk[b].bdep) swap(a, b);
        int d = blk[a].bdep - blk[b].bdep;
        for (int k = 0; k < LOG; k++) if (d >> k & 1) a = bup[k][a];
        if (a == b) return a;
        for (int k = LOG - 1; k >= 0; k--)
            if (bup[k][a] != bup[k][b]) { a = bup[k][a]; b = bup[k][b]; }
        return bup[0][a];
    };
    auto jumpBlk = [&](int a, int steps) {
        for (int k = 0; k < LOG; k++) if (steps >> k & 1) a = bup[k][a];
        return a;
    };

    while (Q--) {
        long long u = readInt(), v = readInt();
        int bu = blockOf(u), bv = blockOf(v);
        int tu = tmplOf(bu, u), tv = tmplOf(bv, v);
        long long du = blk[bu].droot + distT(tu, blk[bu].x);
        long long dv = blk[bv].droot + distT(tv, blk[bv].x);
        long long dlca;
        if (bu == bv) {
            printf("%lld\n", distT(tu, tv));
            continue;
        }
        int w = lcaBlk(bu, bv);
        if (w == bu) {
            int cb = jumpBlk(bv, blk[bv].bdep - blk[bu].bdep - 1);
            int pt = blk[cb].attachTmpl;
            int lc = lcaT(tu, pt);
            dlca = blk[bu].droot + distT(lc, blk[bu].x);
        } else if (w == bv) {
            int cb = jumpBlk(bu, blk[bu].bdep - blk[bv].bdep - 1);
            int pt = blk[cb].attachTmpl;
            int lc = lcaT(tv, pt);
            dlca = blk[bv].droot + distT(lc, blk[bv].x);
        } else {
            int cbu = jumpBlk(bu, blk[bu].bdep - blk[w].bdep - 1);
            int cbv = jumpBlk(bv, blk[bv].bdep - blk[w].bdep - 1);
            int lc = lcaT(blk[cbu].attachTmpl, blk[cbv].attachTmpl);
            dlca = blk[w].droot + distT(lc, blk[w].x);
        }
        printf("%lld\n", du + dv - 2LL * dlca);
    }
    return 0;
}
