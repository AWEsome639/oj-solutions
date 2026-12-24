#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        int N, M;
        scanf("%d %d", &N, &M);
        vector<vector<int>> adj(N);
        for (int i = 0; i < M; ++i) {
            int a, b;
            scanf("%d %d", &a, &b);
            --a; --b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        vector<int> color(N, -1);
        bool ok = true;
        vector<int> q;
        q.reserve(N);
        for (int s = 0; s < N && ok; ++s) {
            if (color[s] != -1) continue;
            color[s] = 0;
            q.clear();
            q.push_back(s);
            for (size_t qi = 0; qi < q.size() && ok; ++qi) {
                int v = q[qi];
                for (int u : adj[v]) {
                    if (color[u] == -1) { color[u] = color[v] ^ 1; q.push_back(u); }
                    else if (color[u] == color[v]) { ok = false; break; }
                }
            }
        }
        printf("Scenario #%d:\n", tc);
        if (ok) printf("No suspicious bugs found!\n");
        else printf("Suspicious bugs found!\n");
    }
    return 0;
}
