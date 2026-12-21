#include <bits/stdc++.h>
using namespace std;

// Maximum number of vertices
const int MAXN = 155;

// Adjacency list for the bipartite graph
vector<int> adj[MAXN];

// Matching arrays
int match[MAXN], used[MAXN];

// For path reconstruction
int from[MAXN];

// DFS for finding augmenting path
bool dfs(int u, int vis_id) {
    for (int v : adj[u]) {
        if (used[v] == vis_id) continue;
        used[v] = vis_id;
        if (match[v] == 0 || dfs(match[v], vis_id)) {
            match[v] = u;
            from[u] = v;
            return true;
        }
    }
    return false;
}

int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    // Build bipartite graph: left part 1..n, right part 1..n
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
    }

    // Hungarian algorithm for maximum matching
    memset(match, 0, sizeof(match));
    memset(from, 0, sizeof(from));
    int res = 0;
    for (int u = 1; u <= n; ++u) {
        if (dfs(u, u)) ++res;
    }

    // Reconstruct the paths
    // For each node, record its predecessor in the matching
    vector<int> pre(n + 1, 0);
    for (int v = 1; v <= n; ++v) {
        if (match[v]) {
            pre[match[v]] = v;
        }
    }

    // For each node, record if it is matched as right node
    vector<bool> is_matched_right(n + 1, false);
    for (int v = 1; v <= n; ++v) {
        if (match[v]) is_matched_right[v] = true;
    }

    // For each node, record if it is matched as left node
    vector<bool> is_matched_left(n + 1, false);
    for (int v = 1; v <= n; ++v) {
        if (pre[v]) is_matched_left[v] = true;
    }

    // Start from nodes that are not matched as right node (i.e., unmatched left nodes)
    vector<bool> vis(n + 1, false);
    int path_cnt = 0;
    for (int u = 1; u <= n; ++u) {
        if (!is_matched_right[u]) {
            vector<int> path;
            int cur = u;
            while (cur) {
                path.push_back(cur);
                cur = pre[cur];
            }
            for (int x : path) vis[x] = true;
            for (size_t i = 0; i < path.size(); ++i) {
                if (i) cout << " ";
                cout << path[i];
            }
            cout << "\n";
            ++path_cnt;
        }
    }

    // There may be isolated cycles (length 1), i.e., nodes not visited yet
    for (int u = 1; u <= n; ++u) {
        if (!vis[u]) {
            cout << u << "\n";
            ++path_cnt;
        }
    }

    cout << path_cnt << "\n";
    return 0;
}
