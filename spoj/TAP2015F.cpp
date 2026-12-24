#include <bits/stdc++.h>
using namespace std;
static const int INF = 1000000000;
int main() {
    int N, E;
    while (scanf("%d %d", &N, &E) == 2) {
        vector<int> D((size_t)E * E);
        for (int i = 0; i < E * E; ++i) scanf("%d", &D[i]);
        vector<int> fixedTeam(N + 1, 0);
        for (int t = 1; t <= E; ++t) {
            int K; scanf("%d", &K);
            for (int j = 0; j < K; ++j) { int city; scanf("%d", &city); fixedTeam[city] = t; }
        }
        vector<int> head(N + 1, -1), to(2 * (N - 1)), nxt(2 * (N - 1));
        int ec = 0;
        auto addEdge = [&](int u, int v) { to[ec] = v; nxt[ec] = head[u]; head[u] = ec++; };
        for (int i = 0; i < N - 1; ++i) { int a, b; scanf("%d %d", &a, &b); addEdge(a, b); addEdge(b, a); }
        vector<int> parent(N + 1, 0), order; order.reserve(N);
        order.push_back(1);
        for (size_t qi = 0; qi < order.size(); ++qi) {
            int u = order[qi];
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (v == parent[u]) continue;
                parent[v] = u; order.push_back(v);
            }
        }
        vector<int> dp((size_t)(N + 1) * E, 0);
        for (int idx = N - 1; idx >= 0; --idx) {
            int u = order[idx];
            int* du = &dp[(size_t)u * E];
            int ft = fixedTeam[u] - 1;
            if (ft >= 0) { for (int c = 0; c < E; ++c) du[c] = INF; du[ft] = 0; }
            else { for (int c = 0; c < E; ++c) du[c] = 0; }
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (parent[v] != u) continue;
                const int* dv = &dp[(size_t)v * E];
                if (ft >= 0) {
                    int best = INF;
                    const int* Dr = &D[(size_t)ft * E];
                    for (int d = 0; d < E; ++d) { int val = dv[d] + Dr[d]; if (val < best) best = val; }
                    du[ft] += best;
                } else {
                    for (int c = 0; c < E; ++c) {
                        const int* Dr = &D[(size_t)c * E];
                        int best = INF;
                        for (int d = 0; d < E; ++d) { int val = dv[d] + Dr[d]; if (val < best) best = val; }
                        du[c] += best;
                    }
                }
            }
        }
        int ans = INF;
        const int* droot = &dp[(size_t)E]; // root 1 * E
        for (int c = 0; c < E; ++c) if (droot[c] < ans) ans = droot[c];
        printf("%d\n", ans);
    }
    return 0;
}
