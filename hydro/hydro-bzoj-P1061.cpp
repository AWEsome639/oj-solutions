#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
static void print128(i128 x) {
    if (x == 0) { cout << "0"; return; }
    if (x < 0) { cout << "-"; x = -x; }
    string s;
    while (x > 0) { s.push_back(char('0' + (int)(x % 10))); x /= 10; }
    reverse(s.begin(), s.end());
    cout << s;
}
struct MCMF {
    struct Edge { int to, rev; ll cap, cost; };
    int n;
    vector<vector<Edge>> g;
    MCMF(int n) : n(n), g(n) {}
    void addEdge(int u, int v, ll cap, ll cost) {
        Edge a{v, (int)g[v].size(), cap, cost};
        Edge b{u, (int)g[u].size(), 0, -cost};
        g[u].push_back(a);
        g[v].push_back(b);
    }
    pair<ll,i128> minCostFlow(int s, int t, ll maxf) {
        const ll INF = (ll)4e18;
        ll flow = 0; i128 cost = 0;
        vector<ll> dist(n);
        vector<int> pv(n), pe(n);
        vector<char> inq(n);
        while (flow < maxf) {
            fill(dist.begin(), dist.end(), INF);
            fill(inq.begin(), inq.end(), 0);
            queue<int> q;
            dist[s] = 0; q.push(s); inq[s] = 1;
            while (!q.empty()) {
                int u = q.front(); q.pop(); inq[u] = 0;
                for (int i = 0; i < (int)g[u].size(); i++) {
                    Edge &e = g[u][i];
                    if (e.cap > 0 && dist[u] + e.cost < dist[e.to]) {
                        dist[e.to] = dist[u] + e.cost;
                        pv[e.to] = u; pe[e.to] = i;
                        if (!inq[e.to]) { inq[e.to] = 1; q.push(e.to); }
                    }
                }
            }
            if (dist[t] >= INF) break;
            ll add = maxf - flow;
            for (int v = t; v != s; v = pv[v]) add = min(add, g[pv[v]][pe[v]].cap);
            for (int v = t; v != s; v = pv[v]) {
                Edge &e = g[pv[v]][pe[v]];
                e.cap -= add;
                g[v][e.rev].cap += add;
            }
            flow += add;
            cost += (i128)dist[t] * add;
        }
        return {flow, cost};
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    map<pair<int,int>, ll> bestEdge;
    for (int i = 0; i < m; i++) {
        int s, t; ll c;
        cin >> s >> t >> c;
        pair<int,int> key = {s - 1, t};
        auto it = bestEdge.find(key);
        if (it == bestEdge.end() || c < it->second) bestEdge[key] = c;
    }
    int S = n + 1, T = n + 2;
    MCMF mf(n + 3);
    const ll INF = (1LL << 60);
    vector<ll> b(n + 1);
    b[0] = a[1];
    for (int k = 1; k < n; k++) b[k] = a[k + 1] - a[k];
    b[n] = -a[n];
    ll need = 0;
    for (int k = 0; k <= n; k++) {
        if (b[k] > 0) { mf.addEdge(S, k, b[k], 0); need += b[k]; }
        else if (b[k] < 0) mf.addEdge(k, T, -b[k], 0);
    }
    for (int i = 1; i <= n; i++) mf.addEdge(i, i - 1, INF, 0);
    for (auto &kv : bestEdge) mf.addEdge(kv.first.first, kv.first.second, INF, kv.second);
    auto res = mf.minCostFlow(S, T, need);
    print128(res.second);
    cout << "\n";
    return 0;
}
