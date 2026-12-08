// UOJ #77 A+B Problem  (BZOJ 3218)
// n squares in a row, each coloured black/white.
//   black i -> +b_i ;  white i -> +w_i
//   i is "strange" iff  i is black AND exists j with 1<=j<i, l_i <= a_j <= r_i, j is white
//   a strange i subtracts p_i  (ONCE, not per j)
// maximize  sum_{black} b_i + sum_{white} w_i - sum_{strange} p_i
//
// min cut:  S-side = black, T-side = white
//   S -> i  cap b_i        (cut when i white  => lose b_i)
//   i -> T  cap w_i        (cut when i black  => lose w_i)
//   i -> i' cap p_i        (cut when i black and i' white => pay p_i, at most once)
//   i' -> j cap INF  for every valid j   (i' on S-side forces all valid j on S-side)
//   => if i is black and some valid j is white, i' cannot stay on S-side, so i->i' is cut: pay p_i.
//   answer = (sum b_i + sum w_i) - mincut
//
// the "j<i and a_j in [l_i,r_i]" edge set is compressed with a persistent segment tree
// over the compressed a-values, versioned by prefix index.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;
typedef long long ll;

static const ll INF = 1000000000000000LL;   // >> max possible cut (<= 2e9)

/* ------------------------------- fast input ------------------------------- */
static char *ibuf;
static size_t ipos, ilen;

static void readAll() {
    size_t cap = 1 << 22, len = 0;
    ibuf = (char *)malloc(cap);
    for (;;) {
        if (len + 65536 > cap) {
            cap <<= 1;
            ibuf = (char *)realloc(ibuf, cap);
        }
        size_t got = fread(ibuf + len, 1, 65536, stdin);
        len += got;
        if (got == 0) break;
    }
    ibuf = (char *)realloc(ibuf, len ? len : 1);
    ilen = len;
    ipos = 0;
}

static inline int nextInt() {
    while (ipos < ilen) {
        char c = ibuf[ipos];
        if (c == '-' || (c >= '0' && c <= '9')) break;
        ++ipos;
    }
    int sign = 1;
    if (ipos < ilen && ibuf[ipos] == '-') { sign = -1; ++ipos; }
    int x = 0;
    while (ipos < ilen) {
        char c = ibuf[ipos];
        if (c < '0' || c > '9') break;
        x = x * 10 + (c - '0');
        ++ipos;
    }
    return x * sign;
}

/* ------------------------------ graph (arrays) ---------------------------- */
static int  *head = 0, *eto = 0, *enxt = 0;
static int  *chL = 0, *chR = 0;     // persistent segment tree children
static ll   *ecap = 0;
static int   ecnt = 0;

static inline void addEdge(int u, int v, ll c) {
    eto[ecnt] = v; ecap[ecnt] = c; enxt[ecnt] = head[u]; head[u] = ecnt++;
    eto[ecnt] = u; ecap[ecnt] = 0; enxt[ecnt] = head[v]; head[v] = ecnt++;
}

/* ---------------------------------- Dinic --------------------------------- */
static int *level = 0, *cur = 0, *que = 0;
static int SRC, SNK, NV;

static bool bfs() {
    memset(level, -1, sizeof(int) * (size_t)NV);
    int h = 0, t = 0;
    que[t++] = SRC;
    level[SRC] = 0;
    while (h < t) {
        int u = que[h++];
        for (int e = head[u]; e != -1; e = enxt[e]) {
            if (ecap[e] > 0) {
                int v = eto[e];
                if (level[v] < 0) { level[v] = level[u] + 1; que[t++] = v; }
            }
        }
    }
    return level[SNK] >= 0;
}

static ll dfs(int u, ll f) {
    if (u == SNK) return f;
    for (int &e = cur[u]; e != -1; e = enxt[e]) {
        int v = eto[e];
        if (ecap[e] > 0 && level[v] == level[u] + 1) {
            ll d = dfs(v, ecap[e] < f ? ecap[e] : f);
            if (d > 0) { ecap[e] -= d; ecap[e ^ 1] += d; return d; }
        }
    }
    return 0;
}

static ll maxflow() {
    ll flow = 0;
    while (bfs()) {
        memcpy(cur, head, sizeof(int) * (size_t)NV);
        for (;;) {
            ll d = dfs(SRC, INF);
            if (d == 0) break;
            flow += d;
        }
    }
    return flow;
}

/* ------------------------ persistent segment tree ------------------------- */
static int SEGBASE = 0, segTot = 0;

static int segIns(int old, int lo, int hi, int pos, int sqid) {
    int cur = SEGBASE + (segTot++);
    chL[cur] = chR[cur] = 0;
    if (lo == hi) {
        addEdge(cur, sqid, INF);                 // this leaf reaches square sqid
        if (old) addEdge(cur, old, INF);         // ... and every older leaf of the same value
        return cur;
    }
    int mid = (lo + hi) >> 1;
    int nl = 0, nr = 0;
    if (pos <= mid) {
        nl = segIns(old ? chL[old] : 0, lo, mid, pos, sqid);
        nr = old ? chR[old] : 0;
    } else {
        nr = segIns(old ? chR[old] : 0, mid + 1, hi, pos, sqid);
        nl = old ? chL[old] : 0;
    }
    chL[cur] = nl; chR[cur] = nr;
    if (nl) addEdge(cur, nl, INF);
    if (nr) addEdge(cur, nr, INF);
    return cur;
}

static void segQuery(int node, int lo, int hi, int ql, int qr, int from) {
    if (!node) return;
    if (ql <= lo && hi <= qr) { addEdge(from, node, INF); return; }
    int mid = (lo + hi) >> 1;
    if (ql <= mid) segQuery(chL[node], lo, mid, ql, qr, from);
    if (qr > mid)  segQuery(chR[node], mid + 1, hi, ql, qr, from);
}

/* ---------------------------------- main ---------------------------------- */
static int  *a, *b, *w, *lq, *rq, *pp, *pos, *sortedA;

int main() {
    readAll();
    int n = nextInt();
    if (n <= 0) { printf("0\n"); return 0; }

    a  = (int *)malloc(sizeof(int) * (size_t)n);
    b  = (int *)malloc(sizeof(int) * (size_t)n);
    w  = (int *)malloc(sizeof(int) * (size_t)n);
    lq = (int *)malloc(sizeof(int) * (size_t)n);
    rq = (int *)malloc(sizeof(int) * (size_t)n);
    pp = (int *)malloc(sizeof(int) * (size_t)n);
    pos = (int *)malloc(sizeof(int) * (size_t)n);
    sortedA = (int *)malloc(sizeof(int) * (size_t)n);

    ll sumAll = 0;                       // sum(b_i + w_i)
    for (int i = 0; i < n; i++) {
        a[i]  = nextInt();
        b[i]  = nextInt();
        w[i]  = nextInt();
        lq[i] = nextInt();
        rq[i] = nextInt();
        pp[i] = nextInt();
        sumAll += (ll)b[i] + (ll)w[i];
        sortedA[i] = a[i];
    }
    sort(sortedA, sortedA + n);
    int M = (int)(unique(sortedA, sortedA + n) - sortedA);   // >= 1

    for (int i = 0; i < n; i++)
        pos[i] = (int)(lower_bound(sortedA, sortedA + M, a[i]) - sortedA);

    // segment tree depth -> node budget
    int segDepth = 0;
    while ((1 << segDepth) < M) ++segDepth;                  // ceil(log2 M), 0 when M == 1
    long long segNodes = (long long)n * (segDepth + 1) + 4;

    NV = 2 + 2 * n + (int)segNodes;
    // forward edges: 3n (S->i, i->T, i->i') + n*(2*segDepth+2) tree edges + n*2*(segDepth+1) query edges
    long long fwd = 3LL * n + (long long)n * (2LL * segDepth + 2) + (long long)n * 2LL * (segDepth + 1) + 16;
    long long E = 2 * fwd + 16;

    head = (int *)malloc(sizeof(int) * (size_t)NV);
    chL  = (int *)malloc(sizeof(int) * (size_t)NV);
    chR  = (int *)malloc(sizeof(int) * (size_t)NV);
    eto  = (int *)malloc(sizeof(int) * (size_t)E);
    enxt = (int *)malloc(sizeof(int) * (size_t)E);
    ecap = (ll  *)malloc(sizeof(ll)  * (size_t)E);
    level = (int *)malloc(sizeof(int) * (size_t)NV);
    cur   = (int *)malloc(sizeof(int) * (size_t)NV);
    que   = (int *)malloc(sizeof(int) * (size_t)NV);
    for (int i = 0; i < NV; i++) { head[i] = -1; chL[i] = chR[i] = 0; }
    ecnt = 0;

    SRC = 0;
    SNK = 1;
    SEGBASE = 2 + 2 * n;
    segTot = 0;

    int root = 0;                        // version 0 = no square inserted yet
    for (int i = 0; i < n; i++) {
        int sq  = 2 + i;
        int aux = 2 + n + i;
        addEdge(SRC, sq, b[i]);
        addEdge(sq, SNK, w[i]);
        addEdge(sq, aux, pp[i]);

        if (root) {
            int lo = (int)(lower_bound(sortedA, sortedA + M, lq[i]) - sortedA);
            int hi = (int)(upper_bound(sortedA, sortedA + M, rq[i]) - sortedA) - 1;
            if (lo <= hi) segQuery(root, 0, M - 1, lo, hi, aux);
        }
        root = segIns(root, 0, M - 1, pos[i], sq);
    }

    ll cut = maxflow();
    printf("%lld\n", sumAll - cut);
    return 0;
}
