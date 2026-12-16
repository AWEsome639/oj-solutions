#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Edge {
    int to, cap, rev;
    ll cost;
};

vector<vector<Edge>> g;

void addEdge(int u, int v, int cap, ll cost) {
    Edge a{v, cap, (int)g[v].size(), cost};
    Edge b{u, 0, (int)g[u].size(), -cost};
    g[u].push_back(a);
    g[v].push_back(b);
}

ll minCostFlow(int s, int t, int maxf) {
    int N = (int)g.size();
    const ll INF = (ll)4e18;
    vector<ll> pot(N, INF), dist(N);
    vector<int> pv(N), pe(N);
    // Initial graph is a DAG with only forward edges (u < v); compute
    // shortest-path potentials in topological order.
    pot[s] = 0;
    for (int u = s; u < N; u++) {
        if (pot[u] == INF) continue;
        for (int i = 0; i < (int)g[u].size(); i++) {
            const Edge &e = g[u][i];
            if (e.cap > 0 && pot[e.to] > pot[u] + e.cost)
                pot[e.to] = pot[u] + e.cost;
        }
    }
    for (int i = 0; i < N; i++) if (pot[i] == INF) pot[i] = 0;

    ll flow = 0, cost = 0;
    while (flow < maxf) {
        fill(dist.begin(), dist.end(), INF);
        fill(pv.begin(), pv.end(), -1);
        fill(pe.begin(), pe.end(), -1);
        priority_queue<pair<ll, int>, vector<pair<ll, int> >,
            greater<pair<ll, int> > > pq;
        dist[s] = 0;
        pq.push({0, s});
        while (!pq.empty()) {
            pair<ll, int> top = pq.top(); pq.pop();
            ll d = top.first;
            int u = top.second;
            if (d != dist[u]) continue;
            for (int i = 0; i < (int)g[u].size(); i++) {
                const Edge &e = g[u][i];
                if (e.cap <= 0) continue;
                ll nd = d + e.cost + pot[u] - pot[e.to];
                if (nd < dist[e.to]) {
                    dist[e.to] = nd;
                    pv[e.to] = u;
                    pe[e.to] = i;
                    pq.push({nd, e.to});
                }
            }
        }
        if (dist[t] == INF) break;
        for (int i = 0; i < N; i++) if (dist[i] < INF) pot[i] += dist[i];
        int add = maxf - flow;
        for (int v = t; v != s; v = pv[v])
            add = min(add, g[pv[v]][pe[v]].cap);
        flow += add;
        for (int v = t; v != s; v = pv[v]) {
            Edge &e = g[pv[v]][pe[v]];
            cost += (ll)add * e.cost;
            e.cap -= add;
            g[v][e.rev].cap += add;
        }
    }
    return cost;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<ll> xs(n), ys(n), xe(n), ye(n);
    vector<ll> coord;
    for (int i = 0; i < n; ++i) {
        cin >> xs[i] >> ys[i] >> xe[i] >> ye[i];
        if (xs[i] > xe[i]) {
            swap(xs[i], xe[i]);
            swap(ys[i], ye[i]);
        }
        coord.push_back(xs[i]);
        coord.push_back(xe[i]);
    }
    sort(coord.begin(), coord.end());
    coord.erase(unique(coord.begin(), coord.end()), coord.end());
    int V = (int)coord.size();
    // Doubled coordinate nodes: 0..2V-1.
    // point x_i = chain edge 2i -> 2i+1; gap (x_i,x_{i+1}) = edge 2i+1 -> 2i+2.
    int S = 0, T = 2 * V - 1;
    g.assign(2 * V, {});
    for (int t = 0; t < 2 * V - 1; ++t) addEdge(t, t + 1, k, 0);
    for (int i = 0; i < n; ++i) {
        int l = (int)(lower_bound(coord.begin(), coord.end(), xs[i]) - coord.begin());
        int r = (int)(lower_bound(coord.begin(), coord.end(), xe[i]) - coord.begin());
        ll dx = xe[i] - xs[i], dy = ye[i] - ys[i];
        long double val = (long double)dx * dx + (long double)dy * dy;
        ll w = (ll)sqrtl(val);
        while ((__int128)(w + 1) * (w + 1) <= (__int128)dx * dx + (__int128)dy * dy) ++w;
        while ((__int128)w * w > (__int128)dx * dx + (__int128)dy * dy) --w;
        if (l == r) {
            // vertical open segment: covers only point x_l
            addEdge(2 * l, 2 * l + 1, 1, -w);
        } else {
            // non-vertical open segment: covers (x_l, x_r) strictly
            addEdge(2 * l + 1, 2 * r, 1, -w);
        }
    }
    ll cost = minCostFlow(S, T, k);
    cout << -cost << '\n';
    return 0;
}
