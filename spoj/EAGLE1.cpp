#include <bits/stdc++.h>
using namespace std;

// Edge structure: destination node and number of dogs
struct Edge {
    int to;
    int dogs;
};

const int MAXN = 100005;

vector<Edge> adj[MAXN];
long long down[MAXN]; // max dogs in subtree rooted at u
long long up[MAXN];   // max dogs from parent side
int n;

// First DFS: compute down[u] = max dogs from u down to any leaf
void dfs_down(int u, int parent) {
    down[u] = 0;
    for (auto &e : adj[u]) {
        int v = e.to;
        if (v == parent) continue;
        dfs_down(v, u);
        down[u] = max(down[u], down[v] + e.dogs);
    }
}

// Second DFS: compute up[v] for each child v of u
void dfs_up(int u, int parent) {
    // Find top two max values among children
    long long mx1 = -1, mx2 = -1;
    int mx1_v = -1;
    for (auto &e : adj[u]) {
        int v = e.to;
        if (v == parent) continue;
        long long val = down[v] + e.dogs;
        if (val > mx1) {
            mx2 = mx1;
            mx1 = val;
            mx1_v = v;
        } else if (val > mx2) {
            mx2 = val;
        }
    }
    for (auto &e : adj[u]) {
        int v = e.to;
        if (v == parent) continue;
        long long use = mx1;
        if (v == mx1_v) use = mx2;
        if (use == -1) use = 0;
        up[v] = max(up[u], use) + e.dogs;
        dfs_up(v, u);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        cin >> n;
        for (int i = 1; i <= n; ++i) adj[i].clear();
        for (int i = 1; i < n; ++i) {
            int u, v, d;
            cin >> u >> v >> d;
            adj[u].push_back({v, d});
            adj[v].push_back({u, d});
        }
        // Root at 1
        dfs_down(1, 0);
        up[1] = 0;
        dfs_up(1, 0);
        for (int i = 1; i <= n; ++i) {
            long long ans = max(down[i], up[i]);
            cout << ans << (i == n ? '\n' : ' ');
        }
    }
    return 0;
}
