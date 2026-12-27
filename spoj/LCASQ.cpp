#include <bits/stdc++.h>
using namespace std;

// ASCII comment: Constants
const int NMAX = 10000;
const int LOG = 15;

// ASCII comment: Data structures
vector<int> tree[NMAX];
int up[LOG][NMAX];
int depth[NMAX];

// ASCII comment: DFS to fill up[] and depth[]
void dfs(int v, int p) {
    up[0][v] = p;
    for (int k = 1; k < LOG; ++k) {
        if (up[k-1][v] != -1)
            up[k][v] = up[k-1][up[k-1][v]];
        else
            up[k][v] = -1;
    }
    for (int u : tree[v]) {
        if (u != p) {
            depth[u] = depth[v] + 1;
            dfs(u, v);
        }
    }
}

// ASCII comment: LCA function using binary lifting
int lca(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    // Bring u up to depth v
    for (int k = LOG-1; k >= 0; --k) {
        if (up[k][u] != -1 && depth[up[k][u]] >= depth[v])
            u = up[k][u];
    }
    if (u == v) return u;
    for (int k = LOG-1; k >= 0; --k) {
        if (up[k][u] != -1 && up[k][u] != up[k][v]) {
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
    // Build tree
    for (int i = 0; i < n; ++i) {
        int m;
        cin >> m;
        for (int j = 0; j < m; ++j) {
            int child;
            cin >> child;
            tree[i].push_back(child);
        }
    }
    // Initialize up[][] with -1
    for (int i = 0; i < n; ++i)
        for (int k = 0; k < LOG; ++k)
            up[k][i] = -1;
    depth[0] = 0;
    dfs(0, -1);

    int q;
    cin >> q;
    while (q--) {
        int u, v;
        cin >> u >> v;
        cout << lca(u, v) << '\n';
    }
    return 0;
}
