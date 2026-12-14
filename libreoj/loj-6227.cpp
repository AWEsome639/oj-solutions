#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Edge {
    int to, cap;
    ll cost;
    int rev;
};

vector<vector<Edge>> g;
vector<ll> pot, dist;
vector<int> prevV, prevE;

void addEdge(int u, int v, int cap, ll cost) {
    g[u].push_back({v, cap, cost, (int)g[v].size()});
    g[v].push_back({u, 0, -cost, (int)g[u].size() - 1});
}

ll minCostFlow(int s, int t, int maxf) {
    ll flow = 0, cost = 0;
    pot.assign(g.size(), 0);
    while (flow < maxf) {
        dist.assign(g.size(), LLONG_MAX);
        prevV.assign(g.size(), -1);
        prevE.assign(g.size(), -1);
        priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
        dist[s] = 0;
        pq.push({0, s});
        while (!pq.empty()) {
            pair<ll,int> top = pq.top(); pq.pop();
            ll d = top.first; int u = top.second;
            if (dist[u] != d) continue;
            for (int i = 0; i < (int)g[u].size(); ++i) {
                Edge &e = g[u][i];
                if (e.cap > 0 && dist[e.to] > d + e.cost + pot[u] - pot[e.to]) {
                    dist[e.to] = d + e.cost + pot[u] - pot[e.to];
                    prevV[e.to] = u;
                    prevE[e.to] = i;
                    pq.push({dist[e.to], e.to});
                }
            }
        }
        if (dist[t] == LLONG_MAX) break;
        for (int i = 0; i < (int)g.size(); ++i)
            if (dist[i] < LLONG_MAX) pot[i] += dist[i];
        int add = maxf - flow;
        for (int v = t; v != s; v = prevV[v]) {
            add = min(add, g[prevV[v]][prevE[v]].cap);
        }
        flow += add;
        for (int v = t; v != s; v = prevV[v]) {
            Edge &e = g[prevV[v]][prevE[v]];
            e.cap -= add;
            g[v][e.rev].cap += add;
            cost += (ll)add * e.cost;
        }
    }
    return cost;
}

ll isqrt(ll x) {
    ll r = (ll)sqrtl((long double)x);
    while ((r + 1) * (r + 1) <= x) ++r;
    while (r * r > x) --r;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<ll> xs(n), ys(n), xe(n), ye(n);
    vector<ll> coord;
    for (int i = 0; i < n; ++i) {
        cin >> xs[i] >> ys[i] >> xe[i] >> ye[i];
        if (xs[i] > xe[i]) swap(xs[i], xe[i]);
        coord.push_back(xs[i]);
        coord.push_back(xe[i]);
    }
    sort(coord.begin(), coord.end());
    coord.erase(unique(coord.begin(), coord.end()), coord.end());
    int V = coord.size();
    int S = V, T = V + 1;
    g.assign(V + 2, {});
    for (int i = 0; i + 1 < V; ++i) addEdge(i, i + 1, k, 0);
    addEdge(S, 0, k, 0);
    addEdge(V - 1, T, k, 0);
    for (int i = 0; i < n; ++i) {
        int l = lower_bound(coord.begin(), coord.end(), xs[i]) - coord.begin();
        int r = lower_bound(coord.begin(), coord.end(), xe[i]) - coord.begin();
        ll dx = xe[i] - xs[i], dy = ye[i] - ys[i];
        ll w = isqrt(dx * dx + dy * dy);
        addEdge(l, r, 1, -w);
    }
    ll cost = minCostFlow(S, T, k);
    cout << -cost << '\n';
    return 0;
}
// Time: O(k * E log V), Memory: O(V+E)
