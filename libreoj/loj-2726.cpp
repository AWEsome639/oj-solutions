// LOJ #2726 "JOI 2015 Final" JOI Park
// ---------------------------------------------------------------------------
// Model: undirected connected graph. Choose a natural number X. Let
//   S = { v : dist(1,v) <= X }  (dist = shortest path length).
// All vertices of S are joined pairwise by underground passages (cost C*X).
// Every road with both endpoints in S is removed; all other roads are repaired
// at cost equal to their length. Minimize total cost.
//
// Derivation (kept in source as required):
//   1) For a fixed X, a road (u,v) is removed iff u and v are both in S,
//      i.e. iff max(dist[u], dist[v]) <= X. Therefore
//        cost(X) = C*X + totalW - sum_{e: mx_e <= X} w_e,
//      where totalW is the sum of all road lengths and mx_e = max(dist[u],dist[v]).
//   2) Between two consecutive distinct distance values there is no change of S,
//      so cost(X) = C*X + const on that interval; as C >= 1, the minimum on the
//      interval is attained at its left endpoint. Thus it suffices to try
//        X in {0} U { dist[v] : v }.
//   3) Sort roads by mx_e ascending and sweep candidate X ascending with a
//      single pointer: removed += w for all mx_e <= X, then
//        cost = C*X + totalW - removed.
//
// Complexity: Dijkstra O((N+M) log N), sorting O(M log M), sweep O(N+M);
// memory O(N+M). Answer bound ~ 1e15, so all arithmetic uses long long.
// Standard I/O (judgeInfo has no fileIo field; no freopen); output one integer.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

typedef long long ll;

static const ll INF = (ll)4e18;

int n, m, C;

struct Edge {
    int u, v, d;
    ll mx;
};

int main() {
    if (scanf("%d %d %d", &n, &m, &C) != 3) return 0;

    vector<vector<pair<int, int> > > adj(n + 1);
    vector<Edge> edges(m);
    for (int i = 0; i < m; ++i) {
        int a, b, d;
        scanf("%d %d %d", &a, &b, &d);
        edges[i].u = a;
        edges[i].v = b;
        edges[i].d = d;
        adj[a].push_back(make_pair(b, d));
        adj[b].push_back(make_pair(a, d));
    }

    // Dijkstra from vertex 1.
    vector<ll> dist(n + 1, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int> >, greater<pair<ll, int> > > pq;
    dist[1] = 0;
    pq.push(make_pair(0LL, 1));
    while (!pq.empty()) {
        pair<ll, int> cur = pq.top();
        pq.pop();
        ll du = cur.first;
        int u = cur.second;
        if (du != dist[u]) continue;
        for (size_t k = 0; k < adj[u].size(); ++k) {
            int v = adj[u][k].first;
            int w = adj[u][k].second;
            if (du + w < dist[v]) {
                dist[v] = du + w;
                pq.push(make_pair(dist[v], v));
            }
        }
    }

    ll totalW = 0;
    for (int i = 0; i < m; ++i) {
        totalW += (ll)edges[i].d;
        edges[i].mx = max(dist[edges[i].u], dist[edges[i].v]);
    }

    // Candidate X values: 0 and every dist[v].
    vector<ll> xs;
    xs.reserve(n + 1);
    xs.push_back(0);
    for (int v = 1; v <= n; ++v) xs.push_back(dist[v]);
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());

    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) {
        return a.mx < b.mx;
    });

    ll ans = (ll)4e18;
    ll removed = 0;
    int p = 0;
    for (size_t i = 0; i < xs.size(); ++i) {
        ll X = xs[i];
        while (p < m && edges[p].mx <= X) {
            removed += (ll)edges[p].d;
            ++p;
        }
        ll cost = (ll)C * X + (totalW - removed);
        if (cost < ans) ans = cost;
    }

    printf("%lld\n", ans);
    return 0;
}
