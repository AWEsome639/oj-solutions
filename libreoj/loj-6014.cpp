// LibreOJ 6014 - "Network Flow 24 Problems" Longest k-overlapping interval set
//
// Problem: given n open intervals (l_i, r_i) and k, choose a subset S such that
// no point is covered by more than k chosen intervals, maximizing the sum of
// lengths |r_i - l_i|.  The input may contain l_i > r_i; swap them first.
//
// Model: coordinate-compress all endpoints.  Build a path (chain) over the
// sorted coordinates with edges i -> i+1 of capacity k and cost 0.  For every
// interval add an edge l -> r of capacity 1 and cost -(r-l).  Send k units of
// flow from the first coordinate to the last and take minus the minimum cost.
//
// Why it is exact:
//  * Any integral flow of value k decomposes into k paths.  Original edges only
//    go forward, so each path visits a sequence of pairwise non-overlapping
//    intervals (open intervals may touch: r_a <= l_b suffices).  At any cut
//    between two consecutive coordinates exactly k units cross it, and every
//    chosen interval crossing that cut carries one unit, hence at most k chosen
//    intervals cover any point.
//  * Conversely, an optimal set S has maximum depth <= k.  Interval graphs are
//    perfect, and the greedy coloring that sorts by left endpoint and reuses
//    the smallest color whose last right endpoint is <= the current left
//    endpoint uses at most depth(S) <= k colors.  Each color class is a chain of
//    non-overlapping intervals, i.e. one flow path; the k paths give a flow of
//    value k with total cost -sum(lengths).
//  * Capacities are integral, so the min-cost flow has an integral optimum, and
//    successive shortest augmenting paths (SPFA, negative costs allowed) find it.
//
// Costs are negative, but the residual graph never has a negative cycle while
// the current flow is min-cost for its value, which is the invariant of the
// successive shortest path algorithm.
//
// Complexity: V <= 2n+1 vertices, E <= 3n edges, at most k <= 3 augmentations,
// each SPFA O(V*E) worst case, tiny for n <= 500.  O(k*n^2) time, O(n) memory.

#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

struct Edge {
    int to;
    int cap;
    ll cost;
    int rev;
};

static const int MAXV = 1005;
static const ll INF = (1LL << 60);

static vector<Edge> g[MAXV];

static void addEdge(int u, int v, int cap, ll cost) {
    Edge a;
    a.to = v;
    a.cap = cap;
    a.cost = cost;
    a.rev = (int)g[v].size();
    g[u].push_back(a);
    Edge b;
    b.to = u;
    b.cap = 0;
    b.cost = -cost;
    b.rev = (int)g[u].size() - 1;
    g[v].push_back(b);
}

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    vector<ll> L(n), R(n), xs;
    xs.reserve(2 * n);
    for (int i = 0; i < n; ++i) {
        ll l, r;
        if (scanf("%lld %lld", &l, &r) != 2) return 0;
        if (l > r) {
            ll t = l;
            l = r;
            r = t;
        }
        L[i] = l;
        R[i] = r;
        if (l < r) {
            xs.push_back(l);
            xs.push_back(r);
        }
    }
    if (xs.empty() || k <= 0) {
        printf("0\n");
        return 0;
    }
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    int V = (int)xs.size();
    for (int i = 0; i < V; ++i) g[i].clear();

    for (int i = 0; i + 1 < V; ++i) addEdge(i, i + 1, k, 0);
    for (int i = 0; i < n; ++i) {
        if (L[i] >= R[i]) continue;
        int a = (int)(lower_bound(xs.begin(), xs.end(), L[i]) - xs.begin());
        int b = (int)(lower_bound(xs.begin(), xs.end(), R[i]) - xs.begin());
        addEdge(a, b, 1, -(R[i] - L[i]));
    }

    int s = 0, t = V - 1;
    int flow = 0;
    ll total = 0;
    while (flow < k) {
        vector<ll> dist(V, INF);
        vector<int> pv(V, -1), pe(V, -1);
        vector<char> inq(V, 0);
        vector<int> q;
        q.reserve(V);
        dist[s] = 0;
        q.push_back(s);
        inq[s] = 1;
        size_t head = 0;
        while (head < q.size()) {
            int u = q[head++];
            inq[u] = 0;
            for (int ei = 0; ei < (int)g[u].size(); ++ei) {
                Edge &e = g[u][ei];
                if (e.cap <= 0) continue;
                if (dist[u] + e.cost < dist[e.to]) {
                    dist[e.to] = dist[u] + e.cost;
                    pv[e.to] = u;
                    pe[e.to] = ei;
                    if (!inq[e.to]) {
                        inq[e.to] = 1;
                        q.push_back(e.to);
                    }
                }
            }
        }
        if (dist[t] >= INF) break;
        int add = k - flow;
        for (int v = t; v != s; v = pv[v]) {
            if (g[pv[v]][pe[v]].cap < add) add = g[pv[v]][pe[v]].cap;
        }
        for (int v = t; v != s; v = pv[v]) {
            Edge &e = g[pv[v]][pe[v]];
            e.cap -= add;
            g[v][e.rev].cap += add;
            total += (ll)add * e.cost;
        }
        flow += add;
    }
    printf("%lld\n", -total);
    return 0;
}
