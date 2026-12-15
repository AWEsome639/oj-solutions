#include <bits/stdc++.h>
using namespace std;

// Kuhn's algorithm (Hungarian method) for maximum bipartite matching.
static vector<vector<int> > adj;   // adj[u] = right vertices adjacent to left vertex u
static vector<int> matchR;          // matchR[v] = left vertex matched with right v (0 = free)
static vector<int> seen;            // timestamp array to avoid re-visiting v in one augmentation
static int stamp = 0;

// Try to find an augmenting path starting from left vertex u.
bool dfs(int u) {
    for (size_t i = 0; i < adj[u].size(); ++i) {
        int v = adj[u][i];
        if (seen[v] == stamp) continue;
        seen[v] = stamp;
        if (matchR[v] == 0 || dfs(matchR[v])) {
            matchR[v] = u;
            return true;
        }
    }
    return false;
}

int main() {
    int n, m, e;
    if (scanf("%d %d %d", &n, &m, &e) != 3) return 0;

    adj.assign(n + 1, vector<int>());
    for (int i = 0; i < e; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u].push_back(v);
    }

    // Sort and deduplicate neighbours (the statement allows duplicate edges),
    // then shuffle so that an unlucky input order cannot slow the search down.
    mt19937 rng(712367u);
    for (int u = 1; u <= n; ++u) {
        sort(adj[u].begin(), adj[u].end());
        adj[u].erase(unique(adj[u].begin(), adj[u].end()), adj[u].end());
        shuffle(adj[u].begin(), adj[u].end(), rng);
    }

    matchR.assign(m + 1, 0);
    seen.assign(m + 1, 0);

    int ans = 0;
    for (int u = 1; u <= n; ++u) {
        ++stamp;
        if (dfs(u)) ++ans;
    }

    printf("%d\n", ans);
    return 0;
}
