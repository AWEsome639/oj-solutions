#include <bits/stdc++.h>
// Hydro bzoj-P2324 [ZJOI2011] Rescue Pikachu
//
// Model.
//   0 is the start town, 1..n are bases.  Bases can only be entered in the
//   order 1,2,...,n: before base v-1 is destroyed nobody may enter base v.
//   Entering a base destroys it.  k people start at 0 and walk; minimise the
//   total walked length until base n is destroyed.
//
//   Let d[i][j] (i < j) be the shortest i->j walk whose intermediate bases are
//   all < j: by the time we walk to j every base 1..j-1 is already destroyed,
//   so exactly those bases may be crossed.  Restricted Floyd:
//   relax only while the intermediate t is strictly smaller than max(i,j).
//
//   Every base is destroyed exactly once and is entered from some smaller base
//   (this "predecessor" is 0 for the first base of a route).  A set of routes
//   is then a functional graph that is a union of increasing paths, each path
//   starting at 0, and 0 may be the predecessor of at most k bases (k routes).
//   That is a min-cost matching / flow:
//       S -> L[0] cap k,  S -> L[i] cap 1 (i>=1)
//       L[i] -> R[j] cap 1 cost d[i][j]  (0 <= i < j <= n)
//       R[j] -> T cap 1                  (each base destroyed once)
//   Push exactly n units, answer = min cost.  Routes are schedulable in index
//   order, so timing never adds a constraint.
//
// Complexity: Floyd O(n^3), then a min-cost flow of value n on O(n) nodes and
// O(n^2) edges -> O(n * SPFA) whose practical size is tiny for n <= 150.
// All distances / the answer fit in signed 64-bit (path <= 151*1e4, sum <= 150x).
using namespace std;

typedef long long ll;
static const ll INF = (ll)4e17;

static int n, m, k;
static ll dmat[155][155];

struct Edge { int to, nxt, cap; ll cost; };
static vector<Edge> es;
static int head[400], ec;

static void addEdge(int u, int v, int cap, ll cost) {
    es.push_back({v, head[u], cap, cost}); head[u] = ec++;
    es.push_back({u, head[v], 0, -cost});  head[v] = ec++;
}

int main() {
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= n; j++) dmat[i][j] = (i == j ? 0 : INF);
    for (int i = 0; i < m; i++) {
        int a, b; ll l;
        if (scanf("%d %d %lld", &a, &b, &l) != 3) return 0;
        if (l < dmat[a][b]) { dmat[a][b] = l; dmat[b][a] = l; }
    }
    // restricted Floyd: intermediate t only when t < max(i,j)
    for (int t = 0; t <= n; t++)
        for (int i = 0; i <= n; i++) {
            if (dmat[i][t] >= INF) continue;
            for (int j = 0; j <= n; j++) {
                if (t >= (i > j ? i : j)) continue;
                if (dmat[t][j] >= INF) continue;
                ll v = dmat[i][t] + dmat[t][j];
                if (v < dmat[i][j]) dmat[i][j] = v;
            }
        }

    int S = 0, T = 1;
    int L0 = 2;            // L(i) = L0 + i, i in [0,n]
    int R0 = L0 + (n + 1); // R(j) = R0 + (j-1), j in [1,n]
    int V = R0 + n;
    for (int i = 0; i < V; i++) head[i] = -1;
    ec = 0;
    es.reserve(4 * (n + 1) * (n + 1) + 8 * n + 16);
    addEdge(S, L0, k, 0);
    for (int i = 1; i <= n; i++) addEdge(S, L0 + i, 1, 0);
    for (int j = 1; j <= n; j++) addEdge(R0 + j - 1, T, 1, 0);
    for (int i = 0; i <= n; i++)
        for (int j = i + 1; j <= n; j++)
            if (dmat[i][j] < INF) addEdge(L0 + i, R0 + j - 1, 1, dmat[i][j]);

    ll total = 0;
    int flow = 0;
    vector<ll> dist(V);
    vector<int> pre(V), pe(V);
    vector<char> inq(V);
    while (flow < n) {
        for (int i = 0; i < V; i++) { dist[i] = INF; inq[i] = 0; }
        deque<int> q;
        dist[S] = 0; q.push_back(S); inq[S] = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop_front(); inq[u] = 0;
            for (int e = head[u]; e != -1; e = es[e].nxt) {
                if (es[e].cap <= 0) continue;
                int v = es[e].to;
                ll nd = dist[u] + es[e].cost;
                if (nd < dist[v]) {
                    dist[v] = nd; pre[v] = u; pe[v] = e;
                    if (!inq[v]) { inq[v] = 1; q.push_back(v); }
                }
            }
        }
        if (dist[T] >= INF) break;
        int push = n - flow;
        for (int v = T; v != S; v = pre[v]) push = min(push, es[pe[v]].cap);
        for (int v = T; v != S; v = pre[v]) {
            es[pe[v]].cap -= push;
            es[pe[v] ^ 1].cap += push;
        }
        total += (ll)push * dist[T];
        flow += push;
    }
    printf("%lld\n", total);
    return 0;
}
