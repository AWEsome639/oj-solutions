// LOJ #2718 NOI2018 "Return Trip" (gui cheng)
// ---------------------------------------------------------------------------
// Model
//   Undirected connected graph, edge (u,v) has length l and altitude a.
//   Rain level p floods exactly the edges with a <= p.  From v the car may
//   move inside the component C(v,p) of v in the graph of edges with a > p;
//   after leaving the car at any x in C(v,p) the remaining trip is walked and
//   costs dist[x] (dist = shortest length from 1 using ALL edges, walking is
//   allowed on flooded edges).  Driving is free, so
//       answer(v,p) = min { dist[x] : x in C(v,p) }.
//
// dist
//   One Dijkstra from node 1 on the undirected graph (lengths only).
//
// C(v,p) via a maximum spanning tree
//   Fact: a maximum spanning tree (Kruskal, edges sorted by altitude
//   descending) is a maximum bottleneck spanning tree, i.e. for every pair
//   u,w the minimum altitude on the tree path equals the maximum over all
//   u-w paths of the minimum altitude.  Therefore, for every threshold p,
//   u and w are connected by edges of altitude > p in the graph iff they are
//   connected by such edges in the maximum spanning tree.
//
// Kruskal reconstruction tree
//   Process tree edges by altitude descending; merging two components creates
//   a new node whose value is the altitude of the merging edge and whose two
//   children are the roots of the merged components.  Values are non
//   increasing from a leaf towards the root, hence the ancestors of leaf v
//   with value > p form a prefix of its root path, and the highest such
//   ancestor owns exactly the leaf set C(v,p).  Binary lifting finds it in
//   O(log n); the answer is the minimum dist over that subtree, precomputed
//   bottom-up (an internal node's children always have smaller indices).
//
// Complexity per test: O(m log m + m log n + (n + Q) log n) time, O(n + m)
// memory.  fileIo: return.in / return.out (confirmed by the problem judgeInfo
// and by an accepted submission that uses the same freopen calls).
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <queue>
#include <vector>
using namespace std;

typedef long long ll;

static const int MAXN = 200005;
static const int MAXM = 400005;
static const int MAXV = 2 * MAXN;   // 2n-1 nodes in the reconstruction tree
static const int LOG  = 20;         // 2^18 > 2e5, 20 levels are plenty
static const ll  INF  = (ll)4e18;

// ------------------------------ fast input --------------------------------
static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, 1 << 20, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sgn;
}

// ------------------------------ graph --------------------------------------
static int n, m;
struct Edge { int u, v, l, a; };
static Edge edges[MAXM];

static int head[MAXN], enxt[2 * MAXM], eto[2 * MAXM], ew[2 * MAXM], ecnt;
static inline void addArc(int u, int v, int w) {
    ++ecnt;
    eto[ecnt] = v;
    ew[ecnt] = w;
    enxt[ecnt] = head[u];
    head[u] = ecnt;
}

static ll dist[MAXN];

// --------------------- reconstruction tree / DSU --------------------------
static int fa[MAXV];          // DSU parent, path-halving find
static int par[MAXV];         // immutable parent inside the reconstruction tree
static int ch0[MAXV], ch1[MAXV];
static int aval[MAXV];        // altitude of the merge that created the node
static ll  mn[MAXV];          // min dist over the leaves of the subtree
static int up[LOG][MAXV];     // binary lifting table

static int findRoot(int x) {
    while (fa[x] != x) { fa[x] = fa[fa[x]]; x = fa[x]; }
    return x;
}

// ------------------------------ fast output -------------------------------
static char obuf[1 << 20];
static int opos = 0;
static inline void putCh(char c) {
    if (opos == (1 << 20)) { fwrite(obuf, 1, opos, stdout); opos = 0; }
    obuf[opos++] = c;
}
static void writeNum(ll x) {
    char t[24];
    int l = 0;
    if (x == 0) t[l++] = '0';
    else { while (x > 0) { t[l++] = (char)('0' + (int)(x % 10)); x /= 10; } }
    while (l > 0) putCh(t[--l]);
    putCh('\n');
}

// ------------------------------- solver -----------------------------------
static void solve() {
    n = readInt();
    m = readInt();

    ecnt = 0;
    for (int i = 1; i <= n; ++i) head[i] = 0;

    for (int i = 1; i <= m; ++i) {
        int u = readInt(), v = readInt(), l = readInt(), a = readInt();
        edges[i].u = u; edges[i].v = v; edges[i].l = l; edges[i].a = a;
        addArc(u, v, l);
        addArc(v, u, l);
    }

    // ---- Dijkstra from node 1 (lengths only) ----
    for (int i = 1; i <= n; ++i) dist[i] = INF;
    if (n >= 1) {
        typedef pair<ll, int> P;
        priority_queue<P, vector<P>, greater<P> > pq;
        dist[1] = 0;
        pq.push(P(0, 1));
        while (!pq.empty()) {
            P cur = pq.top(); pq.pop();
            ll d = cur.first;
            int u = cur.second;
            if (d != dist[u]) continue;
            for (int e = head[u]; e; e = enxt[e]) {
                int v = eto[e];
                ll nd = d + ew[e];
                if (nd < dist[v]) { dist[v] = nd; pq.push(P(nd, v)); }
            }
        }
    }

    // ---- maximum spanning tree -> Kruskal reconstruction tree ----
    sort(edges + 1, edges + m + 1, [](const Edge &x, const Edge &y) {
        return x.a > y.a;
    });

    const int totMax = 2 * n - 1;
    for (int i = 0; i <= totMax; ++i) { fa[i] = i; par[i] = 0; }
    aval[0] = -1;                    // sentinel: never above the water line
    for (int i = 1; i <= n; ++i) aval[i] = 0;
    ch0[0] = ch1[0] = 0;

    int tot = n;
    int merged = 0;
    for (int i = 1; i <= m && merged < n - 1; ++i) {
        int ru = findRoot(edges[i].u);
        int rv = findRoot(edges[i].v);
        if (ru == rv) continue;
        ++tot;
        ++merged;
        ch0[tot] = ru;
        ch1[tot] = rv;
        aval[tot] = edges[i].a;
        par[ru] = tot;
        par[rv] = tot;
        fa[ru] = tot;                // both former roots now point to the new node
        fa[rv] = tot;
    }

    // ---- subtree minimum of dist (children have smaller indices) ----
    for (int i = 1; i <= n; ++i) mn[i] = dist[i];
    for (int x = n + 1; x <= tot; ++x) {
        ll a = mn[ch0[x]], b = mn[ch1[x]];
        mn[x] = a < b ? a : b;
    }

    // ---- binary lifting ----
    for (int x = 0; x <= tot; ++x) up[0][x] = par[x];
    for (int k = 1; k < LOG; ++k) {
        for (int x = 0; x <= tot; ++x) up[k][x] = up[k - 1][up[k - 1][x]];
    }

    // ---- answer the queries (forced online decoding) ----
    int Q = readInt();
    int K = readInt();
    ll S = readInt();
    ll lastans = 0;
    for (int i = 0; i < Q; ++i) {
        ll v0 = readInt();
        ll p0 = readInt();
        ll v = (v0 + (ll)K * lastans - 1) % n + 1;
        ll p = (p0 + (ll)K * lastans) % (S + 1);
        int x = (int)v;
        for (int k = LOG - 1; k >= 0; --k) {
            int y = up[k][x];
            if ((ll)aval[y] > p) x = y;   // climb while the merge is above water
        }
        lastans = mn[x];
        writeNum(lastans);
    }
}

int main() {
    freopen("return.in", "r", stdin);
    freopen("return.out", "w", stdout);

    int T = readInt();
    if (T < 0) T = 0;
    while (T-- > 0) solve();

    if (opos > 0) fwrite(obuf, 1, opos, stdout);
    return 0;
}
