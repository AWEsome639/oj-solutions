#include <bits/stdc++.h>
using namespace std;

/*
 * bzoj 3876 [Ahoi2014] supporting-storyline quest (bzoj title kept in the report)
 *
 * Story: JYY starts at story point 1.  Every "playthrough" is a directed path
 * starting at 1, and he may quit (and restart at 1) at any moment, at no cost.
 * Every branch edge (u -> v, cost t) must be watched at least once.
 * The graph is a DAG ("from any point you can never return to it").
 * Minimise the total watching time.
 *
 * Model: min-cost feasible flow with lower bounds.
 *   node 0        = S   (one unit of flow = one fresh playthrough)
 *   nodes 1..n    = story points
 *   node n+1      = T   (a playthrough may stop at any point)
 *   SS = n+2, TT = n+3
 *
 *   S -> 1                 cap INF, cost 0
 *   v -> T   (all v)       cap INF, cost 0     (quit here)
 *   u -> v   (branch)      lower 1, upper INF, cost t
 *   T -> S                 cap INF, cost 0     (close the circulation)
 *
 * Eliminate the unit lower bounds: capacity becomes INF, d[u] -= 1, d[v] += 1,
 * and the mandatory part sum(t) is folded into the answer.  Then build the
 * SS/TT edges from d[] and run successive-shortest-path min-cost max-flow.
 * Answer = sum(t) + cost of the SS -> TT flow.
 *
 * Only integral capacities are used, so the resulting flow is integral and
 * decomposes into paths = playthroughs.
 */

static const int INF = 1000000000;

struct Edge {
    int to, cap, cost, rev;
};

static vector<Edge> G[1005];
static int dist_[1005], preV[1005], preE[1005];
static bool inq_[1005];

static void addEdge(int from, int to, int cap, int cost) {
    Edge a; a.to = to; a.cap = cap; a.cost = cost; a.rev = (int)G[to].size();
    Edge b; b.to = from; b.cap = 0; b.cost = -cost; b.rev = (int)G[from].size();
    G[from].push_back(a);
    G[to].push_back(b);
}

/* successive shortest paths with SPFA (residual arcs may be negative) */
static long long minCostFlow(int s, int t, int nodes, int &flowOut) {
    long long cost = 0;
    int flow = 0;
    while (true) {
        for (int i = 0; i < nodes; i++) { dist_[i] = INF; inq_[i] = false; }
        dist_[s] = 0;
        queue<int> q;
        q.push(s); inq_[s] = true;
        while (!q.empty()) {
            int v = q.front(); q.pop();
            inq_[v] = false;
            for (int i = 0; i < (int)G[v].size(); i++) {
                const Edge &e = G[v][i];
                if (e.cap > 0 && dist_[v] + e.cost < dist_[e.to]) {
                    dist_[e.to] = dist_[v] + e.cost;
                    preV[e.to] = v;
                    preE[e.to] = i;
                    if (!inq_[e.to]) { inq_[e.to] = true; q.push(e.to); }
                }
            }
        }
        if (dist_[t] >= INF) break;
        int pushed = INF;
        for (int v = t; v != s; v = preV[v]) {
            int c = G[preV[v]][preE[v]].cap;
            if (c < pushed) pushed = c;
        }
        for (int v = t; v != s; v = preV[v]) {
            Edge &e = G[preV[v]][preE[v]];
            e.cap -= pushed;
            G[v][e.rev].cap += pushed;
        }
        cost += (long long)pushed * dist_[t];
        flow += pushed;
    }
    flowOut = flow;
    return cost;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    int S = 0, T = n + 1, SS = n + 2, TT = n + 3;
    int nodes = n + 4;

    vector<int> deg(n + 4, 0);

    addEdge(S, 1, INF, 0);                 /* start a playthrough */
    for (int v = 1; v <= n; v++) addEdge(v, T, INF, 0);  /* quit here */
    addEdge(T, S, INF, 0);                 /* close into a circulation */

    long long base = 0;
    for (int i = 1; i <= n; i++) {
        int k;
        if (scanf("%d", &k) != 1) return 0;
        for (int j = 0; j < k; j++) {
            int b, t;
            if (scanf("%d %d", &b, &t) != 2) return 0;
            /* lower bound 1 with the remaining part unbounded */
            addEdge(i, b, INF, t);
            deg[i] -= 1;
            deg[b] += 1;
            base += t;
        }
    }

    int need = 0;
    for (int v = 0; v < nodes; v++) {
        if (deg[v] > 0) { addEdge(SS, v, deg[v], 0); need += deg[v]; }
        else if (deg[v] < 0) addEdge(v, TT, -deg[v], 0);
    }

    int flow = 0;
    long long extra = minCostFlow(SS, TT, nodes, flow);
    /* the instance is always feasible; if it were not, flow < need */
    (void)flow;
    (void)need;

    printf("%lld\n", base + extra);
    return 0;
}
