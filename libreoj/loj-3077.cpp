#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<int>> g;
vector<char> alive;
vector<char> vis;
vector<char> seenLen;
bool found = false;

void dfs(int s, int u, int depth) {
    if (found) return;
    vis[u] = 1;
    for (int v : g[u]) {
        if (v < s) continue;
        if (v == s) {
            if (depth >= 2) {
                int len = depth + 1;
                if (seenLen[len]) { found = true; return; }
                seenLen[len] = 1;
            }
        } else if (!vis[v]) {
            dfs(s, v, depth + 1);
            if (found) return;
        }
    }
    vis[u] = 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    g.assign(n + 1, {});
    vector<int> deg(n + 1, 0);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
        ++deg[u];
        ++deg[v];
    }

    alive.assign(n + 1, 1);
    queue<int> q;
    for (int i = 1; i <= n; ++i) {
        if (deg[i] <= 1) { alive[i] = 0; q.push(i); }
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g[u]) {
            if (!alive[v]) continue;
            if (--deg[v] <= 1) { alive[v] = 0; q.push(v); }
        }
    }

    int aliveCnt = 0, edges2 = 0, comp = 0;
    for (int i = 1; i <= n; ++i) if (alive[i]) ++aliveCnt;
    for (int u = 1; u <= n; ++u) {
        if (!alive[u]) continue;
        for (int v : g[u]) if (alive[v] && v > u) ++edges2;
    }

    vis.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        if (alive[i] && !vis[i]) {
            ++comp;
            queue<int> bq; bq.push(i); vis[i] = 1;
            while (!bq.empty()) {
                int u = bq.front(); bq.pop();
                for (int v : g[u]) if (alive[v] && !vis[v]) { vis[v] = 1; bq.push(v); }
            }
        }
    }

    if (aliveCnt == 0) {
        cout << "No\n";
        return 0;
    }

    int rank = edges2 - aliveCnt + comp;
    if (rank > aliveCnt - 2) {
        cout << "Yes\n";
        return 0;
    }

    vis.assign(n + 1, 0);
    seenLen.assign(n + 2, 0);
    for (int s = 1; s <= n && !found; ++s) {
        if (!alive[s]) continue;
        dfs(s, s, 0);
    }

    cout << (found ? "Yes" : "No") << "\n";
    return 0;
}
// Time: O(n + m + C), Memory: O(n + m)
