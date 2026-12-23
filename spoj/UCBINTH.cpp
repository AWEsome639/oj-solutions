#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, K, M;
    while (scanf("%d %d %d", &N, &K, &M) == 3) {
        vector<vector<int>> edges(M);
        vector<vector<int>> inc(N + 1);
        for (int e = 0; e < M; ++e) {
            edges[e].resize(K);
            for (int j = 0; j < K; ++j) {
                int u;
                scanf("%d", &u);
                edges[e][j] = u;
                if (u >= 1 && u <= N) inc[u].push_back(e);
            }
        }
        vector<int> dist(N + 1, -1);
        vector<unsigned char> usedEdge(M, 0);
        queue<int> q;
        dist[1] = 1;
        q.push(1);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int e : inc[u]) {
                if (usedEdge[e]) continue;
                usedEdge[e] = 1;
                for (int v : edges[e]) {
                    if (dist[v] == -1) {
                        dist[v] = dist[u] + 1;
                        q.push(v);
                    }
                }
            }
        }
        printf("%d\n", dist[N]);
    }
    return 0;
}
