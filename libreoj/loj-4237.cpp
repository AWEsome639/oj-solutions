#include <bits/stdc++.h>
using namespace std;

int par[100005], sz[100005];
unordered_set<int> adj[100005];

int find(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i) { par[i] = i; sz[i] = 1; }
    for (int i = 0; i < m; ++i) {
        int u, v; cin >> u >> v;
        adj[u].insert(v);
        adj[v].insert(u);
    }
    while (q--) {
        int a, b; cin >> a >> b;
        int ra = find(a), rb = find(b);
        if (adj[ra].count(rb)) { cout << "REFUSE\n"; continue; }
        cout << "APPROVE\n";
        if (sz[ra] < sz[rb]) swap(ra, rb);
        par[rb] = ra;
        sz[ra] += sz[rb];
        for (int x : adj[rb]) {
            adj[x].erase(rb);
            adj[x].insert(ra);
            adj[ra].insert(x);
        }
        adj[rb].clear();
    }
    return 0;
}
// Time: O((n+m+q) alpha(n) expected), Memory: O(n+m)
