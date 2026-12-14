#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<int> adj[1005];
int color[1005], matchTo[1005];
bool vis[1005];

bool dfs(int u) {
    for (size_t i = 0; i < adj[u].size(); ++i) {
        int v = adj[u][i];
        if (vis[v]) continue;
        vis[v] = true;
        if (matchTo[v] == -1 || dfs(matchTo[v])) {
            matchTo[v] = u;
            return true;
        }
    }
    return false;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        if (u == v) continue;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    /* 2-color the bipartite graph */
    for (int i = 0; i < n; ++i) color[i] = -1;
    for (int i = 0; i < n; ++i) {
        if (color[i] != -1) continue;
        color[i] = 0;
        queue<int> q;
        q.push(i);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (size_t k = 0; k < adj[u].size(); ++k) {
                int v = adj[u][k];
                if (color[v] == -1) { color[v] = color[u] ^ 1; q.push(v); }
            }
        }
    }

    for (int i = 0; i < n; ++i) matchTo[i] = -1;
    int matching = 0;
    for (int u = 0; u < n; ++u) {
        if (color[u] != 0) continue;
        memset(vis, 0, sizeof(vis));
        if (dfs(u)) ++matching;
    }

    /* maximum independent set = n - maximum matching */
    printf("%d\n", n - matching);
    return 0;
}
