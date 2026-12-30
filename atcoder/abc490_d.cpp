#include <cstdio>
#include <vector>
#include <utility>
#include <algorithm>
using namespace std;

int main() {
    int N, M;
    long long Y;
    if (scanf("%d %d %lld", &N, &M, &Y) != 3) return 0;
    long long P[9];
    for (int c = 1; c <= 8; c++) scanf("%lld", &P[c]);

    vector<int> eu(M), ev(M), ec(M);
    for (int i = 0; i < M; i++) scanf("%d %d %d", &eu[i], &ev[i], &ec[i]);

    vector<vector<pair<int,int>>> adj(N + 1);
    for (int i = 0; i < M; i++) {
        adj[eu[i]].push_back({ev[i], ec[i]});
        adj[ev[i]].push_back({eu[i], ec[i]});
    }

    const int INF = 1e9;
    int best = INF;
    vector<int> dist(N + 1, -1);
    vector<int> q(N + 1);

    for (int mask = 0; mask < 256; mask++) {
        long long cost = 0;
        for (int c = 1; c <= 8; c++) if (mask >> (c - 1) & 1) cost += P[c];
        if (cost > Y) continue;

        for (int v = 1; v <= N; v++) dist[v] = -1;
        int head = 0, tail = 0;
        dist[1] = 0;
        q[tail++] = 1;
        while (head < tail) {
            int u = q[head++];
            if (u == N) break;
            for (auto &e : adj[u]) {
                int v = e.first, c = e.second;
                if (!(mask >> (c - 1) & 1)) continue;
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    q[tail++] = v;
                }
            }
        }
        if (dist[N] != -1) best = min(best, dist[N]);
    }

    printf("%d\n", best == INF ? -1 : best);
    return 0;
}
