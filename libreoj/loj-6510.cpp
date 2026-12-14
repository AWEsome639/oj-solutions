#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll INF = (ll)4e18;

struct Edge { int u, v; ll w; };

ll edmonds(int n, int root, const vector<Edge> &e) {
    if (n == 1) return 0;
    vector<ll> in(n, INF);
    vector<int> pre(n, -1);
    for (const auto &ed : e) {
        if (ed.u != ed.v && ed.w < in[ed.v]) {
            in[ed.v] = ed.w;
            pre[ed.v] = ed.u;
        }
    }
    for (int i = 0; i < n; ++i) {
        if (i != root && in[i] == INF) return -1;
    }
    in[root] = 0;
    ll ans = 0;
    vector<int> id(n, -1), vis(n, -1);
    int cnt = 0;
    for (int i = 0; i < n; ++i) {
        ans += in[i];
        int v = i;
        while (vis[v] != i && id[v] == -1 && v != root) {
            vis[v] = i;
            v = pre[v];
        }
        if (id[v] == -1 && v != root && vis[v] == i) {
            for (int u = pre[v]; u != v; u = pre[u]) id[u] = cnt;
            id[v] = cnt;
            ++cnt;
        }
    }
    if (cnt == 0) return ans;
    for (int i = 0; i < n; ++i) if (id[i] == -1) id[i] = cnt++;
    vector<Edge> ne;
    for (const auto &ed : e) {
        int u = id[ed.u], v = id[ed.v];
        if (u == v) continue;
        ne.push_back({u, v, ed.w - in[ed.v]});
    }
    ll sub = edmonds(cnt, id[root], ne);
    if (sub == -1) return -1;
    return ans + sub;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<Edge> e;
    ll total = 0;
    for (int i = 0; i < m; ++i) {
        int u, v; ll w;
        cin >> u >> v >> w;
        e.push_back({u - 1, v - 1, w});
        total += w;
    }
    ll M = total + 1;
    int root = n;
    for (int i = 0; i < n; ++i) e.push_back({root, i, M});
    ll ans = edmonds(n + 1, root, e);
    if (ans == -1 || ans >= 2 * M) {
        cout << -1 << '\n';
    } else {
        cout << ans - M << '\n';
    }
    return 0;
}
// Time: O(VE), Memory: O(V+E)
