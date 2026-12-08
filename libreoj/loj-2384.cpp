/*  LOJ 2384  "HNOI2013" Qiegao (cutting the cake)
 *  Problem id 2384 (displayId 2384), checker = lines, 1000 ms, 256 MiB.
 *
 *  ---------------------------------------------------------------------
 *  Problem
 *  ---------------------------------------------------------------------
 *  A P x Q grid of vertical axes, every axis is cut at one height
 *  f(x,y) in [1,R].  Cutting axis (x,y) at height z costs v(x,y,z) >= 0.
 *  The cut must be smooth: for every two 4-adjacent cells,
 *      |f(u) - f(v)| <= D.
 *  Minimise sum of the costs.   P,Q,R <= 40, 0 <= D <= R, v <= 1000.
 *
 *  ---------------------------------------------------------------------
 *  Model: minimum s-t cut
 *  ---------------------------------------------------------------------
 *  For every cell (x,y) build a chain of nodes n(x,y,z), z = 1..R:
 *
 *      S --v(x,y,1)--> n(x,y,1) --v(x,y,2)--> n(x,y,2) --> ... -->
 *              n(x,y,R-1) --v(x,y,R)--> n(x,y,R) --INF--> T
 *
 *  Every S-T cut must cut at least one chain edge; because all capacities
 *  are non-negative a minimum cut cuts exactly one edge per chain (cutting
 *  extra edges only adds capacity).  Cutting the edge whose capacity is
 *  v(x,y,z) encodes f(x,y) = z; that cut leaves
 *
 *      n(x,y,1..z-1) on the source side and n(x,y,z..R) on the sink side.
 *
 *  For every ordered pair of adjacent cells (u,v) add, for each
 *  p = D+1 .. R, an infinite edge n(u,p) -> n(v,p-D).  It is cut iff
 *  n(u,p) is still on the source side (p < f(u)) while n(v,p-D) already
 *  crossed to the sink side (p-D >= f(v)).  Such a p exists iff
 *  f(v)+D <= p <= f(u)-1, i.e. iff f(u) - f(v) >= D+1.  Hence the infinite
 *  edges forbid exactly the violations of f(u) - f(v) <= D; adding them for
 *  both orientations of every adjacency handles the absolute value.
 *
 *  Correctness of the value:
 *    (a) any legal f gives a cut of capacity sum v(x,y,f(x,y));
 *    (b) any cut of finite capacity gives the legal f read off from the
 *        position of the cut in each chain, with the same capacity;
 *    (c) the cut f == 1 everywhere has capacity sum v(x,y,1)
 *        <= 40*40*40*1000 = 64*10^6 < INF, so a minimum cut never cuts an
 *        infinite edge and the two optima coincide.
 *  Note that no lower bound other than "all heights equal" is needed: the
 *  constant cut is always legal because D >= 0, so the feasible set is
 *  never empty and INF = 10^9 is safely larger than every finite cut.
 *
 *  ---------------------------------------------------------------------
 *  Max-flow algorithm
 *  ---------------------------------------------------------------------
 *  Highest-label push-relabel (HLPP) with the gap heuristic and a global
 *  relabel (BFS from T) at the start.  Dinic was implemented first and
 *  verified on the same tests, but on 40x40x40 instances with D = 0 / 1
 *  the admissible paths are O(P*Q) long and Dinic needs ~500 BFS phases
 *  (2.4 s on this machine); HLPP stays around 0.1-0.2 s there.
 *
 *  Complexity: V = P*Q*R + 2 <= 64002,
 *              E = O(P*Q*R) chain edges + O(P*Q*(R-D)) infinite edges
 *                <= ~3.2*10^5 directed edges,
 *  memory a few MB, time well inside the limits for every tested pattern.
 *
 *  Buffered input: the whole file is small (<= ~65000 integers), so it is
 *  read with fread into a byte buffer and parsed by hand; this keeps the
 *  program independent of locale and of scanf's slow path.
 */

#include <cstdio>
#include <cstring>

static const int MAXV = 64006;
static const int MAXE = 700000;
static const int INF  = 1000000000;

int P, Q, R, D;
int S, T, V;
int head[MAXV], eto[MAXE], ecap[MAXE], enxt[MAXE], ecnt;

/* ---------------- graph construction ---------------- */

static inline void initGraph(int v) {
    V = v;
    ecnt = 0;
    for (int i = 0; i < V; i++) head[i] = -1;
}

static inline void addEdge(int u, int v, int c) {
    eto[ecnt] = v; ecap[ecnt] = c;  enxt[ecnt] = head[u]; head[u] = ecnt++;
    eto[ecnt] = u; ecap[ecnt] = 0;  enxt[ecnt] = head[v]; head[v] = ecnt++;
}

/* ---------------- input ---------------- */

static char ibuf[1 << 20];

static int *readAllInts(int *n) {
    size_t got = fread(ibuf, 1, sizeof(ibuf) - 1, stdin);
    ibuf[got] = 0;
    /* the input is small enough to fit one buffer (<= 64k numbers) */
    static int data[70000];
    int cnt = 0;
    char *p = ibuf;
    while (*p) {
        while (*p && (*p < '0' || *p > '9') && *p != '-') p++;
        if (!*p) break;
        int sign = 1;
        if (*p == '-') { sign = -1; p++; }
        int x = 0;
        while (*p >= '0' && *p <= '9') { x = x * 10 + (*p - '0'); p++; }
        data[cnt++] = sign * x;
    }
    *n = cnt;
    return data;
}

/* ---------------- highest-label push-relabel ---------------- */

static int h_[MAXV], cntH_[MAXV + 2], curE_[MAXV];
static long long ex_[MAXV];
static int bktHead_[MAXV + 3], bktNext_[MAXV], bktPrev_[MAXV];
static unsigned char inBkt_[MAXV];
static int maxH_;

/* height = distance to T in the residual graph; V+1 means "cannot reach T" */
static void globalRelabel() {
    for (int i = 0; i < V; i++) { h_[i] = V + 1; inBkt_[i] = 0; }
    for (int i = 0; i <= V + 1; i++) cntH_[i] = 0;
    for (int i = 0; i <= V + 2; i++) bktHead_[i] = -1;
    static int qb[MAXV];
    int qh = 0, qt = 0;
    h_[T] = 0;
    cntH_[0] = 1;
    qb[qt++] = T;
    while (qh < qt) {
        int u = qb[qh++];
        for (int e = head[u]; e != -1; e = enxt[e]) {
            int v = eto[e];
            if (ecap[e ^ 1] > 0 && h_[v] == V + 1) {   /* v -> u has residual */
                h_[v] = h_[u] + 1;
                cntH_[h_[v]]++;
                qb[qt++] = v;
            }
        }
    }
    h_[S] = V + 1;
    cntH_[V + 1]++;
    maxH_ = -1;
}

static inline void bktPush(int u) {
    int hh = h_[u];
    bktPrev_[u] = -1;
    bktNext_[u] = bktHead_[hh];
    if (bktHead_[hh] != -1) bktPrev_[bktHead_[hh]] = u;
    bktHead_[hh] = u;
    inBkt_[u] = 1;
    if (hh > maxH_) maxH_ = hh;
}

static void relabelNode(int u) {
    int mh = V + 1;
    for (int e = head[u]; e != -1; e = enxt[e])
        if (ecap[e] > 0 && h_[eto[e]] < mh) mh = h_[eto[e]];
    int old = h_[u];
    if (mh >= V + 1) {                 /* no residual edge left: node is dead */
        if (old <= V) cntH_[old]--;
        cntH_[V + 1]++;
        h_[u] = V + 1;
        return;
    }
    h_[u] = mh + 1;
    if (old <= V) {
        int rem = --cntH_[old];
        cntH_[h_[u]]++;                /* count u at its new height first */
        if (rem == 0) {
            /* gap: no node has height old, so every node strictly above it
               can no longer reach T */
            for (int v = 0; v < V; v++)
                if (h_[v] > old && h_[v] <= V) {
                    cntH_[h_[v]]--;
                    cntH_[V + 1]++;
                    h_[v] = V + 1;
                }
        }
    } else {
        cntH_[h_[u]]++;
    }
}

static long long maxflow() {
    globalRelabel();
    for (int i = 0; i < V; i++) curE_[i] = head[i];

    /* saturate every edge leaving S; their total capacity bounds the flow */
    for (int e = head[S]; e != -1; e = enxt[e]) {
        if (ecap[e] > 0) {
            int v = eto[e];
            ex_[v] += ecap[e];
            ecap[e ^ 1] += ecap[e];
            ecap[e] = 0;
        }
    }
    for (int v = 0; v < V; v++)
        if (v != S && v != T && ex_[v] > 0 && h_[v] <= V) bktPush(v);

    for (;;) {
        while (maxH_ >= 0 && bktHead_[maxH_] == -1) maxH_--;
        if (maxH_ < 0) break;
        int u = bktHead_[maxH_];
        bktHead_[maxH_] = bktNext_[u];
        if (bktHead_[maxH_] != -1) bktPrev_[bktHead_[maxH_]] = -1;
        inBkt_[u] = 0;
        if (h_[u] != maxH_) continue;  /* entry left behind by the gap heuristic */
        if (ex_[u] <= 0) continue;

        while (ex_[u] > 0) {
            int e = curE_[u];
            if (e == -1) {
                relabelNode(u);
                if (h_[u] >= V + 1) break;   /* node died: excess stays there */
                curE_[u] = head[u];
                continue;
            }
            int v = eto[e];
            if (ecap[e] > 0 && h_[u] == h_[v] + 1) {
                long long d = ex_[u] < (long long)ecap[e] ? ex_[u] : (long long)ecap[e];
                ecap[e] -= (int)d;
                ecap[e ^ 1] += (int)d;
                ex_[u] -= d;
                ex_[v] += d;
                if (v != S && v != T && h_[v] <= V && !inBkt_[v]) bktPush(v);
                if (ex_[u] == 0) break;
            }
            curE_[u] = enxt[e];
        }
        if (ex_[u] > 0 && h_[u] <= V) bktPush(u);
    }
    return ex_[T];
}

/* ---------------- main ---------------- */

int main() {
    int n = 0;
    int *a = readAllInts(&n);
    if (n < 4) return 0;
    P = a[0]; Q = a[1]; R = a[2];
    D = a[3];

    int cells = P * Q;
    int total = cells * R;
    S = total;
    T = total + 1;
    initGraph(total + 2);

    /* v(x,y,z): input order is z-major, then x (row), then y (column);
       node ids are (x*Q+y)*R + (z-1), so transpose while copying */
    static int val[64005];
    {
        int pos = 4;
        for (int z = 1; z <= R; z++)
            for (int x = 0; x < P; x++)
                for (int y = 0; y < Q; y++)
                    val[(x * Q + y) * R + (z - 1)] = a[pos++];
    }

    /* chain edges: cutting the edge with capacity v(x,y,z) means f(x,y)=z */
    for (int c = 0; c < cells; c++) {
        int base = c * R;
        addEdge(S, base + 0, val[base + 0]);
        for (int z = 1; z < R; z++)
            addEdge(base + z - 1, base + z, val[base + z]);
        addEdge(base + R - 1, T, INF);
    }

    /* smoothness: forbid f(u) - f(v) >= D+1 for 4-adjacent cells */
    for (int x = 0; x < P; x++)
        for (int y = 0; y < Q; y++) {
            int bu = (x * Q + y) * R;
            if (y + 1 < Q) {                       /* right neighbour */
                int bv = (x * Q + y + 1) * R;
                for (int p = D + 1; p <= R; p++) {
                    addEdge(bu + p - 1, bv + (p - D) - 1, INF);
                    addEdge(bv + p - 1, bu + (p - D) - 1, INF);
                }
            }
            if (x + 1 < P) {                       /* downward neighbour */
                int bv = ((x + 1) * Q + y) * R;
                for (int p = D + 1; p <= R; p++) {
                    addEdge(bu + p - 1, bv + (p - D) - 1, INF);
                    addEdge(bv + p - 1, bu + (p - D) - 1, INF);
                }
            }
        }

    printf("%lld\n", maxflow());
    return 0;
}
