#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (ll)4e18;

int n, m, a, b;
vector<vector<pair<int,ll>>> adj, radj;

vector<ll> dijkstra(int s, const vector<vector<pair<int,ll>>>& g) {
    vector<ll> d(n + 1, INF);
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
    d[s] = 0;
    pq.push(make_pair(0, s));
    while (!pq.empty()) {
        pair<ll,int> cur = pq.top(); pq.pop();
        ll du = cur.first; int u = cur.second;
        if (du != d[u]) continue;
        for (size_t k = 0; k < g[u].size(); ++k) {
            int v = g[u][k].first; ll w = g[u][k].second;
            if (d[v] > du + w) {
                d[v] = du + w;
                pq.push(make_pair(d[v], v));
            }
        }
    }
    return d;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> a >> b;
    adj.assign(n + 1, {});
    radj.assign(n + 1, {});
    vector<int> U(m), V(m), L(m), C(m);
    for (int i = 0; i < m; ++i) {
        cin >> U[i] >> V[i] >> L[i] >> C[i];
        adj[U[i]].push_back(make_pair(V[i], L[i]));
        radj[V[i]].push_back(make_pair(U[i], L[i]));
    }
    vector<ll> da = dijkstra(a, adj);
    vector<ll> db = dijkstra(b, radj);

    vector<pair<ll,ll>> th;
    for (int i = 0; i < m; ++i) {
        if (da[U[i]] < INF/2 && db[V[i]] < INF/2) {
            ll t = da[U[i]] + L[i] + db[V[i]];
            th.push_back(make_pair(t, (ll)C[i]));
        }
    }
    sort(th.begin(), th.end());
    vector<ll> T(th.size()), pre(th.size() + 1, 0);
    for (size_t i = 0; i < th.size(); ++i) {
        T[i] = th[i].first;
        pre[i + 1] = pre[i] + th[i].second;
    }

    int q; cin >> q;
    while (q--) {
        ll D; cin >> D;
        int k = upper_bound(T.begin(), T.end(), D) - T.begin();
        cout << pre[k] << '\n';
    }
    return 0;
}
