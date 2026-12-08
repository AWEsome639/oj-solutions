// LOJ 3087 "GXOI / GZOI 2019" Traveler (Lu Xing Zhe)
// Problem: directed graph with n nodes, m arcs, k marked nodes.
//          Answer = min over ordered pairs (u,v), u != v, of dist(u -> v).
// Constraints: T <= 5, n <= 1e5, m <= 5e5, 2 <= k <= n, z <= 2e9, TL 5 s.
//
// Algorithm: multi-source Dijkstra with binary grouping on the marks.
//
// PROOF.
// Number the marked nodes 0 .. k-1. For a bit b let
//     G0 = { marks whose index has bit b == 0 },
//     G1 = { marks whose index has bit b == 1 }.
// (1) One Dijkstra on the ORIGINAL graph with all of G0 as sources pushes
//     distance 0 into every G0 node, so for any node t it computes
//         D(t) = min_{s in G0} dist(s -> t).
//     Stopping at the first popped node of G1 therefore gives
//         min_{s in G0, t in G1} dist(s -> t).
// (2) One Dijkstra on the REVERSED graph with the same source set G0 computes
//     for every node t
//         R(t) = min_{s in G0} dist_rev(s -> t) = min_{s in G0} dist(t -> s).
//     Stopping at the first popped node of G1 gives
//         min_{t in G1, s in G0} dist(t -> s).
// Taking both values over every bit b, every ordered pair (a,b) with a != b
// has two different indices, hence some bit where they differ: if a is in G0
// and b in G1 case (1) sees dist(a -> b); if a is in G1 and b in G0 case (2)
// sees it. So the minimum over all ordered pairs is attained and never
// underestimated (every probed value is a real path length).
//
// COMPLEXITY. O((n + m) log n * log k) time per test case, O(n + m) memory.
// Distances fit in signed 64 bit: a simple path is shorter than
// n * max(z) = 1e5 * 2e9 = 2e14, INF is 4e18 (no overflow when adding z).
//
// Verified by: official sample, randomized differential tests against an
// O(k * n^3)-style Floyd oracle, hand-made adversarial cases (answer only
// visible in the reversed run / only at the top bit / multi-edges / self
// loops), and a max-size timing run (n = 1e5, m = 5e5, k = 1e5, T = 5).

#include <cstdio>
#include <cstring>
#include <algorithm>
#include <queue>
#include <vector>

using namespace std;

typedef long long ll;
typedef pair<ll, int> pli;

static const int MAXN = 100000 + 5;
static const int MAXM = 500000 + 5;
static const ll INF = (ll)4e18;

static int n, m, k;
static int head[MAXN], nxt[MAXM], eto[MAXM], ew[MAXM], ec;
static int rhead[MAXN], rnxt[MAXM], rto[MAXM], rw[MAXM], rc;
static int sidx[MAXN];              /* mark index of a node, -1 if unmarked */
static int sp[MAXN];                /* the k marked nodes, in input order   */
static ll dst[MAXN];

/* ---------- fast input (non-negative ints only) ---------- */
static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return -1;
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

/* One multi-source Dijkstra restricted to bit b.
   rev = 0: original graph, returns min dist(G0 -> G1).
   rev = 1: reversed graph, returns min dist(G1 -> G0) in the original graph.
   Values >= limit are irrelevant to the caller, so the search is cut there. */
static ll probe(int b, int rev, ll limit) {
    int i;
    for (i = 1; i <= n; ++i) dst[i] = INF;
    priority_queue<pli, vector<pli>, greater<pli> > pq;
    for (i = 0; i < k; ++i) {
        if (((i >> b) & 1) == 0) {
            int u = sp[i];
            if (dst[u] != 0) { dst[u] = 0; pq.push(pli(0, u)); }
        }
    }
    const int* hd = rev ? rhead : head;
    const int* nx = rev ? rnxt : nxt;
    const int* to = rev ? rto : eto;
    const int* wt = rev ? rw : ew;
    while (!pq.empty()) {
        pli cur = pq.top();
        pq.pop();
        ll d = cur.first;
        int u = cur.second;
        if (d != dst[u]) continue;          /* stale heap entry */
        if (d >= limit) return INF;         /* cannot beat the current answer */
        int s = sidx[u];
        if (s >= 0 && ((s >> b) & 1)) return d;   /* first popped target wins */
        for (int e = hd[u]; e; e = nx[e]) {
            int v = to[e];
            ll nd = d + (ll)wt[e];
            if (nd < dst[v]) { dst[v] = nd; pq.push(pli(nd, v)); }
        }
    }
    return INF;
}

int main() {
    int T = readInt();
    for (int tc = 0; tc < T; ++tc) {
        n = readInt();
        m = readInt();
        k = readInt();
        ec = rc = 0;
        for (int i = 1; i <= n; ++i) { head[i] = 0; rhead[i] = 0; sidx[i] = -1; }
        for (int i = 0; i < m; ++i) {
            int x = readInt(), y = readInt(), z = readInt();
            ++ec; eto[ec] = y; ew[ec] = z; nxt[ec] = head[x]; head[x] = ec;
            ++rc; rto[rc] = x; rw[rc] = z; rnxt[rc] = rhead[y]; rhead[y] = rc;
        }
        for (int i = 0; i < k; ++i) { sp[i] = readInt(); sidx[sp[i]] = i; }

        ll ans = INF;
        int bits = 0;
        while ((1 << bits) < k) ++bits;
        for (int b = 0; b < bits && ans > 0; ++b) {
            ll v = probe(b, 0, ans);
            if (v < ans) ans = v;
            if (ans == 0) break;
            v = probe(b, 1, ans);
            if (v < ans) ans = v;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
