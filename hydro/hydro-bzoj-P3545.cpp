#include <bits/stdc++.h>
using namespace std;

/* Hydro bzoj-P3545 [ONTAK2010] Peaks
 * Query (v,x,k): among the peaks reachable from v using only roads whose
 * difficulty is <= x, print the k-th highest height (or -1).
 *
 * Kruskal reconstruction tree (merge weights non-decreasing towards the root).
 * Nothing forces online answers, so queries are swept by x together with the
 * very same Kruskal merge sequence: the component of v is the current DSU
 * representative's reconstruction node, read off directly (no binary lifting).
 * Its k-th largest height is a static range k-th query on the DFS leaf order,
 * answered by a wavelet matrix (one prefix-count array per bit level).  The
 * descent is a pure latency chain, so queries are resolved 16 at a time in
 * lockstep to overlap their loads.
 */

static const int MAXN = 100005;   /* original vertices                    */
static const int MAXE = 500005;   /* roads                                */
static const int MAXV = 200005;   /* reconstruction tree nodes ( <= 2n )  */
static const int MAXB = 18;       /* bit levels: 2^17 > 1e5               */

static int n, m, qn, tot;
static int hh[MAXN];              /* peak heights                         */
static int ch0[MAXV], ch1[MAXV];  /* binary children                      */
static int Lf[MAXV], Rg[MAXV];    /* leaf interval of a subtree           */
static int order_[MAXN];          /* leaf id at each DFS position         */

/* ---------------- DSU over the original vertices ---------------- */
static int par[MAXN], rnode[MAXN];

static int find_(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

static int ea[MAXE], eb[MAXE];    /* road endpoints                       */
static unsigned long long ek[MAXE]; /* (difficulty << 20) | edge index, sort key */
static int edgeNode[MAXE];        /* tree node created when this edge merged */
static const unsigned long long IDXMASK = (1ULL << 20) - 1;

/* ---------------- wavelet matrix over the leaf order ---------------- */
/* values are 0-based height ranks; level b keeps, for every prefix, the
   number of elements whose bit b is zero, and the total number of zeros. */
static int zc[MAXB * (MAXN + 1)];  /* one prefix-count array per bit level */
static int cnt0[MAXB];
static int seqA[MAXN], seqB[MAXN];
static int wmBits;

static inline int *ZLev(int b) { return zc + (size_t)b * (n + 1); }

static void buildWavelet(const int *start) {
    for (int i = 0; i < n; i++) seqA[i] = start[i];
    int *cur = seqA, *nxt = seqB;
    for (int b = wmBits - 1; b >= 0; b--) {
        int *z = ZLev(b);
        z[0] = 0;
        for (int i = 0; i < n; i++) z[i + 1] = z[i] + (((cur[i] >> b) & 1) ? 0 : 1);
        cnt0[b] = z[n];
        int p0 = 0, p1 = cnt0[b];
        for (int i = 0; i < n; i++) {
            if ((cur[i] >> b) & 1) nxt[p1++] = cur[i];
            else                   nxt[p0++] = cur[i];
        }
        int *tmp = cur; cur = nxt; nxt = tmp;
    }
}

#define WBATCH 16

/* resolve WBATCH queries at once; l/r/k/value arrays are stride-1 so the
   independent loads of the batch overlap (the single-query descent is a
   pure latency chain and wastes most of the machine). */
static void kthLargestBatch(int *L, int *R, int *Kk, int *V, int cntb) {
    for (int b = wmBits - 1; b >= 0; b--) {
        const int *z = ZLev(b);
        const int c0 = cnt0[b];
        const int bit = 1 << b;
        for (int j = 0; j < cntb; j++) {
            int l = L[j], r = R[j], k = Kk[j];
            int zl = z[l], zr = z[r];
            int ones = (r - l) - (zr - zl);
            if (k <= ones) {
                V[j] |= bit;
                L[j] = c0 + (l - zl);
                R[j] = c0 + (r - zr);
            } else {
                Kk[j] = k - ones;
                L[j] = zl;
                R[j] = zr;
            }
        }
    }
}

/* ---------------- queries (swept by x) ---------------- */
static int qv[MAXE], qk[MAXE];      /* query vertex / k, by original id   */
static unsigned long long qk64[MAXE]; /* (x << 19) | query id, sort key     */
static const unsigned long long QIDMASK = (1ULL << 19) - 1;
static int ans[MAXE];
static int qu[MAXE];                /* resolved component node ( -1 = no answer ) */

/* ---------------- fast io ---------------- */
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;

static inline char gc_() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return 0;
    }
    return ibuf[ipos++];
}

static inline int readInt() {
    char c = gc_();
    while (c < '0' || c > '9') { if (!c) return 0; c = gc_(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc_(); }
    return x;
}

static char obuf[1 << 16];
static int opos = 0;

static inline void flushOut() {
    if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; }
}

static inline void putInt(int x) {
    if (opos > (1 << 16) - 16) flushOut();
    if (x < 0) { obuf[opos++] = '-'; x = -x; }
    char tmp[12]; int t = 0;
    if (x == 0) tmp[t++] = '0';
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) obuf[opos++] = tmp[--t];
    obuf[opos++] = '\n';
}

int main() {
    n = readInt(); m = readInt(); qn = readInt();
    for (int i = 1; i <= n; i++) hh[i] = readInt();
    for (int i = 0; i < m; i++) {
        ea[i] = readInt(); eb[i] = readInt();
        int c = readInt();
        ek[i] = ((unsigned long long)c << 20) | (unsigned)i;
    }
    for (int i = 0; i < qn; i++) {
        qv[i] = readInt();
        int x = readInt();
        qk[i] = readInt();
        qk64[i] = ((unsigned long long)x << 19) | (unsigned)i;
    }

    sort(ek, ek + m);

    /* pass 1: build the reconstruction tree */
    for (int i = 1; i <= n; i++) { par[i] = i; rnode[i] = i; }
    tot = n;
    for (int i = 0; i < m; i++) {
        edgeNode[i] = 0;
        int idx = (int)(ek[i] & IDXMASK);
        int a = ea[idx], b = eb[idx];
        if (a == b) continue;
        int ra = find_(a), rb = find_(b);
        if (ra == rb) continue;
        ++tot;
        ch0[tot] = rnode[ra]; ch1[tot] = rnode[rb];
        par[ra] = rb;
        rnode[rb] = tot;
        edgeNode[i] = tot;
    }

    /* iterative DFS over the reconstruction forest -> leaf order + intervals */
    {
        static int stknode[MAXV * 3 + 10], stkstate[MAXV * 3 + 10];
        int sp = 0, cnt = 0;
        for (int i = 1; i <= n; i++) {
            if (find_(i) != i) continue;      /* only component roots */
            int rt = rnode[i];
            sp = 0;
            stknode[sp] = rt; stkstate[sp] = 0; sp++;
            while (sp > 0) {
                sp--;
                int u = stknode[sp], st = stkstate[sp];
                if (st == 0) {
                    if (u <= n) {
                        Lf[u] = Rg[u] = ++cnt;
                        order_[cnt] = u;
                    } else {
                        Lf[u] = cnt + 1;
                        stknode[sp] = u; stkstate[sp] = 1; sp++;
                        stknode[sp] = ch1[u]; stkstate[sp] = 0; sp++;
                        stknode[sp] = ch0[u]; stkstate[sp] = 0; sp++;
                    }
                } else {
                    Rg[u] = cnt;
                }
            }
        }
    }

    /* compress heights, then build the wavelet matrix over the leaf order */
    static int vals[MAXN];
    for (int i = 1; i <= n; i++) vals[i - 1] = hh[i];
    sort(vals, vals + n);
    int K = (int)(unique(vals, vals + n) - vals);
    wmBits = 0;
    while ((1 << wmBits) <= K - 1) wmBits++;

    static int rankOfOrder[MAXN];
    for (int i = 1; i <= n; i++) {
        int leaf = order_[i];
        rankOfOrder[i - 1] = (int)(lower_bound(vals, vals + K, hh[leaf]) - vals);
    }
    buildWavelet(rankOfOrder);

    /* pass 2: sweep queries by x, replaying the same merge sequence */
    sort(qk64, qk64 + qn);
    for (int i = 1; i <= n; i++) { par[i] = i; rnode[i] = i; }
    int ei = 0;
    for (int i = 0; i < qn; i++) {
        int qid = (int)(qk64[i] & QIDMASK);
        int x = (int)(qk64[i] >> 19);
        while (ei < m && (long long)(ek[ei] >> 20) <= x) {
            if (edgeNode[ei]) {
                int idx = (int)(ek[ei] & IDXMASK);
                int ra = find_(ea[idx]), rb = find_(eb[idx]);
                if (ra != rb) { par[ra] = rb; rnode[rb] = edgeNode[ei]; }
            }
            ei++;
        }
        int u = rnode[find_(qv[qid])];
        int can = Rg[u] - Lf[u] + 1;
        int k = qk[qid];
        if (k <= 0 || k > can) { ans[qid] = -1; qu[qid] = -1; }
        else qu[qid] = u;
    }

    /* pass 3: answer the surviving queries in interleaved batches */
    {
        int L[WBATCH], R[WBATCH], Kk[WBATCH], V[WBATCH];
        for (int base = 0; base < qn; base += WBATCH) {
            int cntb = qn - base; if (cntb > WBATCH) cntb = WBATCH;
            for (int j = 0; j < cntb; j++) {
                int u = qu[base + j];
                if (u < 0) { L[j] = 0; R[j] = 0; Kk[j] = 1; V[j] = 0; }
                else { L[j] = Lf[u] - 1; R[j] = Rg[u]; Kk[j] = qk[base + j]; V[j] = 0; }
            }
            kthLargestBatch(L, R, Kk, V, cntb);
            for (int j = 0; j < cntb; j++)
                if (qu[base + j] >= 0) ans[base + j] = vals[V[j]];
        }
    }

    for (int i = 0; i < qn; i++) putInt(ans[i]);
    flushOut();
    return 0;
}
