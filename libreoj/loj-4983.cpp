#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    scanf("%d", &T);
    vector<int> stamp;
    int timer = 0;
    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<vector<int>> adj(n + 1);
        vector<pair<int,int>> edges;
        for (int i = 0; i < m; i++) {
            int a, b;
            scanf("%d %d", &a, &b);
            adj[a].push_back(b);
            adj[b].push_back(a);
            edges.push_back({a, b});
        }
        for (int i = 1; i <= n; i++) sort(adj[i].begin(), adj[i].end());
        stamp.assign(n + 1, 0);

        auto adjacent = [&](int u, int v) {
            return binary_search(adj[u].begin(), adj[u].end(), v);
        };

        bool done = false;
        int au = 0, av = 0, cu = 0, cv = 0;

        for (auto e : edges) {
            int c = e.first, d = e.second;
            if (adj[c].size() > adj[d].size()) swap(c, d);
            vector<int> W;
            for (int u : adj[c]) {
                if (u == c || u == d) continue;
                if (binary_search(adj[d].begin(), adj[d].end(), u)) W.push_back(u);
            }
            if (W.size() < 2) continue;
            int s = (int)W.size();
            int pu = -1, pv = -1;
            if (s <= 400) {
                for (int i = 0; i < s && pu < 0; i++)
                    for (int j = i + 1; j < s; j++)
                        if (!adjacent(W[i], W[j])) { pu = W[i]; pv = W[j]; break; }
            } else {
                timer++;
                for (int u : W) stamp[u] = timer;
                for (int u : W) {
                    int cnt = 0;
                    for (int v : adj[u]) if (stamp[v] == timer) cnt++;
                    if (cnt < s - 1) {
                        for (int v : W) if (v != u && stamp[v] == timer && !adjacent(u, v)) {
                            pu = u; pv = v; break;
                        }
                        break;
                    }
                }
            }
            if (pu >= 0) {
                done = true;
                au = pu; av = pv; cu = c; cv = d;
                break;
            }
        }

        if (!done) printf("NIE\n");
        else {
            printf("TAK\n");
            printf("%d %d %d %d\n", au, av, cu, cv);
        }
    }
    return 0;
}
// Time: O(M sqrt M), Memory: O(N+M)
