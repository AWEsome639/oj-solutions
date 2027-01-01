#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N, M;
        scanf("%d %d", &N, &M);
        vector<int> C(N);
        for (int i = 0; i < N; i++) scanf("%d", &C[i]);
        vector<vector<int>> adj(N);
        for (int i = 0; i < M; i++) {
            int u, v;
            scanf("%d %d", &u, &v);
            u--; v--;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        vector<int> dist((long long)N * N, -1);
        auto id = [&](int a, int b) { return (long long)a * N + b; };
        queue<pair<int,int>> q;
        dist[id(0, N - 1)] = 0;
        q.push(make_pair(0, N - 1));
        int ans = -1;
        while (!q.empty()) {
            pair<int,int> cur = q.front(); q.pop();
            int t = cur.first, a = cur.second;
            int d = dist[id(t, a)];
            if (t == N - 1 && a == 0) { ans = d; break; }
            for (size_t i = 0; i < adj[t].size(); i++) {
                int nt = adj[t][i];
                for (size_t j = 0; j < adj[a].size(); j++) {
                    int na = adj[a][j];
                    if (C[nt] == C[na]) continue;
                    if (dist[id(nt, na)] != -1) continue;
                    dist[id(nt, na)] = d + 1;
                    q.push(make_pair(nt, na));
                }
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}
