// LOJ 3255 -- JOI 2020 Final T4 "Olympic Bus"
// Submit target: LibreOJ displayId 3255 (API problemId 3255), checker lines.
//
// ---------------------------------------------------------------------------
// Problem restated
// ---------------------------------------------------------------------------
// Directed graph, n <= 200 vertices, m <= 5e4 edges. Edge i is u_i -> v_i with
// fare c_i and flip cost d_i.  We may reverse at most one edge (paying d_i).
// After that, both trips (1 -> n and n -> 1) use the same modified graph.
// Minimize  dist_new(1,n) + dist_new(n,1) + (d_i if edge i is flipped else 0).
// Print -1 when one of the two trips is impossible.
//
// ---------------------------------------------------------------------------
// Algorithm and proof
// ---------------------------------------------------------------------------
// Notation: G is the original graph, G_i is G with edge i removed and with the
// extra edge v_i -> u_i of weight c_i.
//
// For a fixed i let f_i = dist_{G_i}(1,n).  A shortest 1 -> n walk in G_i is
// simple, so it either avoids the new edge or uses it exactly once:
//   (B) avoids it : a path of G - i, cost = dist_{G-i}(1,n).
//   (A) uses v->u : (1 -> v_i in G-i) + (v_i -> u_i) + (u_i -> n in G-i),
//                   cost = dist_{G-i}(1,v_i) + c_i + dist_{G-i}(u_i,n).
// Hence f_i = min(A_i, B_i).  Running the same routine on the reversed graph
// gives g_i = dist_{G_i}(n,1).
//
// Cheap evaluation of the two "without edge i" distances:
//   * Build one SPT of G rooted at 1 (parS[x] = parent edge of x).  Removing an
//     edge that is not the parent edge of x keeps the tree path to x intact, so
//     dist_{G-i}(1,x) = dist_G(1,x).  Only the <= n-1 SPT edges need a rerun.
//   * Build one SPT of the reversed graph rooted at n (parT[x] = first edge of
//     the chosen shortest path x -> n in G).  The chosen path x -> ... -> n is
//     simple and starts with an edge different from i whenever parT[x] != i, so
//     it never uses i (i leaves x).  Again only <= n-1 edges need a rerun.
//   * dist_{G-i}(1,n) : if i is on the tree path 1 -> n use the rerun of
//     G-i from 1, else it is dist_G(1,n).
//   * dist_{G-i}(u_i,n) : rerun on the reversed graph from n when parT[u_i]=i,
//     else dist_G(u_i,n) (path u_i -> ... -> n avoids i as argued above).
//
// Each rerun is an O(n^2) dense Dijkstra on a cost matrix.  The two SPTs have
// at most 2(n-1) edges in total and every such edge needs one rerun (two when
// it belongs to both trees), so the total is
//   O(m + n^2 + n * n^2) = O(n^3 + m),  n = 200.
//
// Final answer:
//   * no flip : dist_G(1,n) + dist_G(n,1)
//   * flip i  : f_i + g_i + d_i   (both trips in the same G_i)
//   * take the minimum; if all options are infinite print -1.
//
// ---------------------------------------------------------------------------
// Subtask coverage (from the statement)
// ---------------------------------------------------------------------------
//   Subtask 1  m <= 1e3        : general solution.
//   Subtask 2  duplicated edge pairs : parallel edges stored as
//                                (min, count, second min), so deleting one
//                                copy is exact.
//   Subtask 3  all c_i = 0     : zero weights supported (strict relaxation
//                                keeps the SPT acyclic; ties are fine).
//   Subtask 4  no restrictions : general solution.
//
// ---------------------------------------------------------------------------
// Pitfalls handled
// ---------------------------------------------------------------------------
//   * c_i may be 0, so equal distances / zero-weight edges must not break the
//     parent tree: children are only relaxed after their parent is settled, so
//     par pointers are acyclic.
//   * c_i <= 1e6, path <= 199 * 1e6, d_i <= 1e9: long long everywhere.
//   * Two parallel edges with the same cost: the parent is a single edge id;
//     deleting the other copy does not invalidate the parent path.
//   * INF = 1e18 and two INF values are never added.
//
#include <cstdio>
#include <cstring>
#include <cmath>
#include <algorithm>
using namespace std;

typedef long long ll;

static const ll INF = (ll)1000000000000000000LL;  // 1e18
static const int MAXN = 205;
static const int MAXM = 50005;

static int n, m;
static int U[MAXM], V[MAXM];
static ll  C[MAXM], D[MAXM];

// Edge list of the graph currently processed (possibly reversed).
static int uu[MAXM], vv[MAXM];
static ll  cc[MAXM];

// Cost matrix of the current graph: min cost, second smallest distinct cost,
// number of edges attaining the min, and one edge id attaining the min.
static ll  w1[MAXN][MAXN];
static ll  w2[MAXN][MAXN];
static int cnt1[MAXN][MAXN];
static int bid[MAXN][MAXN];

static ll dS[MAXN], dT[MAXN];
static int parS[MAXN], parT[MAXN];

static ll dist[MAXN];
static bool done[MAXN];

// Dense Dijkstra.  trans = false: relax along u -> v.
// trans = true : graph is transposed, so the weight of u -> v is w1[v][u];
//                a shortest path found this way is a path to the sink in G.
// ovu/ovv/ovw (if ovu >= 0) replaces the weight of one pair (edge removal).
static void dijkstra(bool trans, int s, int ovu, int ovv, ll ovw,
                     ll *out, int *par) {
    for (int i = 0; i < n; ++i) { out[i] = INF; done[i] = false; }
    out[s] = 0;
    if (par) for (int i = 0; i < n; ++i) par[i] = -1;
    for (int it = 0; it < n; ++it) {
        int u = -1;
        ll best = INF;
        for (int i = 0; i < n; ++i)
            if (!done[i] && out[i] < best) { best = out[i]; u = i; }
        if (u < 0) break;
        done[u] = true;
        for (int v = 0; v < n; ++v) {
            ll w, e;
            if (trans) {
                w = (v == ovu && u == ovv) ? ovw : w1[v][u];
                e = bid[v][u];
            } else {
                w = (u == ovu && v == ovv) ? ovw : w1[u][v];
                e = bid[u][v];
            }
            if (w >= INF) continue;
            if (out[u] + w < out[v]) {
                out[v] = out[u] + w;
                if (par) par[v] = (int)e;
            }
        }
    }
}

// Rebuilds the cost matrix from the current orientation's edge list.
static void buildMatrix() {
    for (int i = 0; i < MAXN; ++i)
        for (int j = 0; j < MAXN; ++j) {
            w1[i][j] = w2[i][j] = INF;
            cnt1[i][j] = 0;
            bid[i][j] = -1;
        }
    for (int i = 0; i < m; ++i) {
        int u = uu[i], v = vv[i];
        ll c = cc[i];
        if (c < w1[u][v]) {
            w2[u][v] = w1[u][v];
            w1[u][v] = c;
            cnt1[u][v] = 1;
            bid[u][v] = i;
        } else if (c == w1[u][v]) {
            ++cnt1[u][v];
        } else if (c < w2[u][v]) {
            w2[u][v] = c;
        }
    }
}

// Minimum weight of pair (u_i, v_i) after deleting edge i.
static ll withoutEdge(int id) {
    int u = uu[id], v = vv[id];
    if (cc[id] == w1[u][v] && cnt1[u][v] == 1) return w2[u][v];
    return w1[u][v];
}

// Fills f[i] = dist in (current graph with edge i flipped) from source to sink.
// Returns the plain distance source -> sink in the current graph.
static ll solveOnce(int rev, ll *f) {
    for (int i = 0; i < m; ++i) {
        if (!rev) { uu[i] = U[i]; vv[i] = V[i]; }
        else      { uu[i] = V[i]; vv[i] = U[i]; }
        cc[i] = C[i];
    }
    buildMatrix();
    int S = 0, T = n - 1;

    dijkstra(false, S, -1, -1, -1, dS, parS);   // 1 -> x
    dijkstra(true,  T, -1, -1, -1, dT, parT);   // x -> n

    // Edges of the chosen SPT path S -> T.
    static bool onPath[MAXM];
    for (int i = 0; i < m; ++i) onPath[i] = false;
    for (int x = T, step = 0; step < n; ++step) {
        if (x == S) break;
        int e = parS[x];
        if (e < 0) break;
        onPath[e] = true;
        x = uu[e];
    }

    static ll altSv[MAXM], altSt[MAXM], altTu[MAXM];
    for (int i = 0; i < m; ++i) altSv[i] = altSt[i] = altTu[i] = INF;

    // Reruns from S for edges that are parent edges of the 1-rooted SPT.
    for (int i = 0; i < m; ++i) {
        if (parS[vv[i]] != i) continue;
        dijkstra(false, S, uu[i], vv[i], withoutEdge(i), dist, NULL);
        altSv[i] = dist[vv[i]];
        altSt[i] = dist[T];
    }
    // Reruns from T on the transposed graph for parent edges of the n-rooted
    // SPT; in the transposed graph, deleting G's edge i is deleting (v_i,u_i).
    for (int i = 0; i < m; ++i) {
        if (parT[uu[i]] != i) continue;
        dijkstra(true, T, vv[i], uu[i], withoutEdge(i), dist, NULL);
        altTu[i] = dist[uu[i]];
    }

    for (int i = 0; i < m; ++i) {
        // (A) the trip uses the flipped edge v_i -> u_i.
        ll dv = (parS[vv[i]] == i) ? altSv[i] : dS[vv[i]];
        ll du = (parT[uu[i]] == i) ? altTu[i] : dT[uu[i]];
        ll A = INF;
        if (dv < INF && du < INF) A = dv + cc[i] + du;

        // (B) the trip avoids the flipped edge.
        ll B = onPath[i] ? altSt[i] : dS[T];

        f[i] = A < B ? A : B;
    }
    return dS[T];
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; ++i) {
        scanf("%d %d %lld %lld", &U[i], &V[i], &C[i], &D[i]);
        --U[i]; --V[i];
    }

    static ll fs[MAXM], ft[MAXM];
    ll baseF = solveOnce(0, fs);   // dist_G(1,n)
    ll baseR = solveOnce(1, ft);   // dist_G(n,1)

    ll ans = INF;
    if (baseF < INF && baseR < INF) ans = baseF + baseR;
    for (int i = 0; i < m; ++i) {
        if (fs[i] >= INF || ft[i] >= INF) continue;
        ll cand = fs[i] + ft[i] + D[i];
        if (cand < ans) ans = cand;
    }
    if (ans >= INF) puts("-1");
    else printf("%lld\n", ans);
    return 0;
}
