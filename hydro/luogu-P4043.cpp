#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct MinCostFlow {
    struct Edge {
        int to;
        int cap;
        int cost;
        int rev;
    };

    int n;
    vector<vector<Edge> > g;

    MinCostFlow(int n) : n(n), g(n) {}

    void addEdge(int u, int v, int cap, int cost) {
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

    // Minimum cost to send the maximum possible flow from s to t.
    ll minCostMaxFlow(int s, int t, int &flow) {
        const ll INF = (ll)1e18;
        vector<ll> potential(n, 0), dist(n);
        vector<int> pv(n), pe(n);
        ll total = 0;
        flow = 0;

        while (true) {
            for (int i = 0; i < n; i++) {
                dist[i] = INF;
                pv[i] = -1;
                pe[i] = -1;
            }
            dist[s] = 0;
            priority_queue<pair<ll, int>, vector<pair<ll, int> >,
                           greater<pair<ll, int> > > pq;
            pq.push(make_pair(0LL, s));

            while (!pq.empty()) {
                pair<ll, int> cur = pq.top();
                pq.pop();
                ll d = cur.first;
                int u = cur.second;
                if (d > dist[u]) continue;
                for (int i = 0; i < (int)g[u].size(); i++) {
                    Edge &e = g[u][i];
                    if (e.cap <= 0) continue;
                    ll nd = d + (ll)e.cost + potential[u] - potential[e.to];
                    if (nd < dist[e.to]) {
                        dist[e.to] = nd;
                        pv[e.to] = u;
                        pe[e.to] = i;
                        pq.push(make_pair(nd, e.to));
                    }
                }
            }

            if (dist[t] == INF) break;

            for (int i = 0; i < n; i++) {
                if (dist[i] < INF) potential[i] += dist[i];
            }

            int add = INT_MAX;
            for (int v = t; v != s; v = pv[v]) {
                Edge &e = g[pv[v]][pe[v]];
                add = min(add, e.cap);
            }
            for (int v = t; v != s; v = pv[v]) {
                Edge &e = g[pv[v]][pe[v]];
                e.cap -= add;
                g[v][e.rev].cap += add;
            }

            flow += add;
            total += (ll)add * (potential[t] - potential[s]);
        }

        return total;
    }
};

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    const int BIG = 1000000000;
    int S = 0;
    int T = n + 1;
    int SS = n + 2;
    int TT = n + 3;
    int tot = n + 4;

    MinCostFlow mcf(tot);

    vector<int> balance(n + 1, 0);
    ll base = 0;

    for (int i = 1; i <= n; i++) {
        int k;
        scanf("%d", &k);
        for (int j = 0; j < k; j++) {
            int b, t;
            scanf("%d %d", &b, &t);
            // Every story edge must be watched at least once.
            // Lower bound 1, upper bound infinity.
            mcf.addEdge(i, b, BIG, t);
            balance[i] -= 1;
            balance[b] += 1;
            base += t;
        }
    }

    // Start a new playthrough, and allow it to stop at any story point.
    mcf.addEdge(S, 1, BIG, 0);
    for (int i = 1; i <= n; i++) {
        mcf.addEdge(i, T, BIG, 0);
    }
    mcf.addEdge(T, S, BIG, 0);

    for (int i = 1; i <= n; i++) {
        if (balance[i] > 0) {
            mcf.addEdge(SS, i, balance[i], 0);
        } else if (balance[i] < 0) {
            mcf.addEdge(i, TT, -balance[i], 0);
        }
    }

    int flow = 0;
    ll extra = mcf.minCostMaxFlow(SS, TT, flow);

    printf("%lld\n", base + extra);
    return 0;
}
