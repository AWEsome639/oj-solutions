#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, E;
    cin >> N >> E;
    vector<pair<int,int>> edges(E);
    vector<vector<pair<int,int>>> adj(N + 1);
    for (int i = 0; i < E; ++i) {
        int u, v;
        cin >> u >> v;
        edges[i] = {u, v};
        adj[u].push_back({v, i});
        adj[v].push_back({u, i});
    }
    vector<int> color(E, 0);
    vector<char> vis(N + 1, 0);
    vector<int> par(N + 1, -1), parEdge(N + 1, -1);

    for (int start = 1; start <= N; ++start) {
        if (vis[start]) continue;
        vector<int> comp;
        queue<int> q;
        q.push(start); vis[start] = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            comp.push_back(u);
            for (auto& e : adj[u])
                if (!vis[e.first]) { vis[e.first] = 1; q.push(e.first); }
        }
        bool allDeg2 = true;
        for (int u : comp) if (adj[u].size() != 2) allDeg2 = false;
        if (allDeg2) {
            int cur = comp[0], prev = -1, c = 1, len = 0;
            do {
                int nxt = -1, eid = -1;
                for (auto& e : adj[cur])
                    if (e.first != prev) { nxt = e.first; eid = e.second; break; }
                color[eid] = c;
                prev = cur; cur = nxt; c = 3 - c; ++len;
            } while (cur != comp[0]);
            if (len % 2 == 1) { cout << 0 << '\n'; return 0; }
            continue;
        }
        // DFS spanning tree: tree edges 1, back edges 2
        for (int u : comp) { par[u] = -1; parEdge[u] = -1; }
        function<void(int,int)> dfs = [&](int u, int p) {
            par[u] = p;
            for (auto& e : adj[u]) {
                int v = e.first;
                if (v == p) continue;
                if (par[v] == -1) {
                    color[e.second] = 1;
                    dfs(v, u);
                } else if (color[e.second] == 0) {
                    color[e.second] = 2;
                }
            }
        };
        int root = comp[0];
        dfs(root, root);
        for (int i = 0; i < E; ++i) if (color[i] == 0) color[i] = 2;
    }
    // fix-up: for any non-leaf missing a color, flip a leaf incident edge if possible
    for (int round = 0; round < 3; ++round) {
        for (int u = 1; u <= N; ++u) {
            if (adj[u].size() < 2) continue;
            bool r = false, g = false;
            for (auto& e : adj[u]) {
                if (color[e.second] == 1) r = true; else g = true;
            }
            if (r && g) continue;
            int want = r ? 2 : 1;
            int leafEdge = -1, anyEdge = -1;
            for (auto& e : adj[u]) {
                anyEdge = e.second;
                if (adj[e.first].size() == 1) { leafEdge = e.second; break; }
            }
            int pick = (leafEdge != -1 ? leafEdge : anyEdge);
            if (pick != -1) color[pick] = want;
        }
    }
    for (int u = 1; u <= N; ++u) {
        if (adj[u].size() < 2) continue;
        bool r = false, g = false;
        for (auto& e : adj[u]) {
            if (color[e.second] == 1) r = true; else g = true;
        }
        if (!r || !g) { cout << 0 << '\n'; return 0; }
    }
    for (int i = 0; i < E; ++i) cout << color[i] << '\n';
    return 0;
}
// Time: O(N+E), Memory: O(N+E)
