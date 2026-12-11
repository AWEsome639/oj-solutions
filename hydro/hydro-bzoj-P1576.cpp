// bzoj-P1576 [USACO09JAN] Safe Travel G
//
// Straight statement:
//   undirected connected graph, positive weights, the shortest path from 1 to
//   every vertex is UNIQUE.  For every vertex x >= 2 let e(x) be the last road
//   of that unique shortest path.  Print the length of a shortest 1 -> x walk
//   that does not use e(x) (and -1 if impossible).  n <= 1e5, m <= 2e5, w<=1000.
//
// Derivation (why one dijkstra + tree-path painting is enough):
//   1) Run dijkstra from 1 -> dist[].  Because the shortest path is unique, the
//      edges (par[v], v) with dist[par[v]] + w == dist[v] form a spanning tree
//      (the shortest path tree, SPT) in which par[v] is the predecessor of v.
//      e(v) is exactly the tree edge (par[v], v).
//   2) Delete the tree edge e(x): the SPT splits into "subtree of x" (S) and
//      the rest (R).  Any 1 -> x road must leave R and enter S through some
//      road (u,v) with u in R, v in S.  In a tree, u and v are on opposite
//      sides of the cut iff e(x) lies on the tree path u..v.  So the roads that
//      can "replace" e(x) are exactly the roads whose tree path covers e(x).
//   3) For such a road the cheapest route using it is
//         1 --(SPT)--> u --(w)--> v --(SPT, upwards)--> x  ,
//      whose length is dist[u] + w + dist[v] - dist[x]   (dist[v] is the length
//      of the SPT path 1..v, so it is a lower bound on any route whose last
//      non-tree edge is (u,v); weights are positive so optimal routes are
//      simple and the bound is tight).
//   4) Hence  ans[x] = min{ dist[u]+w+dist[v] : road (u,v) covers e(x) } - dist[x].
//      Paint the tree paths: sort the non-tree roads by key K = dist[u]+w+dist[v]
//      ascending, and for each one walk both endpoints up to their LCA, giving
//      the still-unpainted tree edges the value K.  A dsu "jump to the highest
//      ancestor whose incoming edge is still unpainted" makes every tree edge
//      painted at most once  =>  O((n+m) log n) total.
//   5) Parallel roads: merged by minimum weight (a heavier copy is dominated in
//      every dist[] term; official data has no duplicate pair anyway).
//
// Output: n-1 lines, line i-1 = answer for vertex i (2..n), -1 if unreachable.

#include <cstdio>
#include <vector>
#include <queue>
#include <algorithm>
#include <cstring>

static const int MAXN = 100005;
static const int MAXM = 200005;
static const long long INF = (long long)4e18;

int n, m;

// merged road list
static int eu[MAXM], ev[MAXM], ew[MAXM];
static int ecnt;

// CSR adjacency over merged roads
static int head[MAXN], nxt[2 * MAXM], to[2 * MAXM], wt[2 * MAXM], eid[2 * MAXM];
static int arcnt;

static long long dist[MAXN];
static int par[MAXN];      // SPT parent (par[1] = 1)
static int parEdge[MAXN];  // merged edge id of (par[v], v)
static char isTree[MAXM];

static int dsu[MAXN];

static int findRoot(int x) {
    while (dsu[x] != x) {
        dsu[x] = dsu[dsu[x]];
        x = dsu[x];
    }
    return x;
}

struct Road {
    long long key;
    int u, v;
};

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;

    // ---------- read + merge parallel roads by minimum weight ----------
    static int ra[MAXM], rb[MAXM], rw[MAXM];
    for (int i = 0; i < m; i++) {
        int a, b, w;
        if (scanf("%d %d %d", &a, &b, &w) != 3) return 0;
        ra[i] = a; rb[i] = b; rw[i] = w;
    }
    ecnt = 0;
    // insertion-sort-free merge: keep the smallest weight per (min,max) pair.
    // m is only 2e5, so allocate one slot and use a hash-free sort on packed keys.
    {
        // pack (min-1)*n + (max-1) into a 64-bit key for sorting
        std::vector<std::pair<long long, int> > ord;
        ord.reserve(m);
        for (int i = 0; i < m; i++) {
            int a = ra[i], b = rb[i];
            if (a > b) { int t = a; a = b; b = t; }
            long long key = (long long)(a - 1) * n + (b - 1);
            ord.push_back(std::make_pair(key, i));
        }
        std::sort(ord.begin(), ord.end(),
                  [](const std::pair<long long, int> &x, const std::pair<long long, int> &y) {
                      if (x.first != y.first) return x.first < y.first;
                      return rw[x.second] < rw[y.second];
                  });
        for (size_t i = 0; i < ord.size(); i++) {
            if (i > 0 && ord[i].first == ord[i - 1].first) continue; // heavier copy dropped
            int id = ord[i].second;
            int a = ra[id], b = rb[id];
            if (a > b) { int t = a; a = b; b = t; }
            eu[ecnt] = a; ev[ecnt] = b; ew[ecnt] = rw[id];
            ecnt++;
        }
    }
    m = ecnt;

    // ---------- CSR ----------
    arcnt = 0;
    for (int i = 1; i <= n; i++) head[i] = -1;
    for (int i = 0; i < m; i++) {
        int a = eu[i], b = ev[i], w = ew[i];
        to[arcnt] = b; wt[arcnt] = w; eid[arcnt] = i; nxt[arcnt] = head[a]; head[a] = arcnt++;
        to[arcnt] = a; wt[arcnt] = w; eid[arcnt] = i; nxt[arcnt] = head[b]; head[b] = arcnt++;
    }

    // ---------- dijkstra from 1 ----------
    for (int i = 1; i <= n; i++) dist[i] = INF;
    typedef std::pair<long long, int> P;
    std::priority_queue<P, std::vector<P>, std::greater<P> > pq;
    dist[1] = 0;
    pq.push(std::make_pair(0LL, 1));
    while (!pq.empty()) {
        P cur = pq.top();
        pq.pop();
        int u = cur.second;
        if (cur.first != dist[u]) continue;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            long long nd = cur.first + wt[e];
            if (nd < dist[v]) {
                dist[v] = nd;
                pq.push(std::make_pair(nd, v));
            }
        }
    }

    // ---------- extract the SPT ----------
    // shortest paths are unique => for v != 1 exactly one road satisfies
    // dist[u] + w == dist[v]
    for (int v = 1; v <= n; v++) { par[v] = 0; parEdge[v] = -1; }
    par[1] = 1;
    for (int i = 0; i < m; i++) {
        if (isTree[i]) continue;
        int u = eu[i], v = ev[i], w = ew[i];
        if (dist[u] != INF && dist[v] != INF) {
            if (dist[u] + w == dist[v] && par[v] == 0) { par[v] = u; parEdge[v] = i; }
            else if (dist[v] + w == dist[u] && par[u] == 0) { par[u] = v; parEdge[u] = i; }
        }
    }
    for (int v = 2; v <= n; v++)
        if (par[v] != 0 && parEdge[v] >= 0) isTree[parEdge[v]] = 1;

    // ---------- non-tree roads, sorted by K = dist[u]+w+dist[v] ----------
    std::vector<Road> cand;
    cand.reserve(m);
    for (int i = 0; i < m; i++) {
        if (isTree[i]) continue;
        int u = eu[i], v = ev[i], w = ew[i];
        if (dist[u] == INF || dist[v] == INF) continue;
        Road r;
        r.key = dist[u] + (long long)w + dist[v];
        r.u = u; r.v = v;
        cand.push_back(r);
    }
    std::sort(cand.begin(), cand.end(), [](const Road &x, const Road &y) { return x.key < y.key; });

    // ---------- paint tree paths ----------
    static long long ans[MAXN];
    for (int v = 1; v <= n; v++) { ans[v] = -1; dsu[v] = v; }
    for (size_t k = 0; k < cand.size(); k++) {
        int a = findRoot(cand[k].u);
        int b = findRoot(cand[k].v);
        while (a != b) {
            if (dist[a] < dist[b]) { int t = a; a = b; b = t; }
            // incoming tree edge of 'a' lies on the u..v path -> cheapest repaint
            if (dist[a] == INF) break;           // safety, cannot happen
            ans[a] = cand[k].key - dist[a];
            dsu[a] = findRoot(par[a]);           // 'a' is now painted, jump over it
            a = findRoot(a);
        }
    }

    // ---------- output ----------
    char buf[24];
    for (int v = 2; v <= n; v++) {
        if (ans[v] < 0) { putchar('-'); putchar('1'); putchar('\n'); continue; }
        long long x = ans[v];
        int len = 0;
        if (x == 0) buf[len++] = '0';
        while (x > 0) { buf[len++] = (char)('0' + (int)(x % 10)); x /= 10; }
        while (len > 0) putchar(buf[--len]);
        putchar('\n');
    }
    return 0;
}
