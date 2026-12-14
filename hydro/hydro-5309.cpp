// Hydro 5309 / luogu P1251  Napkin Planning Problem  (min cost max flow)
//
// MODEL
//   Days 1..N.  Day i needs r[i] clean napkins.  Buy new: p each.
//   Fast wash: m days, f each.  Slow wash: n days (n>m), s each (s<f).
//   Every napkin used on day i becomes dirty at the END of day i and can then be
//   (a) thrown away, (b) kept dirty for a later wash, (c) sent to fast/slow wash.
//
//   Split each day into two nodes:
//       A_i = "dirty side"   (r[i] dirty napkins appear here after day i)
//       B_i = "clean side"   (r[i] clean napkins must leave here on day i)
//
//   Edges (cap, cost):
//       S  -> A_i        r[i] , 0      exactly r[i] napkins get dirty on day i
//       B_i -> T         r[i] , 0      day i consumes r[i] clean napkins
//       S  -> B_i        INF  , p      buy a new napkin usable on day i
//       A_i -> A_{i+1}   INF  , 0      keep a dirty napkin for a later wash
//       A_i -> B_{i+m}   INF  , f      fast wash started at the end of day i
//       A_i -> B_{i+n}   INF  , s      slow wash started at the end of day i
//                                      (only when the target day exists)
//
//   Every unit of flow is one napkin; the only way to cross from S to T is
//   "become dirty" -> (optional waiting) -> (optional wash) -> "be consumed",
//   or "be bought" -> "be consumed".  Hence a flow of value F = sum r[i] that
//   costs as little as possible is exactly a cheapest legal plan.
//   Min cost of the max flow (max flow is always sum r[i], buying alone proves
//   feasibility) = answer.
//
// ALGORITHM
//   Successive shortest paths with Johnson potentials + Dijkstra.
//   All original costs are >= 0, so potentials start at 0 and every reduced
//   cost stays >= 0 afterwards; the real distance of T equals pot[T], which is
//   the marginal cost of one more unit of flow.
//   Complexity: O(K * E log V) where K = number of augmentations,
//   V = 2N+2 <= 4002, E <= 6N+2.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll INFLL = (ll)4e18;

struct MinCostFlow {
    struct Edge { int to, rev; ll cap, cost; };
    int n;
    vector<vector<Edge> > g;
    explicit MinCostFlow(int n_) : n(n_), g(n_) {}
    void add(int u, int v, ll cap, ll cost) {
        Edge a; a.to = v; a.rev = (int)g[v].size(); a.cap = cap; a.cost = cost;
        Edge b; b.to = u; b.rev = (int)g[u].size(); b.cap = 0;   b.cost = -cost;
        g[u].push_back(a);
        g[v].push_back(b);
    }
    // push at most want units from s to t, return the minimum cost
    ll minCost(int s, int t, ll want) {
        vector<ll> pot(n, 0), dist(n);
        vector<int> pv(n), pe(n);
        ll flow = 0, cost = 0;
        while (flow < want) {
            fill(dist.begin(), dist.end(), INFLL);
            dist[s] = 0;
            priority_queue<pair<ll,int>, vector<pair<ll,int> >, greater<pair<ll,int> > > pq;
            pq.push(make_pair((ll)0, s));
            while (!pq.empty()) {
                pair<ll,int> cur = pq.top(); pq.pop();
                ll d = cur.first; int u = cur.second;
                if (d != dist[u]) continue;
                if (u == t) break;                        // dist[t] is final now
                for (int i = 0; i < (int)g[u].size(); ++i) {
                    const Edge &e = g[u][i];
                    if (e.cap <= 0) continue;
                    ll nd = d + e.cost + pot[u] - pot[e.to];
                    if (nd < dist[e.to]) {
                        dist[e.to] = nd; pv[e.to] = u; pe[e.to] = i;
                        pq.push(make_pair(nd, e.to));
                    }
                }
            }
            if (dist[t] >= INFLL / 2) break;          // t unreachable: cannot happen
            // Dijkstra stopped as soon as t was settled, so nodes that were not
            // settled only have an upper bound.  Clamping the update by dist[t]
            // keeps every reduced cost non-negative (standard truncated-potential
            // argument): if an edge v->u had reduced cost d[v]-d[t] < 0, u would
            // already have been relaxed below dist[t] and settled.
            ll D = dist[t];
            for (int v = 0; v < n; ++v) {
                ll d = (dist[v] < INFLL / 2) ? dist[v] : D;
                pot[v] += (d < D ? d : D);
            }
            ll add = want - flow;
            for (int v = t; v != s; v = pv[v])
                if (g[pv[v]][pe[v]].cap < add) add = g[pv[v]][pe[v]].cap;
            for (int v = t; v != s; v = pv[v]) {
                Edge &e = g[pv[v]][pe[v]];
                e.cap -= add;
                g[v][e.rev].cap += add;
            }
            flow += add;
            cost += add * pot[t];                     // pot[t] = real shortest distance
        }
        return cost;
    }
};

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<ll> r(N);
    ll total = 0;
    for (int i = 0; i < N; ++i) { scanf("%lld", &r[i]); total += r[i]; }
    ll p; int m, n; ll f, s;
    scanf("%lld %d %lld %d %lld", &p, &m, &f, &n, &s);

    const ll INF = (ll)4e18 / 8;
    int S = 0, T = 1;
    int baseA = 2, baseB = 2 + N;
    MinCostFlow mcf(2 + 2 * N);
    for (int i = 0; i < N; ++i) {
        int A = baseA + i, B = baseB + i;
        mcf.add(S, A, r[i], 0);          // r[i] napkins become dirty at the end of day i
        mcf.add(B, T, r[i], 0);          // day i must consume r[i] clean napkins
        mcf.add(S, B, INF, p);           // buy new, price p
        if (i + 1 < N) mcf.add(A, baseA + i + 1, INF, 0);   // keep dirty for later
        if (i + m < N) mcf.add(A, baseB + i + m, INF, f);   // fast wash, m days
        if (i + n < N) mcf.add(A, baseB + i + n, INF, s);   // slow wash, n days
    }
    printf("%lld\n", mcf.minCost(S, T, total));
    return 0;
}
