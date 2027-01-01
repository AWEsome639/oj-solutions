#include <bits/stdc++.h>
using namespace std;

struct Grp { int c; vector<int> to; int used; };

int main(){
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<vector<pair<int,int>>> raw(N + 1);
    for (int i = 0; i < M; i++) {
        int u, v, c;
        scanf("%d %d %d", &u, &v, &c);
        raw[u].push_back({c, v});
    }
    vector<vector<Grp>> adj(N + 1);
    for (int v = 1; v <= N; v++) {
        sort(raw[v].begin(), raw[v].end());
        for (size_t i = 0; i < raw[v].size(); i++) {
            if (adj[v].empty() || adj[v].back().c != raw[v][i].first) {
                Grp g; g.c = raw[v][i].first; g.used = 0; adj[v].push_back(g);
            }
            adj[v].back().to.push_back(raw[v][i].second);
        }
    }
    const int INF = 1000000000;
    int ans = INF;
    vector<char> handled(N + 1, 0);
    vector<int> pending(N + 1, -1);
    vector<unordered_set<int>> seen(N + 1);
    deque<array<int,3>> q; /* v, lastColor, dist */

    for (auto &g : adj[1]) {
        for (int x : g.to) {
            if (seen[x].insert(g.c).second) q.push_back({x, g.c, 1});
            if (x == N) ans = min(ans, 1);
        }
    }
    handled[1] = 1;
    pending[1] = -1;

    while (!q.empty()) {
        array<int,3> st = q.front(); q.pop_front();
        int v = st[0], c0 = st[1], d = st[2];
        if (v == N) { if (d < ans) ans = d; }
        if (d >= ans) continue;
        auto &G = adj[v];
        if (!handled[v]) {
            handled[v] = 1;
            int pend = -1;
            for (auto &g : G) {
                if (g.c == c0) { pend = g.c; continue; }
                if (g.used) continue;
                g.used = 1;
                for (int x : g.to) {
                    if (seen[x].insert(g.c).second) q.push_back({x, g.c, d + 1});
                }
            }
            pending[v] = pend;
        } else {
            int p = pending[v];
            if (p >= 0 && p != c0) {
                auto it = lower_bound(G.begin(), G.end(), p, [](const Grp &a, int val){ return a.c < val; });
                if (it != G.end() && it->c == p && !it->used) {
                    it->used = 1;
                    for (int x : it->to) {
                        if (seen[x].insert(it->c).second) q.push_back({x, it->c, d + 1});
                    }
                }
                auto it2 = lower_bound(G.begin(), G.end(), c0, [](const Grp &a, int val){ return a.c < val; });
                pending[v] = (it2 != G.end() && it2->c == c0 && !it2->used) ? c0 : -1;
            }
        }
    }
    if (ans >= INF) printf("-1\n"); else printf("%d\n", ans);
    return 0;
}
