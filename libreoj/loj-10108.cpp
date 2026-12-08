// LOJ 10108  "Ant Trip"  (displayId 10108, API id 10108)
//
// TASK
//   Undirected graph, N vertices, M edges (no duplicate edges, no self loops).
//   Several test cases until EOF.  For each case output the minimum number of
//   strokes (trails: pen never leaves the paper, each edge drawn exactly once)
//   needed to draw every edge.
//
// MODEL
//   A stroke is exactly a trail of the graph.  The graph splits into connected
//   components; a trail can never use edges of two different components, so
//   the answer is the sum, over all components that contain at least one edge,
//   of the minimum number of trails covering that component.  Vertices of
//   degree 0 own no edge and therefore need no stroke.
//
//   For one connected component with e >= 1 edges let o = number of vertices
//   of odd degree (o is even by the handshake lemma).
//       minimum number of trails = (o > 0) ? o / 2 : 1.
//
// PROOF OF THE LOWER BOUND
//   Take any decomposition of the component into k trails.  In the whole
//   component an odd-degree vertex v has odd degree, and every time a trail
//   passes through v it uses two incident edges, so a trail can only "absorb"
//   an odd degree at v if v is one of its two endpoints.  Hence every odd
//   vertex is an endpoint of at least one trail.  The k trails have 2k
//   endpoints in total, and each odd vertex consumes at least one of them, so
//   2k >= o, i.e. k >= o/2 (o is even, so o/2 == ceil(o/2)).  If o == 0 the
//   component still has an edge, so at least one stroke is needed: k >= 1.
//
// PROOF OF THE UPPER BOUND
//   o > 0: pair the o odd vertices arbitrarily and add o/2 virtual edges
//   between the paired vertices.  Now every degree is even and the component
//   stays connected, so an Euler circuit exists; walk it and delete the
//   virtual edges.  Every deletion splits one closed walk into two, therefore
//   the original edges are covered by exactly o/2 trails.  Together with the
//   lower bound this is optimal.
//   o == 0: all degrees are even and the component is connected, so one Euler
//   circuit (one stroke) exists, and one stroke is clearly necessary.
//
// ALGORITHM
//   DSU over the vertices (lazy initialisation: par[v] == 0 means "not
//   touched yet", so the O(N) reset is replaced by an O(M) reset of only the
//   vertices that actually occur).  For each component count the odd-degree
//   vertices and add (o > 0 ? o/2 : 1).
//   Time O(M * alpha(N)) per test case, memory O(N + M) only for the input
//   itself (the arrays below are O(N)).
//
// NOTE ON 379 (no modular inverse / no primality assumption): none used here.
// NOTE ON 10 (shifts with count >= 32): the only shift is "deg[v] & 1", a
// bitwise AND, never a shift.
// NOTE: all arithmetic fits in int (degrees <= 2*10^5) and the answer is at
// most M, which is printed through long long for uniformity.

#include <cstdio>

static const int MAXN = 100000 + 5;

static int par[MAXN];    // par[v] == 0  <=>  v has not appeared in this case
static int sz[MAXN];     // size of the DSU tree, valid for roots only
static int deg[MAXN];    // degree inside the current test case
static int oddCnt[MAXN]; // oddCnt[root] = number of odd-degree vertices
static int seen[MAXN];   // seen[root] == 1  <=>  root already in roots[]
static int touched[MAXN], nTouched;
static int roots[MAXN], nRoots;

static int findRoot(int x) {
    int r = x;
    while (par[r] != r) r = par[r];
    while (par[x] != r) {        // full path compression
        int nx = par[x];
        par[x] = r;
        x = nx;
    }
    return r;
}

static void touch(int v) {
    if (par[v] == 0) {
        par[v] = v;
        sz[v] = 1;
        deg[v] = 0;
        touched[nTouched++] = v;
    }
}

static void unite(int a, int b) {
    int ra = findRoot(a), rb = findRoot(b);
    if (ra == rb) return;
    if (sz[ra] < sz[rb]) { int t = ra; ra = rb; rb = t; }
    par[rb] = ra;
    sz[ra] += sz[rb];
}

int main() {
    int n, m;
    while (std::scanf("%d %d", &n, &m) == 2) {
        (void)n;                 // only needed for reading the case header
        nTouched = 0;
        nRoots = 0;

        for (int i = 0; i < m; ++i) {
            int a, b;
            if (std::scanf("%d %d", &a, &b) != 2) return 0;
            touch(a);
            touch(b);
            ++deg[a];
            ++deg[b];
            unite(a, b);
        }

        // collect the components that contain at least one edge
        for (int i = 0; i < nTouched; ++i) {
            int v = touched[i];
            int r = findRoot(v);
            if (!seen[r]) {
                seen[r] = 1;
                roots[nRoots++] = r;
                oddCnt[r] = 0;
            }
            oddCnt[r] += deg[v] & 1;
        }

        long long ans = 0;
        for (int i = 0; i < nRoots; ++i) {
            int o = oddCnt[roots[i]];
            ans += (o > 0) ? (o / 2) : 1;   // proven formula above
        }
        std::printf("%lld\n", ans);

        // Reset exactly what must survive across cases: par[v] = 0 makes v
        // untouched again (touch() then re-initialises deg[v] and sz[v]), and
        // seen[root] = 0 makes the root reusable.  deg[] and oddCnt[] need no
        // reset because both are (re)initialised before their first use in the
        // next case, so the reset stays O(M) instead of O(N).
        for (int i = 0; i < nTouched; ++i) {
            int v = touched[i];
            par[v] = 0;
        }
        for (int i = 0; i < nRoots; ++i) {
            int r = roots[i];
            seen[r] = 0;
        }
    }
    return 0;
}
