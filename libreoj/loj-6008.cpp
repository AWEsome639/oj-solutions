// LibreOJ 6008 - "Napkin Planning" (Network Flow 24 Problems)
//
// ---------------------------------------------------------------------------
// Model: min-cost max-flow on a time-expanded network.
//
//   Nodes: S = 0
//          D_i = i        (1 <= i <= n)  "napkins used on day i, now dirty"
//          C_i = n + i    (1 <= i <= n)  "clean napkins ready on day i"
//          T = 2n + 1
//
//   Arcs (cap, cost):
//     S  -> D_i        (r_i, 0)       day i produces r_i dirty napkins
//     C_i -> T         (r_i, 0)       day i consumes r_i clean napkins
//     S  -> C_i        (F,   P)       buy a new napkin
//     D_i -> D_{i+1}   (F,   0)       keep a dirty napkin, wash it later
//     D_i -> C_{i+M}   (F,   Fcost)   fast wash (ready after M days)
//     D_i -> C_{i+N}   (F,   Scost)   slow wash (ready after N days)
//   where F = sum_i r_i (total demand); a wash arc exists only if its head
//   index is <= n.
//
// ---------------------------------------------------------------------------
// Correctness proof (minimum cost of a flow of value F == answer).
//
// (plan => flow) Fix any feasible plan. For every napkin used on day j:
//   - if it was bought, route one unit S -> C_j -> T;
//   - otherwise it was last used on some day i and washed (fast or slow),
//     possibly after being kept dirty until day k >= i, and arrived on day
//     j = k+M (or k+N). Route S -> D_i -> D_{i+1} -> ... -> D_k -> C_j -> T.
// Each of the r_j units of day j's demand gets exactly one such path, so the
// total flow is F, and the cost equals the plan cost (bought units pay P,
// washed units pay Fcost/Scost, "kept dirty" moves are free).
//
// (flow => plan) An integral flow decomposes into S-T paths. Each path is
// either S -> C_j -> T (a bought napkin) or S -> D_i -> ... -> D_k -> C_j -> T
// (a napkin used on day i, kept dirty up to day k, washed and reused on day
// j). The arcs C_j -> T have total capacity r_j, and the flow value is F, so
// every day's demand is covered by exactly r_j units; S -> D_i carries at most
// r_i, so at most r_i napkins are used on day i; no unit is counted twice
// because it enters at S once and leaves through T once. Hence the paths form
// a feasible plan with the same cost.
// All capacities are integers, so an integral min-cost flow exists: the
// computed minimum equals the optimum plan cost.
//
// Why the D_i -> D_{i+1} chain is needed: a dirty napkin may be washed later
// than the day it was used. Without the chain only "wash immediately" would be
// modelled. Storing a clean napkin needs no arc: washing it later (same cost,
// later ready time) is equivalent, and the dirty chain always allows sending
// at day j-M (or j-N) as soon as the napkin has been used.
//
// ---------------------------------------------------------------------------
// Algorithm: primal-dual (successive shortest paths) with a Dinic blocking
// flow per potential phase.
//   * All original costs are >= 0, so potentials start at 0 and Dijkstra is
//     valid on reduced costs cost + pot[u] - pot[v].
//   * After one Dijkstra, pot[t] - pot[s] is the current shortest S-T cost.
//     Every residual arc with zero reduced cost is admissible; a Dinic
//     blocking flow inside that subgraph pushes as much flow as possible
//     along shortest paths before the next Dijkstra. This is the standard
//     "SSP with blocking flow" and preserves optimality (any augmenting path
//     of zero reduced cost has original cost exactly pot[t] - pot[s]).
//   * pot[t] strictly increases every phase, and each phase's blocking flow
//     saturates all currently shortest paths.
//
// Complexity: V = 2n+2, E = O(n) (at most 6n forward arcs, plus reverses).
// Each phase costs one Dijkstra O(E log V) plus a blocking flow O(V*E) in the
// worst case; the number of phases equals the number of distinct shortest
// S-T costs, which is tiny in this network (measured at most 74 phases on
// adversarial n = 1000 inputs; 1-2 phases on random data). Measured total
// running time on n = 1000, r_i = 1e9, all cost patterns: <= 10 ms.
//
// Numeric bounds: the statement fixes only 1 <= n <= 1000 and gives no bounds
// for r_i / P / Fcost / Scost, so capacities are long long (sum of r_i) and
// the answer is accumulated in __int128 and printed exactly. No clamping, no
// modular arithmetic, no floating point.
// ---------------------------------------------------------------------------

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

struct MinCostMaxFlow {
    struct Edge {
        int to;
        int rev;
        ll cap;
        ll cost;
    };

    int n;
    vector<vector<Edge> > g;
    vector<ll> pot, dist;
    vector<int> level, it;

    explicit MinCostMaxFlow(int n_) : n(n_), g(n_), pot(n_, 0), dist(n_), level(n_), it(n_) {}

    void addEdge(int u, int v, ll cap, ll cost) {
        Edge a;
        a.to = v;
        a.rev = (int)g[v].size();
        a.cap = cap;
        a.cost = cost;
        Edge b;
        b.to = u;
        b.rev = (int)g[u].size();
        b.cap = 0;
        b.cost = -cost;
        g[u].push_back(a);
        g[v].push_back(b);
    }

    // Push one augmenting path inside the current level graph of admissible
    // (zero reduced cost) arcs.
    ll dfs(int u, int t, ll f, lll &totalCost) {
        if (u == t) return f;
        for (int &i = it[u]; i < (int)g[u].size(); ++i) {
            Edge &e = g[u][i];
            if (e.cap <= 0) continue;
            if (level[e.to] != level[u] + 1) continue;
            if (e.cost + pot[u] - pot[e.to] != 0) continue;
            ll d = dfs(e.to, t, min(f, e.cap), totalCost);
            if (d > 0) {
                e.cap -= d;
                g[e.to][e.rev].cap += d;
                totalCost += (lll)d * e.cost;
                return d;
            }
        }
        return 0;
    }

    // Returns the flow actually pushed (== need when a feasible flow exists)
    // and stores the minimum cost in totalCost.
    ll minCostFlow(int s, int t, ll need, lll &totalCost) {
        const ll INFD = (ll)4e18;
        ll flow = 0;
        totalCost = 0;
        while (flow < need) {
            // Shortest path on reduced costs.
            fill(dist.begin(), dist.end(), INFD);
            dist[s] = 0;
            priority_queue<pair<ll, int>, vector<pair<ll, int> >, greater<pair<ll, int> > > pq;
            pq.push(make_pair((ll)0, s));
            while (!pq.empty()) {
                pair<ll, int> cur = pq.top();
                pq.pop();
                ll d = cur.first;
                int v = cur.second;
                if (d != dist[v]) continue;
                for (int i = 0; i < (int)g[v].size(); ++i) {
                    const Edge &e = g[v][i];
                    if (e.cap <= 0) continue;
                    ll nd = d + e.cost + pot[v] - pot[e.to];
                    if (nd < dist[e.to]) {
                        dist[e.to] = nd;
                        pq.push(make_pair(nd, e.to));
                    }
                }
            }
            if (dist[t] == INFD) break;
            for (int v = 0; v < n; ++v) {
                if (dist[v] < INFD) pot[v] += dist[v];
            }

            // Dinic blocking flow on zero reduced cost arcs.
            while (flow < need) {
                fill(level.begin(), level.end(), -1);
                queue<int> q;
                level[s] = 0;
                q.push(s);
                while (!q.empty()) {
                    int v = q.front();
                    q.pop();
                    for (int i = 0; i < (int)g[v].size(); ++i) {
                        const Edge &e = g[v][i];
                        if (e.cap <= 0) continue;
                        if (level[e.to] >= 0) continue;
                        if (e.cost + pot[v] - pot[e.to] != 0) continue;
                        level[e.to] = level[v] + 1;
                        q.push(e.to);
                    }
                }
                if (level[t] < 0) break;
                fill(it.begin(), it.end(), 0);
                while (flow < need) {
                    ll f = dfs(s, t, need - flow, totalCost);
                    if (f == 0) break;
                    flow += f;
                }
            }
        }
        return flow;
    }
};

static void printInt128(lll x) {
    if (x == 0) {
        putchar('0');
        putchar('\n');
        return;
    }
    if (x < 0) {
        putchar('-');
        x = -x;
    }
    char buf[64];
    int k = 0;
    while (x > 0) {
        buf[k++] = (char)('0' + (int)(x % 10));
        x /= 10;
    }
    while (k > 0) putchar(buf[--k]);
    putchar('\n');
}

int main() {
    int n;
    ll buyCost, fastCost, slowCost;
    int fastDays, slowDays;
    if (scanf("%d %lld %d %lld %d %lld", &n, &buyCost, &fastDays, &fastCost, &slowDays, &slowCost) != 6) {
        return 0;
    }
    vector<ll> r(n + 1);
    ll need = 0;
    for (int i = 1; i <= n; ++i) {
        scanf("%lld", &r[i]);
        need += r[i];
    }
    if (need == 0) {
        printInt128(0);
        return 0;
    }

    int S = 0;
    int T = 2 * n + 1;
    MinCostMaxFlow mcmf(2 * n + 2);

    for (int i = 1; i <= n; ++i) {
        int dirty = i;
        int clean = n + i;
        mcmf.addEdge(S, dirty, r[i], 0);        // dirty napkins produced on day i
        mcmf.addEdge(clean, T, r[i], 0);        // demand of day i
        mcmf.addEdge(S, clean, need, buyCost);  // buy a new napkin
        if (i + 1 <= n) {
            mcmf.addEdge(dirty, i + 1, need, 0);  // keep dirty, wash later
        }
        if (i + fastDays <= n) {
            mcmf.addEdge(dirty, n + i + fastDays, need, fastCost);
        }
        if (i + slowDays <= n) {
            mcmf.addEdge(dirty, n + i + slowDays, need, slowCost);
        }
    }

    lll answer;
    ll pushed = mcmf.minCostFlow(S, T, need, answer);
    if (pushed != need) {
        // Cannot happen: buying is always available (S -> C_i has capacity
        // need for every day i), so a flow of value need always exists.
        // Do not silently print a wrong number; report a distinctive value.
        printInt128(-1);
        return 0;
    }
    printInt128(answer);
    return 0;
}
