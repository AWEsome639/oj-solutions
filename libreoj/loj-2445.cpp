#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<vector<pair<int, long long> > > adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        long long c;
        cin >> a >> b >> c;
        adj[a].push_back(make_pair(b, c));
        adj[b].push_back(make_pair(a, c));
    }
    vector<int> par(n + 1, 0);
    vector<long long> pcost(n + 1, 0);
    vector<int> order;
    order.reserve(n);
    vector<char> vis(n + 1, 0);
    vector<int> stk;
    stk.push_back(1);
    vis[1] = 1;
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        order.push_back(u);
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i].first;
            if (vis[v]) continue;
            vis[v] = 1;
            par[v] = u;
            pcost[v] = adj[u][i].second;
            stk.push_back(v);
        }
    }
    vector<long long> sz(n + 1, 1);
    long long ans = 0;
    for (int i = (int)order.size() - 1; i >= 0; i--) {
        int u = order[i];
        if (par[u] != 0) {
            long long d = 2 * sz[u] - n;
            if (d < 0) d = -d;
            ans += d * pcost[u];
            sz[par[u]] += sz[u];
        }
    }
    cout << ans << "\n";
    return 0;
}
