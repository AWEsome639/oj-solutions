#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    scanf("%d", &N);
    vector<long long> A(N + 1);
    for (int i = 1; i <= N; i++) scanf("%lld", &A[i]);
    vector<vector<int>> g(N + 1);
    for (int i = 1; i < N; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    vector<int> par(N + 1, 0), deg(N + 1, 0), order;
    order.reserve(N);
    queue<int> q;
    q.push(1);
    par[1] = -1;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : g[u]) if (v != par[u]) {
            par[v] = u;
            deg[u]++;
            q.push(v);
        }
    }
    vector<long double> lb(N + 1, 0.0L);
    for (int u : order) {
        for (int v : g[u]) if (par[v] == u) {
            lb[v] = lb[u] + log2l((long double)deg[u]);
        }
    }
    vector<long double> key(N);
    for (int i = 1; i <= N; i++) {
        key[i - 1] = log2l((long double)A[i]) + lb[i];
    }
    sort(key.begin(), key.end());
    int best = 1, cur = 1;
    for (int i = 1; i < N; i++) {
        if (fabsl(key[i] - key[i - 1]) < 1e-9L) cur++;
        else cur = 1;
        best = max(best, cur);
    }
    printf("%d\n", N - best);
    return 0;
}
// Time: O(N log N), Memory: O(N)
