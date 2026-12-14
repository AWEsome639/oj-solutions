#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct MCMF {
    struct Edge { int to, cap; ll cost; int rev; };
    int n;
    vector<vector<Edge>> g;
    vector<ll> pot, dist;
    vector<int> prevE, prevV;
    MCMF(int n) : n(n), g(n), pot(n, 0), dist(n), prevE(n), prevV(n) {}
    void addEdge(int u, int v, int cap, ll cost) {
        Edge a{v, cap, cost, (int)g[v].size()};
        Edge b{u, 0, -cost, (int)g[u].size()};
        g[u].push_back(a);
        g[v].push_back(b);
    }
    bool dijkstra(int s, int t) {
        priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
        fill(dist.begin(), dist.end(), LLONG_MAX);
        dist[s] = 0;
        pq.push({0, s});
        while (!pq.empty()) {
            pair<ll,int> top = pq.top(); pq.pop();
            ll d = top.first; int u = top.second;
            if (d != dist[u]) continue;
            for (int i = 0; i < (int)g[u].size(); i++) {
                Edge &e = g[u][i];
                if (e.cap > 0 && dist[e.to] > d + e.cost + pot[u] - pot[e.to]) {
                    dist[e.to] = d + e.cost + pot[u] - pot[e.to];
                    prevV[e.to] = u; prevE[e.to] = i;
                    pq.push({dist[e.to], e.to});
                }
            }
        }
        return dist[t] != LLONG_MAX;
    }
    pair<int,ll> flow(int s, int t) {
        int fl = 0; ll co = 0;
        while (dijkstra(s, t)) {
            for (int i = 0; i < n; i++) if (dist[i] != LLONG_MAX) pot[i] += dist[i];
            int aug = INT_MAX;
            for (int v = t; v != s; v = prevV[v]) {
                Edge &e = g[prevV[v]][prevE[v]];
                aug = min(aug, e.cap);
            }
            for (int v = t; v != s; v = prevV[v]) {
                Edge &e = g[prevV[v]][prevE[v]];
                e.cap -= aug;
                g[v][e.rev].cap += aug;
            }
            fl += aug;
            co += aug * pot[t];
        }
        return {fl, co};
    }
};

int main() {
    int n, m; ll r, t; int k;
    cin >> n >> m >> r >> t >> k;
    int cap = (int)min((ll)m, t / r);
    int S = 0, T = n + m + 1;
    MCMF mf(T + 1);
    for (int i = 1; i <= n; i++) {
        for (int s = 1; s <= cap; s++) {
            mf.addEdge(S, i, 1, s * r);
        }
    }
    vector<pair<int,int>> pairs;
    for (int i = 0; i < k; i++) {
        int a, b; cin >> a >> b;
        mf.addEdge(a, n + b, 1, 0);
        pairs.push_back({a, b});
    }
    for (int b = 1; b <= m; b++) mf.addEdge(n + b, T, 1, 0);
    pair<int,ll> res = mf.flow(S, T);
    int z = res.first; ll penalty = res.second;

    vector<vector<int>> solved(n + 1);
    for (int pi = 0; pi < (int)pairs.size(); pi++) {
        int a = pairs[pi].first, b = pairs[pi].second;
        // find forward edge flow: reverse cap > 0
        for (auto &e : mf.g[a]) {
            if (e.to == n + b && e.cap == 0) {
                solved[a].push_back(b);
                break;
            }
        }
    }
    cout << z << " " << penalty << "\n";
    for (int i = 1; i <= n; i++) {
        for (int s = 0; s < (int)solved[i].size(); s++) {
            cout << i << " " << solved[i][s] << " " << s * r << "\n";
        }
    }
    return 0;
}
// Time: O(F * E log V), Memory: O(E + V)
