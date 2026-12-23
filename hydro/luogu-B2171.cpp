#include <bits/stdc++.h>
using namespace std;

// Maximum number of nodes
const int MAXN = 500005;

// Adjacency list for the tree
vector<int> adj[MAXN];

// Array to store the size of each subtree
int subtree_size[MAXN];

// DFS to compute subtree sizes
void dfs(int u, int parent) {
    subtree_size[u] = 1; // Count the node itself
    for (int v : adj[u]) {
        if (v != parent) {
            dfs(v, u);
            subtree_size[u] += subtree_size[v];
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // Read edges and build the tree
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Start DFS from root node 1
    dfs(1, 0);

    // Output the subtree sizes
    for (int i = 1; i <= n; ++i) {
        cout << subtree_size[i];
        if (i != n) cout << ' ';
    }
    cout << '\n';

    return 0;
}
