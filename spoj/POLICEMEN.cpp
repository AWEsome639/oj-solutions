#include <bits/stdc++.h>
using namespace std;

// Maximum number of nodes
const int N = 10005;
// Maximum power for binary lifting (ceil(log2(N)))
const int LOG = 15;

// Adjacency list
vector<int> adj[N];

// up[k][v]: the 2^k-th ancestor of node v
int up[LOG][N];
// dep[v]: depth of node v (distance from root 1)
int dep[N];

// Preprocessing DFS to fill up[] and dep[]
void dfs(int v, int p) {
    up[0][v] = p;
    for (int k = 1; k < LOG; ++k) {
        up[k][v] = up[k-1][up[k-1][v]];
    }
    for (int u : adj[v]) {
        if (u != p) {
            dep[u] = dep[v] + 1;
            dfs(u, v);
        }
    }
}

// LCA function using binary lifting
int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    // Lift u up so dep[u] == dep[v]
    for (int k = LOG-1; k >= 0; --k) {
        if (dep[u] - (1<<k) >= dep[v]) {
            u = up[k][u];
        }
    }
    if (u == v) return u;
    for (int k = LOG-1; k >= 0; --k) {
        if (up[k][u] != up[k][v]) {
            u = up[k][u];
            v = up[k][v];
        }
    }
    return up[0][u];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    // Read edges
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Preprocess from root 1
    dep[1] = 0;
    dfs(1, 1);

    int q;
    cin >> q;
    while (q--) {
        int a, b;
        cin >> a >> b;
        int L = lca(a, b);
        if (dep[b] <= dep[a]) {
            cout << "YES " << L << '\n';
        } else {
            cout << "NO\n";
        }
    }
    return 0;
}
