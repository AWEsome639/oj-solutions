#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<vector<int>> g(N + 1);
    for (int i = 0; i < N - 1; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int> par(N + 1, 0), order;
    order.reserve(N);
    vector<char> vis(N + 1, 0);
    vector<int> stk;
    stk.push_back(1); vis[1] = 1;
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        order.push_back(u);
        for (int v : g[u]) if (!vis[v]) { vis[v] = 1; par[v] = u; stk.push_back(v); }
    }
    vector<int> sub(N + 1, 1);
    vector<long long> dist(N + 1, 0), dep(N + 1, 0);
    for (int idx = 0; idx < N; idx++) {
        int u = order[idx];
        dep[u] = (u == 1) ? 0 : dep[par[u]] + 1;
    }
    for (int i = N - 1; i >= 0; i--) {
        int u = order[i];
        for (int v : g[u]) if (par[v] == u) sub[u] += sub[v];
    }
    long long tot = 0;
    for (int i = 1; i <= N; i++) tot += dep[i];
    dist[1] = tot;
    for (int idx = 1; idx < N; idx++) {
        int v = order[idx];
        dist[v] = dist[par[v]] + N - 2 * (long long)sub[v];
    }
    for (int i = 1; i <= N; i++) printf("%lld\n", dist[i]);
    return 0;
}
