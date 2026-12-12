#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
static const long long NEG = -(1LL << 62);
static const long long POS = (1LL << 62);

static int N, M, R;
static int eHead[MAXN], eNext[MAXN * 2], eTo[MAXN * 2], eCnt;
static int par_[MAXN], dep_[MAXN], heavy_[MAXN], szTree[MAXN], head_[MAXN];

static int Lc[MAXN], Rc[MAXN], tsz[MAXN];
static unsigned prio[MAXN];
static long long val_[MAXN], tsum[MAXN], tmx[MAXN], tmn[MAXN], tadd[MAXN];
static bool trev[MAXN];
static int chainRoot[MAXN];

static unsigned rngState = 88172645u;
static inline unsigned rnd() {
    rngState ^= rngState << 13;
    rngState ^= rngState >> 17;
    rngState ^= rngState << 5;
    return rngState;
}

static inline void applyAdd(int x, long long w) {
    if (!x) return;
    val_[x] += w;
    tsum[x] += w * (long long)tsz[x];
    tmx[x] += w;
    tmn[x] += w;
    tadd[x] += w;
}

static inline void applyRev(int x) {
    if (!x) return;
    swap(Lc[x], Rc[x]);
    trev[x] = !trev[x];
}

static inline void pushup(int x) {
    int l = Lc[x], r = Rc[x];
    tsz[x] = tsz[l] + tsz[r] + 1;
    tsum[x] = tsum[l] + tsum[r] + val_[x];
    long long a = val_[x];
    if (l && tmx[l] > a) a = tmx[l];
    if (r && tmx[r] > a) a = tmx[r];
    tmx[x] = a;
    long long b = val_[x];
    if (l && tmn[l] < b) b = tmn[l];
    if (r && tmn[r] < b) b = tmn[r];
    tmn[x] = b;
}

static inline void pushdown(int x) {
    if (trev[x]) {
        applyRev(Lc[x]);
        applyRev(Rc[x]);
        trev[x] = false;
    }
    if (tadd[x]) {
        applyAdd(Lc[x], tadd[x]);
        applyAdd(Rc[x], tadd[x]);
        tadd[x] = 0;
    }
}

static void split(int x, int k, int &a, int &b) {
    if (!x) { a = b = 0; return; }
    pushdown(x);
    if (tsz[Lc[x]] >= k) {
        split(Lc[x], k, a, Lc[x]);
        b = x;
        pushup(b);
    } else {
        split(Rc[x], k - tsz[Lc[x]] - 1, Rc[x], b);
        a = x;
        pushup(a);
    }
}

static int mergeT(int a, int b) {
    if (!a || !b) return a ? a : b;
    if (prio[a] > prio[b]) {
        pushdown(a);
        Rc[a] = mergeT(Rc[a], b);
        pushup(a);
        return a;
    } else {
        pushdown(b);
        Lc[b] = mergeT(a, Lc[b]);
        pushup(b);
        return b;
    }
}

struct Chunk { int h, l, r, dir; };

static int lcaOf(int u, int v) {
    while (head_[u] != head_[v]) {
        if (dep_[head_[u]] >= dep_[head_[v]]) u = par_[head_[u]];
        else v = par_[head_[v]];
    }
    return dep_[u] < dep_[v] ? u : v;
}

static const int CHMAX = 128;

static Chunk cbuf[CHMAX];
static int cn;

static void decompose(int x, int y) {
    cn = 0;
    int L = lcaOf(x, y);
    int u = x;
    while (head_[u] != head_[L]) {
        cbuf[cn].h = head_[u]; cbuf[cn].l = 0; cbuf[cn].r = dep_[u] - dep_[head_[u]]; cbuf[cn].dir = -1;
        ++cn;
        u = par_[head_[u]];
    }
    if (u != L) {
        cbuf[cn].h = head_[L];
        cbuf[cn].l = dep_[L] - dep_[head_[L]] + 1;
        cbuf[cn].r = dep_[u] - dep_[head_[L]];
        cbuf[cn].dir = -1;
        ++cn;
    }
    cbuf[cn].h = head_[L];
    cbuf[cn].l = dep_[L] - dep_[head_[L]];
    cbuf[cn].r = cbuf[cn].l;
    cbuf[cn].dir = 1;
    ++cn;
    int yBase = cn;
    int v = y;
    while (head_[v] != head_[L]) {
        cbuf[cn].h = head_[v]; cbuf[cn].l = 0; cbuf[cn].r = dep_[v] - dep_[head_[v]]; cbuf[cn].dir = 1;
        ++cn;
        v = par_[head_[v]];
    }
    if (v != L) {
        cbuf[cn].h = head_[L];
        cbuf[cn].l = dep_[L] - dep_[head_[L]] + 1;
        cbuf[cn].r = dep_[v] - dep_[head_[L]];
        cbuf[cn].dir = 1;
        ++cn;
    }
    for (int i = yBase, j = cn - 1; i < j; i++, j--) {
        Chunk t = cbuf[i]; cbuf[i] = cbuf[j]; cbuf[j] = t;
    }
}

static char op[16];

/* range add on chain h, local positions [l, r] */
static void chainAdd(int h, int l, int r, long long w) {
    int a, b, c;
    split(chainRoot[h], r + 1, a, c);
    split(a, l, a, b);
    applyAdd(b, w);
    chainRoot[h] = mergeT(mergeT(a, b), c);
}

int main() {
    if (scanf("%d %d %d", &N, &M, &R) != 3) return 0;
    if (N <= 0) return 0;
    if (N >= MAXN) return 0;
    eCnt = 0;
    for (int i = 1; i <= N; i++) eHead[i] = 0;
    for (int i = 0; i + 1 < N; i++) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        ++eCnt; eTo[eCnt] = v; eNext[eCnt] = eHead[u]; eHead[u] = eCnt;
        ++eCnt; eTo[eCnt] = u; eNext[eCnt] = eHead[v]; eHead[v] = eCnt;
    }

    /* iterative DFS: parent, depth, order */
    static int stk[MAXN];
    static int order_[MAXN];
    int top = 0, cnt = 0;
    par_[1] = 0; dep_[1] = 0;
    stk[top++] = 1;
    while (top) {
        int u = stk[--top];
        order_[cnt++] = u;
        for (int e = eHead[u]; e; e = eNext[e]) {
            int v = eTo[e];
            if (v == par_[u]) continue;
            par_[v] = u;
            dep_[v] = dep_[u] + 1;
            stk[top++] = v;
        }
    }
    for (int i = 1; i <= N; i++) { szTree[i] = 1; heavy_[i] = 0; }
    for (int i = cnt - 1; i >= 0; i--) {
        int u = order_[i];
        int best = 0, bs = 0;
        for (int e = eHead[u]; e; e = eNext[e]) {
            int v = eTo[e];
            if (v == par_[u]) continue;
            szTree[u] += szTree[v];
            if (szTree[v] > bs) { bs = szTree[v]; best = v; }
        }
        heavy_[u] = best;
    }

    /* init treap node fields */
    for (int i = 1; i <= N; i++) {
        Lc[i] = Rc[i] = 0;
        tsz[i] = 1;
        prio[i] = rnd();
        val_[i] = 0; tsum[i] = 0; tmx[i] = 0; tmn[i] = 0; tadd[i] = 0;
        trev[i] = false;
    }
    tsz[0] = 0; tsum[0] = 0; tmx[0] = NEG; tmn[0] = POS;
    for (int i = 1; i <= N; i++) chainRoot[i] = 0;

    /* build one implicit treap per heavy chain */
    static int buf[MAXN];
    for (int h = 1; h <= N; h++) {
        if (h != 1 && heavy_[par_[h]] == h) continue; /* not a chain head */
        head_[h] = h;
        int len = 0;
        int u = h;
        while (u) {
            head_[u] = h;
            buf[len++] = u;
            u = heavy_[u];
        }
        int root = 0;
        for (int i = 0; i < len; i++) root = mergeT(root, buf[i]);
        chainRoot[h] = root;
    }

    static int piece[CHMAX], posL[CHMAX], chH[CHMAX], szSave[CHMAX];
    static long long keyv[CHMAX];
    static int ordv[CHMAX];

    for (int qi = 0; qi < M; qi++) {
        if (scanf("%15s", op) != 1) return 0;
        int x, y;
        if (scanf("%d %d", &x, &y) != 2) return 0;
        char c0 = op[0], c1 = op[1], c2 = op[2];
        if (c0 == 'S') {                              /* Sum */
            decompose(x, y);
            long long s = 0;
            for (int i = 0; i < cn; i++) {
                int h = cbuf[i].h, a, b, c;
                split(chainRoot[h], cbuf[i].r + 1, a, c);
                split(a, cbuf[i].l, a, b);
                s += tsum[b];
                chainRoot[h] = mergeT(mergeT(a, b), c);
            }
            printf("%lld\n", s);
        } else if (c0 == 'M' && c1 == 'a') {           /* Major */
            decompose(x, y);
            long long mv = NEG;
            for (int i = 0; i < cn; i++) {
                int h = cbuf[i].h, a, b, c;
                split(chainRoot[h], cbuf[i].r + 1, a, c);
                split(a, cbuf[i].l, a, b);
                if (b && tmx[b] > mv) mv = tmx[b];
                chainRoot[h] = mergeT(mergeT(a, b), c);
            }
            printf("%lld\n", mv);
        } else if (c0 == 'M' && c1 == 'i') {           /* Minor */
            decompose(x, y);
            long long mv = POS;
            for (int i = 0; i < cn; i++) {
                int h = cbuf[i].h, a, b, c;
                split(chainRoot[h], cbuf[i].r + 1, a, c);
                split(a, cbuf[i].l, a, b);
                if (b && tmn[b] < mv) mv = tmn[b];
                chainRoot[h] = mergeT(mergeT(a, b), c);
            }
            printf("%lld\n", mv);
        } else if (c0 == 'I' && c2 == 'v') {           /* Invert */
            decompose(x, y);
            int k = cn;
            for (int i = 0; i < k; i++) { posL[i] = cbuf[i].l; chH[i] = cbuf[i].h; }
            for (int i = 0; i < k; i++) keyv[i] = (long long)chH[i] * (N + 2) + posL[i];
            for (int i = 0; i < k; i++) ordv[i] = i;
            for (int i = 1; i < k; i++) {              /* insertion sort, k <= ~40 */
                int ii = ordv[i], j = i - 1;
                while (j >= 0 && keyv[ordv[j]] > keyv[ii]) { ordv[j + 1] = ordv[j]; --j; }
                ordv[j + 1] = ii;
            }
            for (int t = k - 1; t >= 0; t--) {         /* detach, per chain right to left */
                int i = ordv[t];
                int h = cbuf[i].h, l = cbuf[i].l, r = cbuf[i].r;
                int a, b, c;
                split(chainRoot[h], r + 1, a, c);
                split(a, l, a, b);
                chainRoot[h] = mergeT(a, c);
                if (cbuf[i].dir == -1) applyRev(b);
                piece[i] = b;
                szSave[i] = tsz[b];
            }
            int T = 0;
            for (int i = 0; i < k; i++) T = mergeT(T, piece[i]);
            applyRev(T);
            for (int i = 0; i < k; i++) {
                int headPiece = 0, rest = 0;
                split(T, szSave[i], headPiece, rest);
                T = rest;
                if (cbuf[i].dir == -1) applyRev(headPiece);
                piece[i] = headPiece;
            }
            for (int t = 0; t < k; t++) {              /* reinsert, per chain increasing l */
                int i = ordv[t];
                int h = chH[i], l = posL[i];
                int a, b;
                split(chainRoot[h], l, a, b);
                chainRoot[h] = mergeT(mergeT(a, piece[i]), b);
            }
        } else if (c0 == 'I') {                        /* Increase */
            long long w;
            if (scanf("%lld", &w) != 1) return 0;
            decompose(x, y);
            for (int i = 0; i < cn; i++)
                if (cbuf[i].l <= cbuf[i].r) chainAdd(cbuf[i].h, cbuf[i].l, cbuf[i].r, w);
        }
    }
    return 0;
}
