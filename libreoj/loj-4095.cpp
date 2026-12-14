#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<int>> adj;
vector<int> d;
vector<int> distR;

void bfs(int s, vector<int> &dist) {
    dist.assign(n + 1, -1);
    queue<int> q;
    dist[s] = 0; q.push(s);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) if (dist[v] == -1) {
            dist[v] = dist[u] + 1;
            q.push(v);
        }
    }
}

int main() {
    scanf("%d %d", &n, &m);
    adj.resize(n + 1);
    d.resize(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v; scanf("%d %d", &u, &v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> known;
    for (int i = 1; i <= n; i++) {
        scanf("%d", &d[i]);
        if (d[i] >= 0) known.push_back(i);
    }
    if (known.empty()) {
        printf("%d\n", n);
        for (int i = 1; i <= n; i++) printf("%d%c", i, i == n ? '\n' : ' ');
        return 0;
    }
    int r = known[0];
    bfs(r, distR);
    for (int v : known) {
        if (distR[v] == -1) { printf("0\n\n"); return 0; }
        int lo = abs(d[r] - d[v]);
        int hi = d[r] + d[v];
        if (distR[v] < lo || distR[v] > hi) { printf("0\n\n"); return 0; }
    }
    vector<int> cand;
    for (int x = 1; x <= n; x++) if (distR[x] == d[r]) cand.push_back(x);

    vector<int> ans;
    if (known.size() == 1) {
        ans = cand;
    } else {
        vector<int> dist;
        for (int x : cand) {
            bfs(x, dist);
            bool ok = true;
            for (int v : known) {
                if (dist[v] != d[v]) { ok = false; break; }
            }
            if (ok) ans.push_back(x);
        }
    }
    sort(ans.begin(), ans.end());
    printf("%d\n", (int)ans.size());
    for (size_t i = 0; i < ans.size(); i++) printf("%d%c", ans[i], i + 1 == ans.size() ? '\n' : ' ');
    return 0;
}
// Time: O(|C|(n+m)+n+m), Memory: O(n+m)
