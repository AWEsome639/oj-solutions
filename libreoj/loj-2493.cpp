#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<vector<int>> adj(n + 1);
        vector<int> deg(n + 1, 0);
        for (int i = 0; i < m; ++i) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
            deg[u]++;
            deg[v]++;
        }

        // Peel vertices of degree <=1 to obtain the 2-core
        vector<char> active(n + 1, 1);
        queue<int> q;
        for (int i = 1; i <= n; ++i) if (deg[i] <= 1) q.push(i);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (!active[u]) continue;
            active[u] = 0;
            for (int v : adj[u]) {
                if (!active[v]) continue;
                deg[v]--;
                if (deg[v] <= 1) q.push(v);
            }
        }

        vector<int> localDeg(n + 1, 0);
        for (int u = 1; u <= n; ++u) {
            if (!active[u]) continue;
            for (int v : adj[u]) if (active[v]) localDeg[u]++;
        }

        vector<char> vis(n + 1, 0);
        bool ok = true;

        for (int s = 1; s <= n && ok; ++s) {
            if (!active[s] || vis[s]) continue;

            vector<int> comp;
            queue<int> cq;
            cq.push(s);
            vis[s] = 1;
            while (!cq.empty()) {
                int u = cq.front(); cq.pop();
                comp.push_back(u);
                for (int v : adj[u]) {
                    if (active[v] && !vis[v]) { vis[v] = 1; cq.push(v); }
                }
            }

            vector<int> d3;
            bool allD2 = true;
            for (int u : comp) {
                if (localDeg[u] == 3) d3.push_back(u);
                if (localDeg[u] != 2) allD2 = false;
            }

            if (allD2) {
                // cycle: valid only if even length
                if (comp.size() % 2 != 0) ok = false;
                continue;
            }

            if (d3.size() != 2) { ok = false; continue; }
            int u = d3[0], v = d3[1];

            vector<int> lengths;
            bool thetaOk = true;
            for (int w : adj[u]) {
                if (!active[w]) continue;
                int prev = u, cur = w, len = 1;
                while (cur != v) {
                    if (localDeg[cur] != 2) { thetaOk = false; break; }
                    int nxt = -1;
                    for (int x : adj[cur]) if (active[x] && x != prev) { nxt = x; break; }
                    if (nxt == -1) { thetaOk = false; break; }
                    prev = cur; cur = nxt; len++;
                }
                if (!thetaOk) break;
                lengths.push_back(len);
            }

            if (!thetaOk || lengths.size() != 3) { ok = false; continue; }
            sort(lengths.begin(), lengths.end());
            if (!(lengths[0] == 2 && lengths[1] == 2 && lengths[2] % 2 == 0)) ok = false;
        }

        cout << (ok ? "YES" : "NO") << '\n';
    }
    return 0;
}
// Time: O(n + m), Memory: O(n + m)
